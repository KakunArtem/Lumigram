/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "dialogs/dialogs_key.h"
#include "ui/effects/animations.h"

namespace Dialogs {

class MovedRowSlide final {
public:
	explicit MovedRowSlide(Fn<void()> update);

	void start(Key key, int from, int to, int height);
	void stop();

	[[nodiscard]] bool animating() const;
	[[nodiscard]] Key key() const;
	[[nodiscard]] int top() const;
	[[nodiscard]] int height() const;
	[[nodiscard]] int shift(Key key, int top) const;

private:
	Fn<void()> _update;
	Ui::Animations::Simple _animation;
	Key _key;
	int _from = 0;
	int _to = 0;
	int _height = 0;

};

} // namespace Dialogs
