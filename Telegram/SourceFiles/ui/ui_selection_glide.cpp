/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "ui/ui_selection_glide.h"

namespace Ui {
namespace {

constexpr auto kGlideDuration = crl::time(180);
constexpr auto kQuickGlideDuration = crl::time(70);
constexpr auto kPressGlideDuration = crl::time(120);
constexpr auto kQuickGap = crl::time(500); // Fast clicks get a glide that keeps up.
constexpr auto kMaxStep = crl::time(20); // Opening a slow chat must not eat the glide.
constexpr auto kSpringPrecision = 0.5;
constexpr auto kSpringMaxDuration = crl::time(1000);

[[nodiscard]] std::array<int, 4> Sides(const QRect &rect) {
	return {
		rect.x(),
		rect.y(),
		rect.x() + rect.width(),
		rect.y() + rect.height(),
	};
}

} // namespace

QRect SelectionGlideRect(
		const QRect &from,
		const QRect &to,
		float64 progress) {
	return QRect(
		anim::interpolate(from.x(), to.x(), progress),
		anim::interpolate(from.y(), to.y(), progress),
		anim::interpolate(from.width(), to.width(), progress),
		anim::interpolate(from.height(), to.height(), progress));
}

void SelectionSpring::start(
		const QRect &from,
		const QRect &to,
		float64 response) {
	const auto was = Sides(from);
	const auto now = Sides(to);
	for (auto i = 0; i != 4; ++i) {
		sides[i].value = was[i] - now[i];
		sides[i].retarget(0., response);
		reach[i] = sides[i].value;
	}
}

bool SelectionSpring::advance(float64 seconds, float64 response) {
	auto moving = false;
	for (auto i = 0; i != 4; ++i) {
		sides[i].advance(seconds, response);
		reach[i] = (i < 2)
			? std::min(reach[i], sides[i].value)
			: std::max(reach[i], sides[i].value);
		moving = moving || !sides[i].settled(kSpringPrecision, response);
	}
	return moving;
}

QRect SelectionSpring::rect(const QRect &to) const {
	const auto now = Sides(to);
	const auto at = [&](int i) {
		return now[i] + int(base::SafeRound(sides[i].value));
	};
	return QRect(at(0), at(1), at(2) - at(0), at(3) - at(1));
}

QRect SelectionSpring::area(const QRect &to) const {
	const auto now = Sides(to);
	const auto left = now[0] + int(std::floor(std::min(reach[0], 0.)));
	const auto top = now[1] + int(std::floor(std::min(reach[1], 0.)));
	const auto right = now[2] + int(std::ceil(std::max(reach[2], 0.)));
	const auto bottom = now[3] + int(std::ceil(std::max(reach[3], 0.)));
	return QRect(left, top, right - left, bottom - top);
}

SelectionGlide::SelectionGlide(Fn<void()> repaint)
: _repaint(std::move(repaint))
, _animation([=](crl::time now) { return step(now); }) {
}

void SelectionGlide::start(const QRect &from, const QRect &to, bool press) {
	const auto now = crl::now();
	const auto springing = AdvancedMotion();
	const auto turning = springing && _springing && animating();
	const auto gap = kQuickGap * anim::SlowMultiplier();
	_quick = _started && (now - _started < gap);
	_press = press;
	_started = now;
	stop();
	if (anim::Disabled()) {
		return;
	}
	if (!turning) {
		_spring = SelectionSpring();
	}
	_springing = springing;
	if (springing) {
		_spring.start(from, to, response());
	}
	_from = from;
	_last = now;
	_elapsed = 0;
	_animation.start();
}

float64 SelectionGlide::response() const {
	return _press
		? kPressSpringResponse
		: _quick
		? kQuickSpringResponse
		: kSpringResponse;
}

crl::time SelectionGlide::duration() const {
	const auto result = _press
		? kPressGlideDuration
		: _quick
		? kQuickGlideDuration
		: kGlideDuration;
	return result * anim::SlowMultiplier();
}

void SelectionGlide::stop() {
	_animation.stop();
}

bool SelectionGlide::step(crl::time now) {
	const auto passed = std::max(now - _last, crl::time());
	const auto counted = (_quick || _press)
		? passed
		: std::min(passed, kMaxStep);
	_elapsed += counted;
	_last = now;
	const auto slow = anim::SlowMultiplier();
	const auto moving = !_springing
		? (_elapsed < duration())
		: (AdvancedMotion()
			&& _spring.advance(counted / (1000. * slow), response())
			&& (_elapsed < kSpringMaxDuration * slow));
	_repaint();
	return moving;
}

bool SelectionGlide::animating() const {
	return _animation.animating();
}

std::optional<QRect> SelectionGlide::rect(const QRect &to) const {
	if (!animating()) {
		return std::nullopt;
	} else if (_springing) {
		return _spring.rect(to);
	}
	const auto ratio = std::min(_elapsed / float64(duration()), 1.);
	return SelectionGlideRect(_from, to, anim::easeOutCubic(1., ratio));
}

QRect SelectionGlide::area(const QRect &to) const {
	return _springing ? _spring.area(to) : _from.united(to);
}

} // namespace Ui
