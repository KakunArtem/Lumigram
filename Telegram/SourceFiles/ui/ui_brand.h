/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include <QtGui/QBrush>

class QPainter;

namespace Ui::Brand {

[[nodiscard]] QGradientStops GradientStops(bool over = false);
[[nodiscard]] QColor LabelColor();
[[nodiscard]] QColor RippleColor();
[[nodiscard]] QBrush ButtonBrush(bool over);

void PaintMark(QPainter &p, const QRect &mark);
void PaintWindowGlow(
	QPainter &p,
	const QRect &window,
	bool dark,
	float64 opacity,
	float64 drift = 0.);

} // namespace Ui::Brand
