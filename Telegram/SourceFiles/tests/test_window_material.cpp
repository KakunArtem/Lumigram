/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "window/window_material_policy.h"
#include "window/window_material_fills.h"
#include "window/window_motion_policy.h"
#include "window/window_soft_panels_layout.h"
#include "ui/ui_material.h"
#include "ui/ui_selection_glide.h"
#include "ui/ui_utility.h"
#include "ui/widgets/soft_controls.h"
#include "ui/effects/soft_motion.h"
#include "ui/chat/chat_theme_readability.h"
#include "ui/color_contrast.h"
#include "ui/ui_brand.h"
#include "ui/style/style_core_color.h"

#include "rpl/lifetime.h"
#include "rpl/never.h"
#include "rpl/producer.h"

#include <QtGui/QImage>
#include <QtGui/QPainter>
#include <QtGui/QPainterPath>
#include <QtGui/QPixmap>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <type_traits>
#include <vector>

namespace {

using namespace Window::Material;

int FailedChecks = 0;
int TotalChecks = 0;

void Check(bool condition, const char *name) {
	++TotalChecks;
	if (!condition) {
		++FailedChecks;
		std::cout << "FAILED: " << name << std::endl;
	}
}

void TestSoftPanelsLayout() {
	using namespace Window::SoftPanels;
	const auto two = Layout({
		.main = QRect(0, 0, 928, 694),
		.dialogsWidth = 300,
		.gap = 4,
	});
	Check(two.dialogs == QRect(0, 0, 300, 694), "dialogs at the left");
	Check(two.conversation == QRect(304, 0, 624, 694),
		"conversation follows one gap");
	Check(two.third.isEmpty(), "two columns omit third panel");
	const auto three = Layout({
		.main = QRect(0, 0, 1200, 694),
		.dialogsWidth = 300,
		.thirdWidth = 280,
		.gap = 4,
	});
	Check(three.third == QRect(920, 0, 280, 694), "third at right edge");
	Check(three.conversation == QRect(304, 0, 612, 694),
		"conversation fits between both gaps");
	const auto one = Layout({
		.main = QRect(0, 0, 500, 694),
		.dialogsWidth = 500,
		.oneColumn = true,
		.gap = 4,
	});
	Check(one.dialogs == QRect(0, 0, 500, 694), "one column fills available space");
	Check(one.conversation == one.dialogs, "one column shares panel space");
	Check(one.third.isEmpty(), "one column has no third panel");
	const auto separate = Layout({
		.main = QRect(10, 20, 600, 400),
		.thirdWidth = 200,
		.gap = 4,
	});
	Check(separate.dialogs.isEmpty(), "separate window has no navigation panel");
	Check(separate.conversation == QRect(10, 20, 396, 400),
		"absent navigation adds no leading gap");
	Check(separate.third == QRect(410, 20, 200, 400),
		"layout preserves coordinate origin");
}

void TestPanelShape() {
	using namespace Window::SoftPanels;
	const auto right = PanelShape(QRectF(0, 0, 100, 100), 14, Corners::Right);
	Check(right.contains(QPointF(1, 1)), "navigation keeps square top-left");
	Check(right.contains(QPointF(1, 99)), "navigation keeps square bottom-left");
	Check(!right.contains(QPointF(99, 1)), "navigation rounds top-right");
	Check(!right.contains(QPointF(99, 99)), "navigation rounds bottom-right");
	auto outline = QImage(100, 100, QImage::Format_ARGB32_Premultiplied);
	outline.fill(Qt::transparent);
	{
		auto painter = QPainter(&outline);
		painter.setPen(QPen(Qt::red, 1));
		painter.setBrush(Qt::NoBrush);
		painter.drawPath(right);
	}
	Check(outline.pixelColor(14, 50).alpha() == 0,
		"navigation outline has no internal seam");
	const auto left = PanelShape(QRectF(0, 0, 100, 100), 14, Corners::Left);
	Check(!left.contains(QPointF(1, 1)), "left shape rounds the top left");
	Check(!left.contains(QPointF(1, 99)), "left shape rounds the bottom left");
	Check(left.contains(QPointF(99, 1)), "left shape keeps the top right");
	Check(left.contains(QPointF(99, 99)), "left shape keeps the bottom right");
	Check(left.contains(QPointF(1, 50)), "left shape reaches the left edge");
	const auto all = PanelShape(QRectF(10, 20, 100, 100), 14, Corners::All);
	Check(!all.contains(QPointF(11, 21)), "conversation rounds top-left");
	Check(all.contains(QPointF(60, 70)), "conversation keeps center");
	const auto narrow = PanelShape(QRectF(0, 0, 4, 8), 14, Corners::All);
	Check(narrow.contains(QPointF(2, 4)), "small panels retain their center");
	Check(narrow.boundingRect() == QRectF(0, 0, 4, 8),
		"oversized radius stays within panel bounds");
}

[[nodiscard]] Environment Supported() {
	return {
		.requested = true,
		.windowsBuild = kMinimumBackdropBuild,
		.transparencyEffects = true,
		.highContrast = false,
		.nativeFrame = false,
	};
}

void TestDecide() {
	const auto accepted = Decide(Supported());
	Check(accepted.backdrop == Backdrop::Acrylic, "supported system gets acrylic");
	Check(accepted.refusal == Refusal::None, "supported system has no refusal");

	auto notRequested = Supported();
	notRequested.requested = false;
	Check(
		Decide(notRequested).refusal == Refusal::NotRequested,
		"option off refuses");

	auto old = Supported();
	old.windowsBuild = 22620;
	Check(
		Decide(old).refusal == Refusal::OldWindows,
		"build below 22621 refuses");

	auto opaque = Supported();
	opaque.transparencyEffects = false;
	Check(
		Decide(opaque).refusal == Refusal::TransparencyOff,
		"transparency effects off refuses");

	auto contrast = Supported();
	contrast.highContrast = true;
	Check(
		Decide(contrast).refusal == Refusal::HighContrast,
		"high contrast refuses");

	auto native = Supported();
	native.nativeFrame = true;
	Check(
		Decide(native).refusal == Refusal::NativeFrame,
		"native frame refuses");

	const auto empty = Decide(Environment());
	Check(empty.backdrop == Backdrop::None, "default environment refuses");
	Check(
		empty.refusal == Refusal::NotRequested,
		"the request is checked first");
}

void TestLiveAllows() {
	Check(LiveAllows(Supported()), "supported system allows live");

	auto opaque = Supported();
	opaque.transparencyEffects = false;
	Check(!LiveAllows(opaque), "transparency off stops live material");

	auto contrast = Supported();
	contrast.highContrast = true;
	Check(!LiveAllows(contrast), "high contrast stops live material");

	auto notRequested = Supported();
	notRequested.requested = false;
	Check(LiveAllows(notRequested), "the request is a startup decision");
}

void TestMaterialMirror() {
	Check(!Ui::Material::Active(), "UI material starts inactive");
	auto values = std::vector<bool>();
	auto lifetime = rpl::lifetime();
	Ui::Material::ActiveValue() | rpl::on_next([&](bool active) {
		values.push_back(active);
	}, lifetime);
	Ui::Material::SetActive(true);
	Check(Ui::Material::Active(), "UI material publishes activation");
	Ui::Material::SetActive(true);
	Ui::Material::SetActive(false);
	Check(!Ui::Material::Active(), "UI material publishes fallback");
	Check(
		values == std::vector<bool>{ false, true, false },
		"UI material replays current state and suppresses duplicates");
}

void TestNames() {
	Check(
		std::string(RefusalName(Refusal::OldWindows)) == "old windows",
		"refusal names are readable");
	Check(
		std::string(RefusalName(Refusal::None)) == "none",
		"an accepted decision is named");
}

[[nodiscard]] bool Near(float64 a, float64 b) {
	return std::abs(a - b) < 0.005;
}

void TestMaterialFills() {
	const auto light = FillInputs{
		.surface = QColor(0xe9, 0xee, 0xf5),
		.text = QColor(0x13, 0x23, 0x35),
		.secondaryText = QColor(0x3a, 0x4b, 0x5f),
	};
	Check(Near(ComputeFill(Surface::Navigation, light).alphaF(), 0.52),
		"mockup light navigation keeps its floor");
	Check(Near(ComputeFill(Surface::Window, light).alphaF(), 0.50),
		"light window floor is raised until text is readable");
	const auto dark = FillInputs{
		.surface = QColor(0x1b, 0x28, 0x38),
		.text = QColor(0xf2, 0xf6, 0xfb),
		.secondaryText = QColor(0xc2, 0xcf, 0xdd),
		.dark = true,
	};
	const auto fill = ComputeFill(Surface::Navigation, dark);
	Check(Near(fill.alphaF(), 0.63),
		"dark navigation floor is raised until text is readable");
	Check(fill.rgb() == dark.surface.rgb(), "fill keeps surface color");
	for (const auto &inputs : { light, dark }) {
		const auto range = AcrylicRange(inputs.dark);
		const auto result = ComputeFill(Surface::Navigation, inputs);
		for (const auto &under : { range.darkest, range.brightest }) {
			const auto background = Composite(result, under);
			Check(Ui::CountContrast(inputs.text, background) >= 4.5
				&& Ui::CountContrast(inputs.secondaryText, background) >= 4.5,
				"both text colors read over the measured Acrylic range");
		}
	}
	const auto weak = FillInputs{
		.surface = QColor(255, 255, 255),
		.text = QColor(0, 0, 0),
		.secondaryText = QColor(0x99, 0x99, 0x99),
	};
	Check(Near(ComputeFill(Surface::Navigation, weak).alphaF(), 1.),
		"weak solid text needs opaque fill");
	const auto unreadable = FillInputs{
		.surface = QColor(128, 128, 128),
		.text = QColor(128, 128, 128),
		.secondaryText = QColor(128, 128, 128),
	};
	Check(Near(ComputeFill(Surface::Bar, unreadable).alphaF(), 1.),
		"unreadable custom theme falls back to opaque");
	const auto translucentText = FillInputs{
		.surface = QColor(255, 255, 255),
		.text = QColor(0, 0, 0, 128),
		.secondaryText = QColor(0, 0, 0, 128),
	};
	Check(Near(ComputeFill(Surface::Navigation, translucentText).alphaF(), 1.),
		"text alpha participates in the contrast target");
	const auto roles = std::array{
		Surface::Window, Surface::Navigation, Surface::Conversation,
		Surface::Bar, Surface::Composer, Surface::Popup,
	};
	const auto floors = std::array{
		std::pair(0.45, 0.50), std::pair(0.52, 0.60),
		std::pair(0.52, 0.60), std::pair(0.90, 0.90),
		std::pair(0.96, 0.96), std::pair(0.97, 0.97),
	};
	for (auto i = 0; i != int(roles.size()); ++i) {
		Check(Near(Floor(roles[i], false), floors[i].first), "light floor");
		Check(Near(Floor(roles[i], true), floors[i].second), "dark floor");
	}
	const auto border = BorderColor(light.text);
	Check(border.rgb() == light.text.rgb() && Near(border.alphaF(), 0.10),
		"border is primary text at ten percent");
	Check(Composite(QColor(0, 0, 0, 128), QColor(255, 255, 255))
		== QColor(127, 127, 127), "straight alpha composite rounds channels");
}

void TestMixFill() {
	const auto fill = QColor(23, 33, 43, 153);
	const auto tint = QColor(32, 43, 56);
	Check(Ui::Material::MixFill(fill, tint, 0.) == fill,
		"no progress keeps the exact fill");
	const auto full = Ui::Material::MixFill(fill, tint, 1.);
	Check(full.rgb() == tint.rgb() && full.alpha() == fill.alpha(),
		"full progress takes the tint color and keeps the fill alpha");
	const auto half = Ui::Material::MixFill(fill, tint, 0.5);
	Check(half.red() > fill.red()
		&& half.red() < tint.red()
		&& half.alpha() == fill.alpha(),
		"partial progress blends and keeps the fill alpha");
}

void TestChatColors() {
	auto dark = QColor(0x17, 0x21, 0x2b);
	dark.setAlphaF(0.90);
	const auto weak = QColor(0x70, 0x84, 0x99);
	const auto colors = ComputeChatColors({
		.barFill = dark,
		.barBorder = QColor(255, 255, 255, 26),
		.text = weak,
		.unreadText = weak,
		.accent = QColor(0x5e, 0xb5, 0xf7),
		.dark = true,
	});
	Check(colors.serviceBg == dark && colors.unreadBg == dark,
		"service and unread backgrounds use the bar fill");
	Check(colors.serviceBgSelected != dark
		&& colors.serviceBgSelected.alpha() == dark.alpha(),
		"selected service background shifts toward the accent");
	Check(colors.serviceBgSelected.blue() > dark.blue(),
		"selected service background moves in the accent's direction");
	const auto range = AcrylicRange(true);
	for (const auto &fill : { colors.serviceBg, colors.serviceBgSelected }) {
		for (const auto &under : { range.darkest, range.brightest }) {
			const auto background = Composite(fill, under);
			Check(Ui::CountContrast(colors.serviceFg, background) >= 4.5,
				"service text reads on plain and selected fills");
			Check(Ui::CountContrast(colors.unreadFg, background) >= 4.5,
				"unread bar text reads on the bar fill");
		}
	}
	const auto strong = QColor(0xf5, 0xf5, 0xf5);
	const auto unchanged = ComputeChatColors({
		.barFill = dark,
		.barBorder = QColor(255, 255, 255, 26),
		.text = strong,
		.unreadText = strong,
		.accent = QColor(0x5e, 0xb5, 0xf7),
		.dark = true,
	});
	Check(unchanged.serviceFg == strong,
		"already readable service text is unchanged");
	Check(!unchanged.serviceGround.isValid(),
		"without the soft tint nothing goes under service bubbles");
}

void TestSoftChatColors() {
	for (const auto isDark : { false, true }) {
		auto ground = isDark
			? QColor(0x1f, 0x2b, 0x38)
			: QColor(0xe9, 0xee, 0xf5);
		ground.setAlphaF(isDark ? 0.60 : 0.70);
		auto tint = isDark ? QColor(255, 255, 255) : QColor(0, 0, 0);
		tint.setAlphaF(isDark ? 0.07 : 0.06);
		const auto colors = ComputeChatColors({
			.barFill = isDark ? QColor(23, 33, 43) : QColor(255, 255, 255),
			.barBorder = QColor(128, 128, 128, 26),
			.text = QColor(0x70, 0x84, 0x99),
			.unreadText = QColor(0x53, 0x8b, 0xb4),
			.accent = QColor(0x40, 0xa7, 0xe3),
			.ground = ground,
			.softTint = tint,
			.dark = isDark,
		});
		auto solid = ground;
		solid.setAlpha(255);
		const auto wanted = Composite(tint, solid);
		const auto result = Composite(colors.serviceBg, solid);
		Check(std::abs(wanted.red() - result.red()) <= 2
			&& std::abs(wanted.green() - result.green()) <= 2
			&& std::abs(wanted.blue() - result.blue()) <= 2,
			"a soft service bubble looks like the soft tint on its panel");
		const auto strong = ComputeChatColors({
			.barFill = isDark ? QColor(23, 33, 43) : QColor(255, 255, 255),
			.barBorder = QColor(128, 128, 128, 26),
			.text = isDark ? QColor(0xf5, 0xf5, 0xf5) : QColor(0, 0, 0),
			.unreadText = QColor(0x53, 0x8b, 0xb4),
			.accent = QColor(0x40, 0xa7, 0xe3),
			.ground = ground,
			.softTint = tint,
			.dark = isDark,
		});
		auto faded = strong.serviceFg;
		faded.setAlphaF(0.65);
		Check(Ui::CountContrast(Composite(faded, result), result) >= 4.5,
			"faded service text reads on its panel");
		auto chosen = strong.serviceBg;
		chosen.setAlpha(192);
		Check(Ui::CountContrast(
			Composite(chosen, strong.serviceFg),
			strong.serviceFg) >= 4.5,
			"the count of a chosen reaction reads on it");
		Check(colors.serviceBgSelected.rgb() != colors.serviceBg.rgb(),
			"a selected soft bubble differs");
		Check(Ui::CountContrast(
			Composite(colors.unreadBg, solid),
			Composite(colors.serviceBg, solid)) >= 1.1,
			"the unread bubble stands out from the dates");
		Check(Ui::CountContrast(
			Composite(colors.unreadBorder, solid),
			solid) >= 1.8,
			"the unread line is visible on the chat");
		Check(colors.serviceGround.alphaF() > 0.9,
			"a nearly solid ground goes under bubbles over pictures");
		const auto range = AcrylicRange(isDark);
		for (const auto &under : {
			Composite(ground, range.darkest),
			Composite(ground, range.brightest),
			Composite(colors.serviceGround, QColor(0, 0, 0)),
			Composite(colors.serviceGround, QColor(255, 255, 255)),
		}) {
			for (const auto &fill : {
				colors.serviceBg,
				colors.serviceBgSelected,
			}) {
				const auto background = Composite(fill, under);
				Check(Ui::CountContrast(colors.serviceFg, background) >= 4.5,
					"soft service text reads on panels and pictures");
			}
			Check(Ui::CountContrast(
				colors.unreadFg,
				Composite(colors.unreadBg, under)) >= 4.5,
				"soft unread bubble text reads");
		}
	}
}

void TestReadableOver() {
	const auto surface = QColor(255, 255, 255);
	const auto grey = QColor(0x99, 0x99, 0x99);
	const auto readable = ReadableOver(grey, surface, Surface::Navigation, false);
	auto fill = surface;
	fill.setAlphaF(Floor(Surface::Navigation, false));
	const auto range = AcrylicRange(false);
	Check(Ui::CountContrast(readable, Composite(fill, range.darkest)) >= 4.5
		&& Ui::CountContrast(readable, Composite(fill, range.brightest)) >= 4.5,
		"adjusted text reads over both navigation backdrops");
	Check(readable.lightness() < grey.lightness(), "light theme text darkens");
	const auto strong = QColor(0x13, 0x23, 0x35);
	Check(ReadableOver(strong, QColor(0xe9, 0xee, 0xf5), Surface::Navigation, false)
		== strong, "already readable text is unchanged");
}

void TestMaterialFillMirror() {
	Ui::Material::SetActive(true);
	auto count = 0;
	auto lifetime = rpl::lifetime();
	Ui::Material::FillsChanged() | rpl::on_next([&] {
		++count;
	}, lifetime);
	auto fill = QColor(233, 238, 245);
	fill.setAlphaF(0.78);
	const auto border = BorderColor(QColor(19, 35, 53));
	Ui::Material::SetFills({ { Surface::Navigation, fill } },
		{ { Surface::Navigation, border } });
	Check(Ui::Material::Fill(Surface::Navigation) == fill,
		"UI mirror publishes the material fill");
	Check(Ui::Material::Border(Surface::Navigation) == border,
		"UI mirror publishes border");
	Ui::Material::SetActive(false);
	fill.setAlpha(255);
	Ui::Material::SetFills({ { Surface::Navigation, fill } },
		{ { Surface::Navigation, border } });
	Check(Ui::Material::Fill(Surface::Navigation) == fill,
		"UI mirror publishes opaque fallback");
	Check(count == 2, "each completed fill publication notifies once");
}

void TestPaintFillReplaces() {
	auto image = QImage(8, 8, QImage::Format_ARGB32_Premultiplied);
	image.fill(QColor(255, 0, 0));
	{
		auto p = QPainter(&image);
		p.setCompositionMode(QPainter::CompositionMode_Multiply);
		for (auto i = 0; i != 5; ++i) {
			Ui::Material::PaintFill(p, image.rect(), QColor(0, 0, 255, 128));
		}
		Check(p.compositionMode() == QPainter::CompositionMode_Multiply,
			"fill restores the painter composition mode");
	}
	Check(image.pixelColor(3, 3) == QColor(0, 0, 255, 128),
		"repeated fills replace alpha and color");
	image.fill(QColor(255, 0, 0));
	{
		auto p = QPainter(&image);
		p.setClipRect(QRect(2, 2, 2, 2));
		Ui::Material::PaintFill(p, image.rect(), QColor(0, 0, 255, 128));
	}
	Check(image.pixelColor(0, 0) == QColor(255, 0, 0),
		"fill respects the existing clip");
	Check(image.pixelColor(2, 2) == QColor(0, 0, 255, 128),
		"fill covers the clipped region");
}

void TestShapeAndSurfaceFill() {
	auto image = QImage(12, 12, QImage::Format_ARGB32_Premultiplied);
	image.fill(Qt::transparent);
	auto shape = QPainterPath();
	shape.addRoundedRect(QRectF(2, 2, 8, 8), 3, 3);
	{
		auto p = QPainter(&image);
		Ui::Material::PaintFill(p, shape, QColor(10, 20, 30, 128));
		Check(!p.testRenderHint(QPainter::Antialiasing),
			"shape fill restores antialiasing state");
	}
	Check(image.pixelColor(6, 6).alpha() == 128,
		"path interior has the requested alpha");
	Check(image.pixelColor(0, 0).alpha() == 0,
		"path leaves outside pixels untouched");
	const auto solid = style::internal::OwnedColor(QColor(40, 50, 60));
	const auto material = QColor(10, 20, 30, 128);
	Ui::Material::SetFills({ { Surface::Navigation, material } }, {});
	for (const auto active : { false, true }) {
		Ui::Material::SetActive(active);
		image.fill(Qt::transparent);
		{
			auto p = QPainter(&image);
			Ui::Material::PaintSurface(p, image.rect(),
				Surface::Navigation, solid.color());
		}
		const auto expected = (active ? material : solid.color()->c).rgba();
		Check(image.pixelColor(6, 6).rgba() == expected,
			"surface chooses material or the exact solid color");
		image.fill(Qt::transparent);
		{
			auto p = QPainter(&image);
			Ui::Material::PaintSurface(
				p,
				shape,
				Surface::Navigation,
				solid.color());
		}
		Check(image.pixelColor(6, 6).rgba() == expected,
			"path surface chooses material or solid");
	}
	Ui::Material::SetActive(false);
}

void TestWidgetMaterialBindings() {
	auto widget = QWidget();
	Ui::Material::SetOpaquePaint(&widget, true);
	Check(widget.testAttribute(Qt::WA_OpaquePaintEvent), "solid widget opaque");
	Ui::Material::SetActive(true);
	Check(!widget.testAttribute(Qt::WA_OpaquePaintEvent), "material clears opaque");
	Ui::Material::SetOpaquePaint(&widget, false);
	Ui::Material::SetActive(false);
	Check(!widget.testAttribute(Qt::WA_OpaquePaintEvent),
		"fallback preserves animation's non-opaque intent");
	Ui::Material::SetOpaquePaint(&widget, true);
	const auto children = widget.children().size();
	Ui::Material::SetOpaquePaint(&widget, true);
	Ui::Material::RepaintOnFillsChanged(&widget);
	Ui::Material::RepaintOnFillsChanged(&widget);
	Check(widget.children().size() == children,
		"repeated binding reuses the widget's state");
	Check(widget.testAttribute(Qt::WA_OpaquePaintEvent),
		"animation end restores solid opacity");
	auto temporary = new QWidget();
	Ui::Material::SetOpaquePaint(temporary, true);
	Ui::Material::RepaintOnFillsChanged(temporary);
	delete temporary;
	Ui::Material::SetActive(true);
	Ui::Material::SetFills({ { Surface::Navigation, QColor(1, 2, 3, 128) } }, {});
	Ui::Material::SetActive(false);
}

void TestReplaceFill() {
	const auto first = QColor(1, 2, 3, 128);
	const auto second = QColor(9, 2, 3, 128);
	Ui::Material::SetActive(true);
	Ui::Material::SetFills({ { Surface::Conversation, first } }, {});
	class Painted final : public QWidget {
	public:
		int count = 0;

	protected:
		void paintEvent(QPaintEvent *e) override {
			++count;
		}

	};
	auto widget = Painted();
	widget.setAttribute(Qt::WA_DontShowOnScreen);
	widget.resize(8, 8);
	widget.show();
	QApplication::processEvents();
	Ui::Material::RepaintOnFillsChanged(&widget);
	auto changes = 0;
	auto lifetime = rpl::lifetime();
	Ui::Material::FillsChanged() | rpl::on_next([&] {
		++changes;
	}, lifetime);
	const auto painted = widget.count;
	const auto revision = Ui::Material::Revision();
	Ui::Material::ReplaceFill(Surface::Conversation, second);
	Check(Ui::Material::Fill(Surface::Conversation) == second,
		"replaced fill is used");
	Check(!changes && (Ui::Material::Revision() == revision),
		"replaced fill ends no animations");
	QApplication::processEvents();
	Check(widget.count > painted, "replaced fill repaints the widget");
	Ui::Material::SetActive(false);
}

void TestWindowGlowDrift() {
	const auto frame = [](std::optional<float64> drift) {
		auto result = QImage(400, 300, QImage::Format_ARGB32_Premultiplied);
		result.fill(Qt::transparent);
		auto p = QPainter(&result);
		if (drift) {
			Ui::Brand::PaintWindowGlow(p, result.rect(), true, 1., *drift);
		} else {
			Ui::Brand::PaintWindowGlow(p, result.rect(), true, 1.);
		}
		return result;
	};
	const auto still = frame(std::nullopt);
	Check(frame(0.) == still && frame(1.) == still,
		"glow pass starts and ends at the still frame");
	Check(frame(0.5) != still, "glow moves");
	for (auto i = 0; i != 20; ++i) {
		const auto now = frame(i / 20.);
		auto top = 0;
		for (auto x = 0; x != now.width(); ++x) {
			top = std::max(top, qAlpha(now.pixel(x, 0)));
		}
		Check(top <= 2, "glow fades out before the title bar");
	}
}

class CaptureWidget final : public QWidget {
public:
	explicit CaptureWidget(const style::color &solid) : _solid(solid) {
		resize(8, 8);
		setAttribute(Qt::WA_NoSystemBackground);
	}

	Fn<void()> beforePaint;
	bool observedScope = false;

protected:
	void paintEvent(QPaintEvent *) override {
		auto p = QPainter(this);
		observedScope = Ui::Material::Grabbing();
		if (beforePaint) {
			beforePaint();
		}
		p.fillRect(rect(), QColor(90, 80, 70));
		Ui::Material::PaintSurface(p, rect(), Surface::Navigation, _solid);
		p.fillRect(QRect(2, 2, 2, 2), Qt::red);
	}

private:
	const style::color &_solid;

};

void TestGrabScopeNests() {
	using Ui::Material::GrabScope;
	using Ui::Material::Grabbing;
	static_assert(!std::is_copy_constructible_v<GrabScope>);
	static_assert(!std::is_move_constructible_v<GrabScope>);
	Check(!Grabbing(), "not grabbing initially");
	{
		auto outer = GrabScope();
		Check(Grabbing(), "grabbing inside a scope");
		{
			auto inner = GrabScope();
			Check(Grabbing(), "grabbing inside nested scopes");
		}
		Check(Grabbing(), "outer scope still grabbing");
	}
	Check(!Grabbing(), "not grabbing after scopes end");
}

void TestScopedSurfacePainting() {
	const auto solid = style::internal::OwnedColor(QColor(40, 50, 60));
	const auto sentinel = QColor(200, 10, 30);
	auto image = QImage(8, 8, QImage::Format_ARGB32_Premultiplied);
	image.fill(sentinel);
	Ui::Material::SetActive(true);
	Ui::Material::SetFills({ { Surface::Navigation, QColor(0, 0, 255, 128) } }, {});
	{
		auto scope = Ui::Material::GrabScope();
		auto p = QPainter(&image);
		Ui::Material::PaintSurface(p, image.rect(),
			Surface::Navigation, solid.color());
		Check(image.pixelColor(6, 6).alpha() == 0,
			"rect role fill is absent during a content grab");
		p.fillRect(image.rect(), sentinel);
		auto shape = QPainterPath();
		shape.addRect(image.rect());
		Ui::Material::PaintSurface(
			p,
			shape,
			Surface::Navigation,
			solid.color());
		Check(image.pixelColor(6, 6).alpha() == 0,
			"path role fill is absent during a content grab");
		p.fillRect(image.rect(), sentinel);
		Ui::Material::PaintAnimationBackground(p, image.rect(),
			Surface::Navigation, solid.color());
		Check(image.pixelColor(6, 6).alpha() == 0,
			"nested animation background is absent during a grab");
		Ui::Material::SetActive(false);
		Ui::Material::PaintSurface(p, image.rect(),
			Surface::Navigation, solid.color());
		Check(image.pixelColor(6, 6).rgba() == solid.color()->c.rgba(),
			"fallback paints solid even before a grab scope ends");
	}
}

void TestContentGrabs() {
	const auto solid = style::internal::OwnedColor(QColor(40, 50, 60));
	auto widget = CaptureWidget(solid.color());
	Ui::Material::SetActive(true);
	Ui::Material::SetFills({ { Surface::Navigation, QColor(0, 0, 255, 128) } }, {});
	for (const auto opaque : { false, true }) {
		widget.setAttribute(Qt::WA_OpaquePaintEvent, opaque);
		const auto cache = Ui::Material::Grab(&widget).toImage();
		Check(widget.observedScope, "widget paints within the grab scope");
		Check(cache.pixelColor(6, 6).alpha() == 0,
			"content cache has no material background");
		Check(cache.pixelColor(2, 2) == QColor(Qt::red),
			"content cache retains foreground pixels");
		Check(widget.testAttribute(Qt::WA_OpaquePaintEvent) == opaque,
			"capture preserves the target's opaque attribute");
		Check(!Ui::Material::Grabbing(), "capture ends its scope");
		const auto cropped = Ui::Material::GrabOpaque(
			&widget, QRect(1, 1, 4, 4), solid.color()).toImage();
		Check(cropped.size() == QSize(4, 4), "content grab respects its crop");
		Check(cropped.pixelColor(0, 0).alpha() == 0,
			"material GrabOpaque also captures content only");
		Check(cropped.pixelColor(1, 1) == QColor(Qt::red),
			"cropped content retains the correct foreground position");
	}
	widget.beforePaint = [] { Ui::Material::SetActive(false); };
	const auto changed = Ui::Material::Grab(&widget).toImage();
	Check(changed.pixelColor(6, 6).rgba() == solid.color()->c.rgba(),
		"fallback during capture produces the solid surface");
	Check(!Ui::Material::Grabbing(), "state changes do not leak a grab scope");
	widget.beforePaint = nullptr;
	Check(Ui::Material::Grab(&widget).toImage()
			== Ui::GrabWidget(&widget).toImage(),
		"inactive capture matches the upstream capture");
	Check(Ui::Material::GrabOpaque(&widget, QRect(), solid.color()).toImage()
			== Ui::GrabOpaque(&widget, QRect(), solid.color()->c).toImage(),
		"inactive opaque capture matches the upstream capture");
}

void TestAnimationBackgroundDensity() {
	const auto solid = style::internal::OwnedColor(QColor(40, 50, 60));
	auto widget = CaptureWidget(solid.color());
	Ui::Material::SetActive(true);
	Ui::Material::SetFills({ { Surface::Navigation, QColor(0, 0, 255, 128) } }, {});
	const auto cache = Ui::Material::Grab(&widget);
	for (const auto progress : { 0., 0.25, 0.5, 0.75, 1. }) {
		auto image = QImage(8, 8, QImage::Format_ARGB32_Premultiplied);
		image.fill(Qt::transparent);
		{
			auto p = QPainter(&image);
			Ui::Material::PaintAnimationBackground(p, image.rect(),
				Surface::Navigation, solid.color());
			p.setOpacity(1. - progress);
			p.drawPixmap(0, 0, cache);
			p.setOpacity(progress);
			p.drawPixmap(0, 0, cache);
		}
		Check(image.pixelColor(6, 6) == QColor(0, 0, 255, 128),
			"cross-fade content keeps a constant material background");
	}
	Ui::Material::SetActive(false);
}

void TestControlFill() {
	const auto colors = Ui::SoftControlColors{
		.windowBg = QColor(0xff, 0xff, 0xff),
		.boxBg = QColor(0xf4, 0xf6, 0xf8),
		.windowBgOver = QColor(0xf1, 0xf1, 0xf1),
		.hover = QColor(0, 0, 0, 15),
	};
	Check(
		Ui::ResolveControlFill(colors.windowBg, colors).alpha() == 0,
		"window color is skipped");
	Check(
		Ui::ResolveControlFill(colors.boxBg, colors).alpha() == 0,
		"box color is skipped");
	Check(
		Ui::ResolveControlFill(colors.windowBgOver, colors) == colors.hover,
		"opaque hover becomes the soft hover");
	const auto filled = QColor(0x40, 0xa7, 0xe3);
	Check(
		Ui::ResolveControlFill(filled, colors) == filled,
		"a filled button keeps its fill");
	const auto translucent = QColor(0xff, 0xff, 0xff, 0x80);
	Check(
		Ui::ResolveControlFill(translucent, colors) == translucent,
		"a translucent fill is unchanged");
	Check(!Ui::SoftControls(), "soft controls are off by default");
}

void TestButtonRadius() {
	Check(Ui::ResolveButtonRadius(0, 34, 0, 4) == 4,
		"an unset hook keeps the toolkit radius");
	Check(Ui::ResolveButtonRadius(6, 42, 0, 4) == 6,
		"an unset hook keeps a style radius");
	Check(Ui::ResolveButtonRadius(0, 34, 10, 4) == 10,
		"the soft radius replaces the toolkit radius");
	Check(Ui::ResolveButtonRadius(6, 42, 10, 4) == 10
		&& Ui::ResolveButtonRadius(6, 36, 10, 4) == 10
		&& Ui::ResolveButtonRadius(8, 34, 10, 4) == 10
		&& Ui::ResolveButtonRadius(8, 26, 10, 4) == 10,
		"an old button radius becomes the soft radius");
	Check(Ui::ResolveButtonRadius(4, 18, 10, 4) == 4
		&& Ui::ResolveButtonRadius(5, 11, 10, 4) == 5
		&& Ui::ResolveButtonRadius(9, 18, 10, 4) == 9,
		"a badge keeps its style radius");
	Check(Ui::ResolveButtonRadius(6, 36, 0, 4) == 6,
		"an unset hook keeps an old button radius");
	Check(Ui::ResolveButtonRadius(20, 40, 10, 4) == 20,
		"a pill style stays a pill");
	Check(Ui::ResolveButtonRadius(0, 16, 10, 4) == 8,
		"the soft radius never exceeds half the height");
}

void TestBoxButtonHeight() {
	Check(Ui::BoxButtonHeight(42) == 42,
		"an unset hook keeps the height of a box button");
	Ui::SetSoftBoxButtonHeight(36);
	Check(Ui::BoxButtonHeight(42) == 36 && Ui::BoxButtonHeight(38) == 36,
		"a tall box button gets the soft height");
	Check(Ui::BoxButtonHeight(34) == 34,
		"a usual box button keeps its height");
	Ui::SetSoftBoxButtonHeight(0);
}

void TestButtonTint() {
	using namespace Window::Material;
	struct Case {
		const char *name;
		QColor label;
		QColor ground;
		bool dark;
	};
	const auto cases = std::array{
		Case{ "day link", QColor(0x16, 0x8a, 0xcd), QColor(0xff, 0xff, 0xff), false },
		Case{ "night link", QColor(0x6a, 0xb2, 0xf2), QColor(0x23, 0x31, 0x41), true },
		Case{ "day red", QColor(0xd1, 0x4e, 0x4e), QColor(0xff, 0xff, 0xff), false },
		Case{ "night red", QColor(0xec, 0x39, 0x42), QColor(0x23, 0x31, 0x41), true },
		Case{ "green on cream", QColor(0x2e, 0x9d, 0x4a), QColor(0xff, 0xf8, 0xe7), false },
		Case{ "yellow on plum", QColor(0xf2, 0xc9, 0x4c), QColor(0x1f, 0x1a, 0x2e), true },
	};
	for (const auto &c : cases) {
		const auto computed = ComputeButtonTint(c.label, { c.ground }, c.dark);
		Check(computed.has_value(), c.name);
		const auto tint = computed.value_or(ButtonTint());
		Check(Near(tint.rest.alphaF(), c.dark ? 0.20 : 0.14), c.name);
		Check(Near(tint.over.alphaF(), c.dark ? 0.28 : 0.22), c.name);
		Check(tint.rest.rgb() == c.label.rgb(), c.name);
		Check(tint.over.rgb() == c.label.rgb(), c.name);
		Check(
			Ui::CountContrast(tint.label, Composite(tint.over, c.ground))
				>= 4.5,
			c.name);
	}
	const auto white = QColor(0xff, 0xff, 0xff);
	const auto link = QColor(0x16, 0x8a, 0xcd);
	Check(ComputeButtonTint(link, { white }, false)->label != link,
		"a weak label is moved");
	const auto black = QColor(0, 0, 0);
	Check(ComputeButtonTint(black, { white }, false)->label == black,
		"a readable label is kept");
	const auto grey = QColor(0xc0, 0xc0, 0xc0);
	const auto both = *ComputeButtonTint(link, { white, grey }, false);
	Check(
		Ui::CountContrast(both.label, Composite(both.over, white)) >= 4.5
			&& Ui::CountContrast(both.label, Composite(both.over, grey))
				>= 4.5,
		"the label reads on every ground");
	Check(!ComputeButtonTint(link, { white, black }, false),
		"no tint where no label can read");
}

void TestBrandButtonReads() {
	for (const auto over : { false, true }) {
		for (const auto &stop : Ui::Brand::GradientStops(over)) {
			Check(
				Ui::CountContrast(Ui::Brand::LabelColor(), stop.second) >= 4.5,
				"the brand label reads on its gradient");
		}
	}
}

void TestIconHoverStronger() {
	const auto white = QColor(0xff, 0xff, 0xff);
	const auto rest = ReadableOver(
		QColor(0x99, 0x99, 0x99),
		white,
		Surface::Navigation,
		false,
		3.);
	const auto over = ReadableOver(
		QColor(0x8a, 0x8a, 0x8a),
		white,
		Surface::Navigation,
		false,
		4.5);
	Check(
		Ui::CountContrast(over, white) > Ui::CountContrast(rest, white),
		"a raised hover icon stays stronger than its resting icon");
}

void TestRowHoverTextReads() {
	for (const auto dark : { false, true }) {
		const auto surface = dark
			? QColor(0x17, 0x21, 0x2b)
			: QColor(0xff, 0xff, 0xff);
		const auto grey = dark
			? QColor(0x7f, 0x91, 0xa4)
			: QColor(0x91, 0x91, 0x91);
		auto tint = dark ? QColor(0xf5, 0xf5, 0xf5) : QColor(0, 0, 0);
		tint.setAlphaF(dark ? 0.07 : 0.06);
		auto fill = surface;
		fill.setAlphaF(Floor(Surface::Navigation, dark));
		const auto text = ReadableOver(
			grey,
			surface,
			Surface::Navigation,
			dark,
			5.4);
		const auto range = AcrylicRange(dark);
		for (const auto &under : { range.darkest, range.brightest }) {
			const auto hover = Composite(tint, Composite(fill, under));
			Check(
				Ui::CountContrast(text, hover) >= 4.5,
				"row text keeps 4.5:1 under the hover tint");
		}
	}
}

void TestSelectedTintTextReads() {
	struct Case {
		const char *name;
		QColor surface;
		QColor accent;
		QColor message;
		QColor link;
		bool dark;
	};
	const auto cases = std::array{
		Case{
			"day",
			QColor(0xff, 0xff, 0xff),
			QColor(0x40, 0xa7, 0xe3),
			QColor(0x91, 0x91, 0x91),
			QColor(0x16, 0x8a, 0xcd),
			false },
		Case{
			"night",
			QColor(0x17, 0x21, 0x2b),
			QColor(0x52, 0x88, 0xc1),
			QColor(0x91, 0xa3, 0xb5),
			QColor(0x6a, 0xb3, 0xf3),
			true },
		Case{
			"green night",
			QColor(0x28, 0x2e, 0x33),
			QColor(0x3f, 0xc1, 0xb0),
			QColor(0xa3, 0xa7, 0xae),
			QColor(0x4b, 0xe1, 0xc3),
			true },
	};
	for (const auto &c : cases) {
		const auto tint = Ui::Material::SelectedTint(c.accent, c.dark);
		Check(tint.rgb() == c.accent.rgb() && tint.alpha() < 255, c.name);
		auto fill = c.surface;
		fill.setAlphaF(Floor(Surface::Navigation, c.dark));
		const auto range = AcrylicRange(c.dark);
		for (const auto &text : { c.message, c.link }) {
			const auto color = ReadableOver(
				text,
				c.surface,
				Surface::Navigation,
				c.dark,
				5.4);
			for (const auto &under : { range.darkest, range.brightest }) {
				const auto ground = Composite(tint, Composite(fill, under));
				Check(
					Ui::CountContrast(color, ground) >= 4.5,
					"text keeps 4.5:1 on the selected tint");
			}
		}
	}
}

void TestAmbientFill() {
	struct Case {
		const char *name;
		QColor surface;
		std::vector<QColor> texts;
		bool dark;
	};
	const auto cases = std::array{
		Case{ "day", QColor(0xff, 0xff, 0xff),
			{ QColor(0x99, 0x99, 0x99), QColor(0x16, 0x8a, 0xcd) }, false },
		Case{ "night", QColor(0x17, 0x21, 0x2b),
			{ QColor(0x70, 0x84, 0x99), QColor(0x6a, 0xb3, 0xf3) }, true },
		Case{ "green night", QColor(0x28, 0x2e, 0x33),
			{ QColor(0x84, 0x8b, 0x93), QColor(0x4b, 0xe1, 0xc3) }, true },
		Case{ "cream", QColor(0xf4, 0xec, 0xdf),
			{ QColor(0x9a, 0x8f, 0x80), QColor(0xb0, 0x5a, 0x20) }, false },
	};
	const auto colors = std::vector<QColor>{
		QColor(0xff, 0x84, 0x5e), QColor(0xfe, 0xbb, 0x5b),
		QColor(0xb6, 0x94, 0xf9), QColor(0x9a, 0xd1, 0x64),
		QColor(0x5b, 0xcb, 0xe3), QColor(0x5c, 0xaf, 0xfa),
		QColor(0xff, 0x8a, 0xac), QColor(0x40, 0xa7, 0xe3),
		QColor(0xff, 0x00, 0x00), QColor(0x00, 0x00, 0xff),
	};
	for (const auto &c : cases) {
		auto fill = c.surface;
		fill.setAlphaF(Floor(Surface::Conversation, c.dark));
		const auto range = AcrylicRange(c.dark);
		auto grounds = std::vector<QColor>();
		auto strongest = 0;
		for (const auto &color : colors) {
			const auto tinted = AmbientFill(fill, color, c.dark);
			Check(tinted.alpha() == fill.alpha(), "tint keeps the alpha");
			Check(Ui::CountContrast(tinted, fill) <= 1.13,
				"tint keeps the brightness near the panel's");
			const auto shift = [&](int now, int was, int to) {
				return (to >= was) ? (now - was) : (was - now);
			};
			const auto distance = std::abs(tinted.red() - fill.red())
				+ std::abs(tinted.green() - fill.green())
				+ std::abs(tinted.blue() - fill.blue());
			Check(distance >= 8, "tint is visible");
			strongest = std::max(strongest, distance);
			const auto spread = [](const QColor &value) {
				return std::max({ value.red(), value.green(), value.blue() })
					- std::min({ value.red(), value.green(), value.blue() });
			};
			Check(shift(spread(tinted), 0, spread(color)) > 0, c.name);
			for (const auto &under : { range.darkest, range.brightest }) {
				grounds.push_back(Composite(tinted, under));
			}
		}
		for (const auto &text : c.texts) {
			const auto readable = Ui::EnsureTextContrast(text, grounds, 4.5);
			for (const auto &ground : grounds) {
				Check(Ui::CountContrast(readable, ground) >= 4.5,
					"text reads on every tint");
			}
		}
		std::cout << "Ambient, " << c.name << ": strongest shift "
			<< strongest << std::endl;
	}
	const auto fill = QColor(0x17, 0x21, 0x2b, 153);
	Check(AmbientFill(fill, fill, true).rgba() == fill.rgba(),
		"the panel's own color changes nothing");
}

} // namespace

namespace crl {

rpl::producer<> on_main_update_requests() {
	return rpl::never<>();
}

} // namespace crl

void TestSelectionGlideRect() {
	const auto from = QRect(0, 62, 300, 62);
	const auto to = QRect(0, 310, 300, 80);
	Check(
		Ui::SelectionGlideRect(from, to, 0.) == from,
		"glide starts at the old row");
	Check(
		Ui::SelectionGlideRect(from, to, 1.) == to,
		"glide ends at the new row");
	Check(
		Ui::SelectionGlideRect(from, to, 0.5) == QRect(0, 186, 300, 71),
		"glide moves and resizes halfway");
	Check(
		Ui::SelectionGlideRect(to, from, 0.5) == QRect(0, 186, 300, 71),
		"glide works upwards");
}

void TestSelectionSpring() {
	const auto row = [](int top) { return QRect(8, top, 300, 62); };
	const auto step = 0.008;
	{
		auto spring = Ui::SelectionSpring();
		spring.start(row(0), row(400));
		Check(spring.rect(row(400)) == row(0), "spring glide starts at the old row");
		auto last = 0;
		auto forward = true;
		auto inside = true;
		auto arrived = -1;
		for (auto i = 0; i != 50; ++i) {
			const auto moving = spring.advance(step);
			const auto top = spring.rect(row(400)).y();
			forward = forward && (top >= last);
			inside = inside && (top <= 400);
			last = top;
			if (!moving && arrived < 0) {
				arrived = i;
			}
		}
		Check(forward, "spring glide only moves forward");
		Check(inside, "spring glide never passes the new row");
		Check(arrived >= 0 && last == 400, "spring glide arrives within 400 ms");
		Check(spring.area(row(400)) == QRect(8, 0, 300, 462),
			"spring glide repaints from the old row to the new one");
	}
	{
		auto spring = Ui::SelectionSpring();
		spring.start(row(0), row(400));
		auto before = 0;
		auto at = 0;
		for (auto i = 0; i != 8; ++i) {
			before = at;
			spring.advance(step);
			at = spring.rect(row(400)).y();
		}
		const auto pace = at - before;
		spring.start(spring.rect(row(400)), row(600));
		Check(spring.rect(row(600)).y() == at, "a turned spring glide stays where it is");
		spring.advance(step);
		const auto next = spring.rect(row(600)).y() - at;
		Check(pace > 10 && next >= pace && next < 2 * pace,
			"a turned spring glide keeps its speed");
		Check(spring.rect(row(630)).y() == spring.rect(row(600)).y() + 30,
			"a moved target moves the spring glide with it");
	}
	{
		auto spring = Ui::SelectionSpring();
		spring.start(row(0), row(400));
		for (auto i = 0; i != 8; ++i) {
			spring.advance(step);
		}
		const auto turn = spring.rect(row(400));
		spring.start(turn, row(0));
		auto lowest = turn.y();
		auto highest = turn.y();
		auto moving = true;
		for (auto i = 0; moving && i != 200; ++i) {
			moving = spring.advance(step);
			const auto top = spring.rect(row(0)).y();
			lowest = std::max(lowest, top);
			highest = std::min(highest, top);
		}
		Check(!moving && spring.rect(row(0)) == row(0),
			"a spring glide turned back arrives where it came from");
		Check(lowest > turn.y(), "a spring glide turned back slows before it turns");
		Check(highest == 0, "a spring glide turned back does not pass its start");
		const auto area = spring.area(row(0));
		Check(area.y() == 0 && area.bottom() >= lowest + 62 - 1,
			"a spring glide turned back repaints as far as it went");
	}
	{
		const auto response = Ui::kQuickSpringResponse;
		auto usual = Ui::SelectionSpring();
		auto quick = Ui::SelectionSpring();
		usual.start(row(0), row(124));
		quick.start(row(0), row(124), response);
		auto inside = true;
		auto arrived = -1;
		for (auto i = 0; i != 13; ++i) {
			usual.advance(step);
			const auto moving = quick.advance(step, response);
			inside = inside && (quick.rect(row(124)).y() <= 124);
			if (!moving && arrived < 0) {
				arrived = i;
			}
			if (i == 3) {
				Check(quick.rect(row(124)).y() > 2 * usual.rect(row(124)).y(),
					"a quick spring glide is well ahead after 32 ms");
			}
		}
		Check(inside, "a quick spring glide never passes the new row");
		Check(arrived >= 0 && quick.rect(row(124)) == row(124),
			"a quick spring glide arrives within 104 ms");
		Check(usual.rect(row(124)) != row(124),
			"the usual spring glide is still on its way then");

		auto late = Ui::SelectionSpring();
		late.start(row(0), row(124), response);
		Check(!late.advance(0.12, response) && late.rect(row(124)) == row(124),
			"one late frame lands a quick spring glide");
	}
	{
		const auto response = Ui::kPressSpringResponse;
		auto usual = Ui::SelectionSpring();
		auto press = Ui::SelectionSpring();
		auto quick = Ui::SelectionSpring();
		usual.start(row(0), row(310));
		press.start(row(0), row(310), response);
		quick.start(row(0), row(310), Ui::kQuickSpringResponse);
		auto inside = true;
		auto arrived = -1;
		for (auto i = 0; i != 35; ++i) {
			usual.advance(step);
			quick.advance(step, Ui::kQuickSpringResponse);
			const auto moving = press.advance(step, response);
			const auto top = press.rect(row(310)).y();
			inside = inside && (top <= 310);
			if (!moving && arrived < 0) {
				arrived = i;
			}
			if (i == 11) {
				Check(top >= 310 * 85 / 100,
					"a glide started on press is nearly there 96 ms later");
				Check(top > usual.rect(row(310)).y()
					&& top < quick.rect(row(310)).y(),
					"its pace is between the usual and the quick one");
			}
		}
		Check(inside, "a glide started on press never passes the row");
		Check(arrived >= 0 && press.rect(row(310)) == row(310),
			"a glide started on press arrives within 280 ms");
	}
}

void TestAdvancedMotion() {
	auto seen = std::vector<bool>();
	auto lifetime = rpl::lifetime();
	Ui::AdvancedMotionValue() | rpl::on_next([&](bool value) {
		seen.push_back(value);
	}, lifetime);
	Check(!Ui::AdvancedMotion(), "advanced motion is off until set");
	Ui::SetAdvancedMotion(true);
	Ui::SetAdvancedMotion(true);
	Check(Ui::AdvancedMotion(), "advanced motion follows the push");
	Ui::SetAdvancedMotion(false);
	Check(seen == std::vector<bool>{ false, true, false },
		"advanced motion reports each change once");
}

void TestSpringValue() {
	const auto step = 0.008;
	auto spring = Ui::SpringValue();
	spring.retarget(100.);
	auto last = 0.;
	auto passed = false;
	auto backwards = false;
	auto settledAt = -1.;
	for (auto i = 1; i <= 125; ++i) {
		spring.advance(step);
		passed = passed || (spring.value > 100.);
		backwards = backwards || (spring.value < last);
		last = spring.value;
		if (settledAt < 0. && spring.settled(0.5)) {
			settledAt = i * step;
		}
	}
	Check(!passed, "spring does not pass its target");
	Check(!backwards, "spring from rest only moves forward");
	Check(settledAt > 0.15 && settledAt < 0.4,
		"spring arrives in a bounded time");

	auto once = Ui::SpringValue();
	auto twice = Ui::SpringValue();
	once.retarget(100.);
	twice.retarget(100.);
	once.advance(0.016);
	twice.advance(0.008);
	twice.advance(0.008);
	Check(std::abs(once.value - twice.value) < 1e-9
		&& std::abs(once.velocity - twice.velocity) < 1e-7,
		"spring is the same at any frame rate");

	auto turned = Ui::SpringValue();
	turned.retarget(100.);
	for (auto i = 0; i != 5; ++i) {
		turned.advance(step);
	}
	const auto value = turned.value;
	const auto speed = turned.velocity;
	turned.retarget(300.);
	Check(speed > 0. && turned.value == value && turned.velocity == speed,
		"a farther target keeps place and speed");
	turned.retarget(0.);
	Check(turned.velocity == speed, "a target behind keeps the speed");
	auto low = turned.value;
	for (auto i = 0; i != 125; ++i) {
		turned.advance(step);
		low = std::min(low, turned.value);
	}
	Check(low >= 0. && turned.settled(0.5),
		"turning back arrives without passing");

	auto close = Ui::SpringValue();
	close.retarget(100.);
	for (auto i = 0; i != 5; ++i) {
		close.advance(step);
	}
	const auto near = close.value + 1.;
	close.retarget(near);
	Check(close.velocity > 0.
		&& close.velocity <= Ui::kSpringResponse * 1. + 1e-9,
		"a close target limits the speed toward it");
	auto high = close.value;
	for (auto i = 0; i != 125; ++i) {
		close.advance(step);
		high = std::max(high, close.value);
	}
	Check(high <= near, "a close target is not passed");

	auto still = Ui::SpringValue{ .value = 40., .target = 40. };
	still.retarget(40.);
	Check(still.settled(0.5), "the same target is settled at once");

	for (const auto speed : { -500., 500. }) {
		auto stopped = Ui::SpringValue{
			.value = 40.,
			.velocity = speed,
			.target = 0.,
		};
		stopped.retarget(40.);
		Check(stopped.velocity == 0. && stopped.settled(0.5),
			"a target at the place stops the spring");
	}

	Check(Ui::SpringStep(500) == Ui::SpringStep(20)
		&& std::abs(Ui::SpringStep(20) - 0.02) < 1e-12
		&& Ui::SpringStep(-5) == 0.
		&& std::abs(Ui::SpringStep(8) - 0.008) < 1e-12,
		"a late frame counts for 20 ms");
}

void TestAdvancedAllowed() {
	using Window::Motion::AdvancedAllowed;
	for (auto i = 0; i != 16; ++i) {
		const auto environment = Window::Motion::Environment{
			.setting = (i & 1) != 0,
			.softPanels = (i & 2) != 0,
			.animationsDisabled = (i & 4) != 0,
			.systemAnimations = (i & 8) != 0,
		};
		Check(AdvancedAllowed(environment) == (i == 11),
			"advanced needs the setting, the layout, animations and Windows");
	}
	Check(!AdvancedAllowed({}), "advanced is off without the layout");
}

int main(int argc, char *argv[]) {
	const auto application = QApplication(argc, argv);
	TestDecide();
	TestSoftPanelsLayout();
	TestPanelShape();
	TestLiveAllows();
	TestMaterialMirror();
	TestNames();
	TestMaterialFills();
	TestMixFill();
	TestChatColors();
	TestSoftChatColors();
	TestReadableOver();
	TestMaterialFillMirror();
	TestPaintFillReplaces();
	TestShapeAndSurfaceFill();
	TestWidgetMaterialBindings();
	TestReplaceFill();
	TestWindowGlowDrift();
	TestGrabScopeNests();
	TestScopedSurfacePainting();
	TestContentGrabs();
	TestAnimationBackgroundDensity();
	TestControlFill();
	TestButtonRadius();
	TestBoxButtonHeight();
	TestButtonTint();
	TestBrandButtonReads();
	TestIconHoverStronger();
	TestRowHoverTextReads();
	TestSelectedTintTextReads();
	TestSelectionGlideRect();
	TestSelectionSpring();
	TestAdvancedMotion();
	TestSpringValue();
	TestAdvancedAllowed();
	TestAmbientFill();
	std::cout << "Checks: " << TotalChecks
		<< ", failures: " << FailedChecks << std::endl;
	return FailedChecks ? 1 : 0;
}
