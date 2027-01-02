/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "window/window_soft_panels.h"

#include "base/options.h"
#include "core/application.h"
#include "core/core_settings.h"
#include "styles/palette.h"
#include "ui/style/style_core_palette.h"
#include "ui/chat/chat_style_radius.h"
#include "ui/chat/chat_theme_readability.h"
#include "ui/layers/layer_widget.h"
#include "ui/painter.h"
#include "ui/ui_material.h"
#include "ui/ui_material_bars.h"
#include "ui/vertical_list.h"
#include "ui/widgets/box_content_divider.h"
#include "ui/widgets/separate_panel.h"
#include "ui/widgets/soft_controls.h"
#include "ui/effects/soft_motion.h"
#include "ui/wrap/padding_wrap.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_material_fills.h"

#include <QtGui/QPaintEvent>
#include <QtGui/QPainter>
#include <QtGui/QPixmap>

#include "styles/style_info.h"
#include "styles/style_layers.h"
#include "styles/style_window_main_menu.h"
#include "styles/style_window_soft_panels.h"

namespace Window::SoftPanels {
namespace {

constexpr auto kSoftControlHoverLight = 0.06;
constexpr auto kSoftControlHoverDark = 0.07;

auto ContentGrabDepth = 0;
auto SoftControlsLifetime = rpl::lifetime();

constexpr auto kLayoutPref = std::string_view("soft_panels_layout");

// WHY: the experimental option is no longer listed; it stays registered so
// a value stored by an older build is read once into the setting.
base::options::toggle LayoutOption({
	.id = kOptionLayout,
	.name = "Soft Panels layout",
	.description = "Rounded panels and gaps in the main window.",
	.defaultValue = true,
	.scope = base::options::windows,
	.restartRequired = true,
});

// Everything a tinted button can sit on: a box, or the composer strip.
[[nodiscard]] std::vector<QColor> TintGrounds(bool dark) {
	using Ui::Material::Surface;
	if (!Ui::Material::Active()) {
		return {
			st::windowBg->c,
			st::boxBg->c,
			st::historyReplyBg->c,
		};
	}
	const auto range = Material::AcrylicRange(dark);
	auto result = std::vector<QColor>();
	for (const auto role : { Surface::Popup, Surface::Composer }) {
		const auto fill = Ui::Material::Fill(role);
		result.push_back(Material::Composite(fill, range.darkest));
		result.push_back(Material::Composite(fill, range.brightest));
	}
	return result;
}

[[nodiscard]] std::optional<Ui::SoftButtonTint> ResolveButtonTint(
		const QColor &label) {
	const auto dark = Ui::IsDarkPalette(*style::main_palette::get());
	const auto tint = Material::ComputeButtonTint(
		label,
		TintGrounds(dark),
		dark);
	if (!tint) {
		return std::nullopt;
	}
	return Ui::SoftButtonTint{
		.rest = tint->rest,
		.over = tint->over,
		.label = tint->label,
	};
}

[[nodiscard]] QRect VisibleRect(
		not_null<QWidget*> widget,
		not_null<QWidget*> root) {
	auto result = widget->rect();
	for (auto w = widget.get(); w != root; w = w->parentWidget()) {
		const auto parent = w->parentWidget();
		if (!parent || w->isHidden()) {
			return QRect();
		}
		result = result.translated(w->pos()).intersected(parent->rect());
		if (result.isEmpty()) {
			return QRect();
		}
	}
	return result;
}

[[nodiscard]] std::vector<QRect> CollectCards(not_null<QWidget*> content) {
	struct Cut {
		int top = 0;
		int bottom = 0;
	};
	auto cuts = std::vector<Cut>();
	auto items = std::vector<Cut>();
	const auto &padding = st::defaultSubsectionTitlePadding;
	const auto children = content->findChildren<QWidget*>();
	auto holdsLayout = base::flat_set<QWidget*>();
	for (const auto child : children) {
		if (dynamic_cast<Ui::VerticalLayout*>(child)) {
			for (auto w = child; w && w != content.get(); w = w->parentWidget()) {
				if (!holdsLayout.emplace(w).second) {
					break;
				}
			}
		}
	}
	for (const auto child : children) {
		// WHY: rows are the items of vertical layouts; skips are empty
		// fixed-height items, and containers are measured by their rows.
		if (dynamic_cast<Ui::VerticalLayout*>(child->parentWidget())
			&& !holdsLayout.contains(child)
			&& !(dynamic_cast<Ui::FixedHeightWidget*>(child)
				&& child->children().isEmpty())) {
			const auto r = VisibleRect(child, content);
			if (!r.isEmpty()) {
				items.push_back({ r.y(), r.y() + r.height() });
			}
		}
		if (dynamic_cast<Ui::BoxContentDivider*>(child)
			|| child->property(kCardGapProperty).toBool()) {
			const auto r = VisibleRect(child, content);
			if (!r.isEmpty()) {
				cuts.push_back({ r.y(), r.y() + r.height() });
			}
		} else if (child->property(Ui::kCardTitleProperty).toBool()) {
			const auto r = VisibleRect(child, content);
			if (!r.isEmpty()) {
				cuts.push_back({
					r.y() - padding.top(),
					r.y() + r.height() + st::settingsCardTitleSkip,
				});
			}
		}
	}
	ranges::sort(cuts, ranges::less(), &Cut::top);

	auto result = std::vector<QRect>();
	auto top = 0;
	const auto add = [&](int bottom) {
		// WHY: a section ends with a skip under its last row, which left
		// more space below the rows than above them. Trim the card so the
		// rows sit centred.
		auto first = bottom;
		auto last = top;
		for (const auto &item : items) {
			if (item.top >= top && item.bottom <= bottom) {
				first = std::min(first, item.top);
				last = std::max(last, item.bottom);
			}
		}
		if (first < last) {
			bottom = std::min(bottom, last + (first - top));
		}
		if (bottom - top >= st::settingsCardMinHeight) {
			result.push_back(QRect(0, top, content->width(), bottom - top));
		}
	};
	for (const auto &cut : cuts) {
		if (cut.top > top) {
			add(cut.top);
		}
		top = std::max(top, cut.bottom);
	}
	add(content->height());
	return result;
}

} // namespace

const char kOptionLayout[] = "soft-panels-layout";

bool LayoutEnabled() {
	auto &settings = Core::App().settings();
	const auto stored = settings.readPref<bool>(kLayoutPref, false);
	if (stored != settings.readPref<bool>(kLayoutPref, true)) {
		const auto migrated = LayoutOption.value();
		LOG(("Soft Panels: migrated layout setting %1."
			).arg(Logs::b(migrated)));
		settings.writePref<bool>(kLayoutPref, migrated);
		Core::App().saveSettingsDelayed();
		return migrated;
	}
	return stored;
}

void SetLayoutEnabled(bool enabled) {
	Core::App().settings().writePref<bool>(kLayoutPref, enabled);
	Core::App().saveSettingsDelayed();
}

void Initialize() {
	Ui::Material::SetSoftPanels(LayoutEnabled());
	RefreshSoftControls();
	style::PaletteChanged() | rpl::on_next([] {
		RefreshSoftControls();
	}, SoftControlsLifetime);
}

void RefreshSoftControls() {
	Ui::SetSoftControls(Ui::Material::SoftPanels());
	Ui::SetMainMenuFloat(Ui::Material::SoftPanels()
		? Ui::MainMenuFloat{
			.margins = st::mainMenuFloatMargins,
			.shadowExtend = Ui::Material::FloatingShadowExtend(),
			.paintShadow = [](QPainter &p, QRect body) {
				Ui::Material::PaintFloatingShadow(
					p,
					body,
					st::mainMenuSoftPanelsRadius);
			},
		}
		: Ui::MainMenuFloat());
	Ui::SetSeparatePanelRadius(Ui::Material::SoftPanels()
		? Ui::PopupPanelRadius()
		: 0);
	Ui::SetSoftButtonRadius(Ui::Material::SoftPanels()
		? st::softPanelsButtonRadius
		: 0);
	Ui::SetSoftBoxButtonHeight(Ui::Material::SoftPanels()
		? st::softPanelsBoxButtonHeight
		: 0);
	Ui::SetSoftToastRise(Ui::Material::SoftPanels()
		? st::softPanelsToastRise
		: 0);
	Ui::SetSoftButtonTint(Ui::Material::SoftPanels()
		? Ui::SoftButtonTintResolver(ResolveButtonTint)
		: nullptr);
	if (Ui::SoftControls()) {
		auto hover = st::windowFg->c;
		hover.setAlphaF(Ui::IsDarkPalette(*style::main_palette::get())
			? kSoftControlHoverDark
			: kSoftControlHoverLight);
		Ui::SetSoftControlHover(hover);
	}
}

QPixmap GrabContent(not_null<QWidget*> widget, QRect rect) {
	++ContentGrabDepth;
	const auto restore = gsl::finally([] {
		--ContentGrabDepth;
	});
	return Ui::Material::Grab(widget, rect);
}

int TopBarHeight() {
	return Ui::Material::SoftPanels()
		? st::softPanelsTopBarHeight
		: st::topBarHeight;
}

int TopBarShift() {
	return (TopBarHeight() - st::topBarHeight) / 2;
}

int TopBarShadowHeight() {
	return Ui::Material::SoftPanels() ? 0 : st::lineWidth;
}

void PaintCard(QPainter &p, QRect card) {
	using Ui::Material::Surface;
	const auto radius = Ui::PopupPanelRadius();
	auto shape = QPainterPath();
	shape.addRoundedRect(QRectF(card), radius, radius);
	auto hq = PainterHighQualityEnabler(p);
	Ui::Material::PaintSurface(p, shape, Surface::Popup, st::windowBg);
	const auto inset = st::lineWidth / 2.;
	auto outline = QPainterPath();
	outline.addRoundedRect(
		QRectF(card).adjusted(inset, inset, -inset, -inset),
		radius - inset,
		radius - inset);
	p.setPen(QPen(
		(Ui::Material::Active()
			? Ui::Material::Border(Surface::Popup)
			: st::shadowFg->c),
		st::lineWidth));
	p.setBrush(Qt::NoBrush);
	p.drawPath(outline);
}

void PaintPanelShadows(
		QPainter &p,
		QRect clip,
		const std::vector<QRect> &panels) {
	if (Ui::Material::Active() && Ui::Material::Grabbing()) {
		return;
	}
	const auto radius = st::softPanelsRadius;
	for (const auto &panel : panels) {
		const auto inner = panel.marginsRemoved(
			{ radius, radius, radius, radius });
		auto region = QRegion(clip);
		for (const auto &other : panels) {
			if (other != panel) {
				region -= other;
			}
		}
		if (region.isEmpty() || inner.contains(region.boundingRect())) {
			continue;
		}
		p.save();
		p.setClipRegion(region, Qt::IntersectClip);
		Ui::Material::PaintFloatingShadow(p, panel, radius);
		p.restore();
	}
}

void SetupCards(
		not_null<QWidget*> host,
		not_null<Ui::RpWidget*> content,
		CardsArgs args) {
	content->setProperty(Ui::kCardsProperty, true);

	const auto cards = Ui::CreateChild<Ui::RpWidget>(host.get());
	cards->setAttribute(Qt::WA_TransparentForMouseEvents);
	cards->setGeometry(host->rect());
	cards->lower();
	cards->show();

	content->geometryValue(
	) | rpl::on_next([=] {
		cards->setGeometry(host->rect());
		cards->update();
	}, cards->lifetime());

	cards->paintRequest(
	) | rpl::on_next([=] {
		auto p = QPainter(cards);
		const auto shift = (content.get() == host.get())
			? QPoint()
			: content->mapTo(host, QPoint());
		const auto margins = QMarginsF(
			args.inset,
			args.shrink,
			args.inset,
			args.shrink);
		auto shapes = std::vector<QRectF>();
		for (const auto &card : CollectCards(content)) {
			const auto shape = QRectF(card).marginsRemoved(margins);
			shapes.push_back(shape);
			PaintListCard(p, shape.translated(shift));
		}
		// WHY: rows paint their hover over the card, so they need its
		// rounded corners to keep the hover inside.
		Ui::SetCardShapes(content, shapes, Ui::PopupPanelRadius());
	}, cards->lifetime());
}

void PaintListCard(QPainter &p, const QRectF &rect, float64 radius) {
	Ui::Material::PaintListCard(p, rect, radius);
}

QRect VisibleListCard(
		QRect card,
		int contentHeight,
		int visibleTop,
		int visibleBottom) {
	if (visibleBottom <= visibleTop) {
		return card;
	}
	const auto topGap = card.y();
	const auto bottomGap = contentHeight - (card.y() + card.height());
	const auto top = std::max(card.y(), visibleTop + topGap);
	const auto bottom = std::min(
		card.y() + card.height(),
		visibleBottom - bottomGap);
	return QRect(card.x(), top, card.width(), std::max(bottom - top, 0));
}

void ClipToListCard(QPainter &p, const QRectF &rect) {
	const auto radius = float64(Ui::PopupPanelRadius());
	auto shape = QPainterPath();
	shape.addRoundedRect(rect, radius, radius);
	p.setClipPath(shape, Qt::IntersectClip);
}

PanelFrame::PanelFrame(not_null<QWidget*> parent)
: RpWidget(parent) {
	setAttribute(Qt::WA_TransparentForMouseEvents);
	Ui::Material::RepaintOnFillsChanged(this);
	style::PaletteChanged() | rpl::on_next([=] {
		update();
	}, lifetime());
}

void PanelFrame::setPanelGeometry(QRect panel, Corners corners) {
	if (_corners != corners) {
		_corners = corners;
		refreshShape();
		update();
	}
	setGeometry(panel);
}

void PanelFrame::resizeEvent(QResizeEvent *event) {
	refreshShape();
}

void PanelFrame::refreshShape() {
	const auto radius = st::softPanelsRadius;
	const auto bounds = QRectF(rect());
	auto outside = QPainterPath();
	outside.addRect(bounds);
	_outside = outside.subtracted(PanelShape(bounds, radius, _corners));
	const auto inset = st::softPanelsBorderWidth / 2.;
	const auto open = (_corners == Corners::Left); // Its neighbor has the seam.
	_outline = PanelShape(
		bounds.adjusted(inset, inset, open ? inset : -inset, -inset),
		std::max(radius - inset, 0.),
		_corners);
	_inner = rect().marginsRemoved(QMargins(radius, radius, radius, radius));
}

void PanelFrame::paintEvent(QPaintEvent *event) {
	if (ContentGrabDepth || _inner.contains(event->rect())) {
		return;
	}
	auto p = QPainter(this);
	p.setClipRegion(event->region());
	p.setRenderHint(QPainter::Antialiasing);
	Ui::Material::PaintSurface(
		p,
		_outside,
		Ui::Material::Surface::Window,
		st::windowBg);
	const auto joined = st::softPanelsRadius
		+ st::softPanelsShadowWide.blurRadius;
	const auto body = rect().adjusted(
		(_corners == Corners::Right) ? -joined : 0,
		0,
		(_corners == Corners::Left) ? joined : 0,
		0);
	PaintPanelShadows(p, rect(), { body });
	p.setPen(QPen(
		Ui::Material::Active()
			? Ui::Material::Border(Ui::Material::Surface::Window)
			: st::shadowFg->c,
		st::softPanelsBorderWidth));
	p.setBrush(Qt::NoBrush);
	p.drawPath(_outline);
}

} // namespace Window::SoftPanels
