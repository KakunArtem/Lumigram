/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "ui/ui_brand.h"

#include "ui/effects/animation_value.h"
#include "ui/style/style_core.h"

#include <QtGui/QImage>
#include <QtGui/QPainter>

#include <cmath>

namespace Ui::Brand {
namespace {

constexpr auto kOverLighten = 0.12;
constexpr auto kMarkGlowAlpha = 0.62;
constexpr auto kMarkGlowShift = 0.12;
constexpr auto kMarkGlowRadius = 0.62;
constexpr auto kDriftAcross = 0.24;
constexpr auto kDriftAlong = 0.04;

[[nodiscard]] QColor Cyan() {
	return QColor(0x3e, 0xe6, 0xd6);
}

[[nodiscard]] QColor Violet() {
	return QColor(0xa9, 0x6a, 0xf0);
}

void PaintSpot(
		QPainter &p,
		const QRectF &clip,
		QPointF center,
		QSizeF radius,
		QColor color,
		float64 alpha) {
	auto gradient = QRadialGradient(QPointF(), 1.);
	color.setAlphaF(alpha);
	gradient.setColorAt(0., color);
	color.setAlphaF(0.);
	gradient.setColorAt(1., color);
	auto brush = QBrush(gradient);
	brush.setTransform(QTransform(
		radius.width(),
		0.,
		0.,
		radius.height(),
		center.x(),
		center.y()));
	p.fillRect(clip, brush);
}

} // namespace

QGradientStops GradientStops(bool over) {
	auto result = QGradientStops{
		{ 0., Cyan() },
		{ 0.3, QColor(0x86, 0xd2, 0xee) },
		{ 0.58, QColor(0xa9, 0xbd, 0xf2) },
		{ 0.82, QColor(0xae, 0x96, 0xf2) },
		{ 1., Violet() },
	};
	if (over) {
		for (auto &stop : result) {
			stop.second = anim::color(stop.second, Qt::white, kOverLighten);
		}
	}
	return result;
}

QColor LabelColor() {
	return QColor(0x0f, 0x1c, 0x26);
}

QColor RippleColor() {
	return QColor(255, 255, 255, 64);
}

QBrush ButtonBrush(bool over) {
	auto gradient = QLinearGradient(0., 0., 1., 0.);
	gradient.setCoordinateMode(QGradient::ObjectMode);
	gradient.setStops(GradientStops(over));
	return gradient;
}

void PaintMark(QPainter &p, const QRect &mark) {
	const auto size = QSizeF(mark.size());
	const auto center = QRectF(mark).center();
	const auto shift = QPointF(size.width(), size.height()) * kMarkGlowShift;
	const auto radius = size * kMarkGlowRadius;
	const auto extend = QPointF(radius.width(), radius.height()) + shift;
	const auto area = QRectF(center - extend, center + extend);
	PaintSpot(p, area, center - shift, radius, Cyan(), kMarkGlowAlpha);
	PaintSpot(p, area, center + shift, radius, Violet(), kMarkGlowAlpha);

	static const auto original = QImage(
		u":/gui/art/logo_256_no_margin.png"_q);
	p.drawImage(mark, original.scaled(
		mark.size() * style::DevicePixelRatio(),
		Qt::IgnoreAspectRatio,
		Qt::SmoothTransformation));
}

void PaintWindowGlow(
		QPainter &p,
		const QRect &window,
		bool dark,
		float64 opacity,
		float64 drift) {
	const auto across = kDriftAcross * (1. - std::cos(2 * M_PI * drift)) / 2.;
	const auto along = kDriftAlong * std::sin(2 * M_PI * drift);
	const auto area = QRectF(window);
	const auto width = area.width();
	const auto height = area.height();
	PaintSpot(
		p,
		area,
		area.topLeft() + QPointF(across * width, (0.5 + along) * height),
		QSizeF(0.6 * width, 0.46 * height),
		Cyan(),
		(dark ? 0.24 : 0.34) * opacity);
	PaintSpot(
		p,
		area,
		area.topLeft() + QPointF((1. - across) * width, (0.8 - along) * height),
		QSizeF(0.65 * width, 0.72 * height),
		Violet(),
		(dark ? 0.26 : 0.3) * opacity);
}

} // namespace Ui::Brand
