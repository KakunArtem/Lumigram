/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "window/window_soft_panels_layout.h"
#include "ui/rp_widget.h"

#include <QtGui/QPainterPath>

namespace Window::SoftPanels {

extern const char kOptionLayout[];

void Initialize();
[[nodiscard]] bool LayoutEnabled();
void SetLayoutEnabled(bool enabled);
void RefreshSoftControls();
[[nodiscard]] QPixmap GrabContent(not_null<QWidget*> widget, QRect rect);
[[nodiscard]] int TopBarHeight();
[[nodiscard]] int TopBarShift();
[[nodiscard]] int TopBarShadowHeight();
void PaintCard(QPainter &p, QRect card);

// Shadows of the panels on what is around them, never on another panel.
void PaintPanelShadows(
	QPainter &p,
	QRect clip,
	const std::vector<QRect> &panels);

// Widgets with this property split a card layout like a divider does.
inline constexpr auto kCardGapProperty = "softCardGap";

struct CardsArgs {
	int inset = 0;
	int shrink = 0;
};

void PaintListCard(QPainter &p, const QRectF &rect, float64 radius = -1.);

// The part of a list card that is on screen in a scrolled list. The card
// keeps its top and bottom gaps inside the visible area, so its rounded
// ends stay in view instead of being cut by the scroll viewport.
[[nodiscard]] QRect VisibleListCard(
	QRect card,
	int contentHeight,
	int visibleTop,
	int visibleBottom);

// Clips rows to the rounded shape PaintListCard fills.
void ClipToListCard(QPainter &p, const QRectF &rect);

// Draws rounded cards behind runs of rows in content, under its widgets.
void SetupCards(
	not_null<QWidget*> host,
	not_null<Ui::RpWidget*> content,
	CardsArgs args = {});

class PanelFrame final : public Ui::RpWidget {
public:
	explicit PanelFrame(not_null<QWidget*> parent);
	void setPanelGeometry(QRect panel, Corners corners);

protected:
	void paintEvent(QPaintEvent *event) override;
	void resizeEvent(QResizeEvent *event) override;

private:
	void refreshShape();

	Corners _corners = Corners::All;
	QPainterPath _outside;
	QPainterPath _outline;
	QRect _inner;

};

} // namespace Window::SoftPanels
