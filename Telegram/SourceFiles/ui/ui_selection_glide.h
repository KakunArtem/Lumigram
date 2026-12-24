/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "ui/effects/animations.h"
#include "ui/effects/soft_motion.h"

#include <QtCore/QRect>

#include <array>

namespace Ui {

[[nodiscard]] QRect SelectionGlideRect(
	const QRect &from,
	const QRect &to,
	float64 progress);

struct SelectionSpring {
	std::array<SpringValue, 4> sides;
	std::array<float64, 4> reach = {};

	void start(const QRect &from, const QRect &to);
	bool advance(float64 seconds);
	[[nodiscard]] QRect rect(const QRect &to) const;
	[[nodiscard]] QRect area(const QRect &to) const;
};

class SelectionGlide final {
public:
	explicit SelectionGlide(Fn<void()> repaint);

	void start(const QRect &from, const QRect &to);
	void stop();

	[[nodiscard]] bool animating() const;
	[[nodiscard]] std::optional<QRect> rect(const QRect &to) const;
	[[nodiscard]] QRect area(const QRect &to) const;

private:
	bool step(crl::time now);

	const Fn<void()> _repaint;
	Animations::Basic _animation;
	SelectionSpring _spring;
	QRect _from;
	crl::time _last = 0;
	crl::time _elapsed = 0;
	bool _springing = false;

};

} // namespace Ui
