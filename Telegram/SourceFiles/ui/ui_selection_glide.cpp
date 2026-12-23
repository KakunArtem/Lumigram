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
constexpr auto kMaxStep = crl::time(20); // Opening a slow chat must not eat the glide.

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

SelectionGlide::SelectionGlide(Fn<void()> repaint)
: _repaint(std::move(repaint))
, _animation([=](crl::time now) { return step(now); }) {
}

void SelectionGlide::start(const QRect &from) {
	stop();
	if (anim::Disabled()) {
		return;
	}
	_from = from;
	_last = crl::now();
	_elapsed = 0;
	_animation.start();
}

void SelectionGlide::stop() {
	_animation.stop();
}

bool SelectionGlide::step(crl::time now) {
	_elapsed += std::clamp(now - _last, crl::time(), kMaxStep);
	_last = now;
	_repaint();
	return (_elapsed < kGlideDuration * anim::SlowMultiplier());
}

bool SelectionGlide::animating() const {
	return _animation.animating();
}

std::optional<QRect> SelectionGlide::rect(const QRect &to) const {
	if (!animating()) {
		return std::nullopt;
	}
	const auto duration = kGlideDuration * anim::SlowMultiplier();
	const auto ratio = std::min(_elapsed / float64(duration), 1.);
	return SelectionGlideRect(_from, to, anim::easeOutCubic(1., ratio));
}

QRect SelectionGlide::area(const QRect &to) const {
	return _from.united(to);
}

} // namespace Ui
