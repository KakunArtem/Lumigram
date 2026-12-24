/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "dialogs/dialogs_moved_row_slide.h"

namespace Dialogs {
namespace {

constexpr auto kMoveDuration = crl::time(200);

} // namespace

MovedRowSlide::MovedRowSlide(Fn<void()> update)
: _update(std::move(update)) {
}

void MovedRowSlide::start(Key key, int from, int to, int height) {
	_key = key;
	_from = from;
	_to = to;
	_height = height;
	_animation.start(_update, 1., 0., kMoveDuration, anim::easeOutCubic);
}

void MovedRowSlide::stop() {
	if (animating()) {
		_animation.stop();
		_update();
	}
}

bool MovedRowSlide::animating() const {
	return _animation.animating();
}

Key MovedRowSlide::key() const {
	return _key;
}

int MovedRowSlide::top() const {
	return std::min(_from, _to);
}

int MovedRowSlide::height() const {
	return std::abs(_from - _to) + _height;
}

int MovedRowSlide::shift(Key key, int top) const {
	if (!animating()) {
		return 0;
	}
	const auto left = _animation.value(0.);
	if (key == _key) {
		return int(base::SafeRound((_from - _to) * left));
	}
	const auto up = (_to < _from);
	const auto between = up
		? (top >= _to + _height && top < _from + _height)
		: (top >= _from && top < _to);
	return between
		? int(base::SafeRound((up ? -_height : _height) * left))
		: 0;
}

} // namespace Dialogs
