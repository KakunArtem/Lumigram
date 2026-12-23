/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "ui/rp_widget.h"
#include "ui/ui_material.h"

#include <QtCore/QMargins>

namespace Ui::Material {

[[nodiscard]] QMargins BarMargins();
[[nodiscard]] QRect BarPillRect(const QRect &row);
[[nodiscard]] int BarContentWidth(int rowWidth);
[[nodiscard]] int BarRowHeight(int contentHeight);
[[nodiscard]] QRect BarShadowGeometry(QRect regular);
void PaintBar(
	QPainter &p,
	const QRect &row,
	const QRect &clip,
	const style::color &solid,
	Surface rowSurface = Surface::Conversation);
void PaintBarContent(
	QPainter &p,
	const QRect &rect,
	const style::color &solid);
[[nodiscard]] not_null<RpWidget*> CreateBarContent(not_null<RpWidget*> row);
void AddBarFrame(not_null<RpWidget*> row);
[[nodiscard]] QColor SelectedFill();
void PaintSurfaceOutline(
	QPainter &p,
	const QRect &rect,
	int radius,
	Surface surface);
void PaintTopHighlight(QPainter &p, const QPainterPath &shape);
void PaintRoundedSurface(
	QPainter &p,
	const QRect &rect,
	int radius,
	Surface surface,
	const style::color &solid);

// Paints only around the body, so it may lie over what it belongs to.
[[nodiscard]] QMargins FloatingShadowExtend();
void PaintFloatingShadow(QPainter &p, const QRect &body, int radius);

class FloatingShadow final : public RpWidget {
public:
	FloatingShadow(not_null<QWidget*> parent, int radius);

	void setBody(QRect body);

protected:
	void paintEvent(QPaintEvent *e) override;

private:
	const int _radius = 0;

};

// A soft translucent card; a negative radius uses the popup panel radius.
void PaintListCard(QPainter &p, const QRectF &rect, float64 radius = -1.);

} // namespace Ui::Material
