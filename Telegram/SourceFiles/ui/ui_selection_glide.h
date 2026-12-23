/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "ui/effects/animations.h"

#include <QtCore/QRect>

namespace Ui {

[[nodiscard]] QRect SelectionGlideRect(
	const QRect &from,
	const QRect &to,
	float64 progress);

class SelectionGlide final {
public:
	explicit SelectionGlide(Fn<void()> repaint);

	void start(const QRect &from);
	void stop();

	[[nodiscard]] bool animating() const;
	[[nodiscard]] std::optional<QRect> rect(const QRect &to) const;
	[[nodiscard]] QRect area(const QRect &to) const;

private:
	bool step(crl::time now);

	const Fn<void()> _repaint;
	Animations::Basic _animation;
	QRect _from;
	crl::time _last = 0;
	crl::time _elapsed = 0;

};

} // namespace Ui
