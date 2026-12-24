/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "window/window_material_fills.h"

#include "ui/color_contrast.h"
#include "ui/chat/chat_theme_readability.h"
#include "base/assertion.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace Window::Material {
namespace {

constexpr auto kButtonTintLight = 0.14;
constexpr auto kButtonTintDark = 0.20;
constexpr auto kButtonTintOverLight = 0.22;
constexpr auto kButtonTintOverDark = 0.28;
constexpr auto kButtonLabelContrast = 4.5;
constexpr auto kAmbientStrength = 0.34;
constexpr auto kAmbientBrightness = 1.12;
constexpr auto kAmbientSteps = 100;
constexpr auto kSoftServiceOpacity = 0.55;
constexpr auto kSoftServiceSelected = 0.35;
constexpr auto kSoftServiceTextMix = 0.12;
constexpr auto kServiceGroundOpacity = 0.92;
constexpr auto kUnreadLineOpacity = 0.9;
constexpr auto kUnreadAccent = 0.45;
constexpr auto kUnreadOpacity = 0.75;

auto TransparencyValue = kDefaultTransparency;

[[nodiscard]] float64 ContrastOver(
		const QColor &text,
		const QColor &background) {
	return Ui::CountContrast(Composite(text, background), background);
}

[[nodiscard]] QColor Mix(
		const QColor &from,
		const QColor &to,
		float64 progress) {
	const auto mix = [&](int a, int b) {
		return std::clamp(int(std::lround(a + (b - a) * progress)), 0, 255);
	};
	return QColor(
		mix(from.red(), to.red()),
		mix(from.green(), to.green()),
		mix(from.blue(), to.blue()),
		from.alpha());
}

[[nodiscard]] ChatColors ComputeSoftChatColors(
		const ChatColorInputs &inputs) {
	auto ground = inputs.ground;
	ground.setAlpha(255);
	auto service = Mix(
		ground,
		inputs.softTint,
		inputs.softTint.alphaF() / kSoftServiceOpacity);
	service.setAlphaF(kSoftServiceOpacity);
	const auto selected = Mix(service, inputs.accent, kSoftServiceSelected);
	const auto text = inputs.dark
		? inputs.text
		: Mix(inputs.text, ground, kSoftServiceTextMix);
	auto unread = Mix(ground, inputs.accent, kUnreadAccent);
	unread.setAlphaF(kUnreadOpacity);
	ground.setAlphaF(kServiceGroundOpacity);
	auto line = inputs.accent;
	line.setAlphaF(kUnreadLineOpacity);

	const auto range = AcrylicRange(inputs.dark);
	auto backgrounds = std::vector<QColor>();
	auto unreadBackgrounds = std::vector<QColor>();
	for (const auto &under : {
		Composite(inputs.ground, range.darkest),
		Composite(inputs.ground, range.brightest),
		Composite(ground, QColor(0, 0, 0)),
		Composite(ground, QColor(255, 255, 255)),
	}) {
		backgrounds.push_back(Composite(service, under));
		backgrounds.push_back(Composite(selected, under));
		unreadBackgrounds.push_back(Composite(unread, under));
	}
	return {
		.serviceBg = service,
		.serviceBgSelected = selected,
		.serviceFg = Ui::EnsureTextContrast(text, backgrounds, 4.5),
		.unreadBg = unread,
		.unreadBorder = line,
		.unreadFg = Ui::EnsureTextContrast(
			inputs.unreadText,
			unreadBackgrounds,
			4.5),
		.serviceGround = ground,
	};
}

} // namespace

float64 Floor(Surface surface, bool dark) {
	switch (surface) {
	case Surface::Window: return dark ? 0.50 : 0.45;
	case Surface::Navigation: return dark ? 0.60 : 0.52;
	case Surface::Conversation: return dark ? 0.60 : 0.52;
	case Surface::Bar: return 0.90;
	case Surface::Composer: return 0.96;
	case Surface::Popup: return 0.97;
	}
	Unexpected("Invalid material surface.");
}

void SetTransparency(float64 value) {
	TransparencyValue = std::clamp(value, 0., 1.);
}

float64 Transparency() {
	return TransparencyValue;
}

float64 EffectiveFloor(Surface surface, bool dark) {
	const auto floor = Floor(surface, dark);
	if (surface == Surface::Popup) {
		return floor;
	}
	const auto value = TransparencyValue;
	if (value >= kDefaultTransparency) {
		const auto progress = (value - kDefaultTransparency)
			/ (1. - kDefaultTransparency);
		return floor * (1. - 0.5 * progress);
	}
	const auto progress = (kDefaultTransparency - value)
		/ kDefaultTransparency;
	return floor + (1. - floor) * progress;
}

BackdropRange AcrylicRange(bool dark) {
	return dark
		? BackdropRange{ QColor(54, 54, 54), QColor(169, 169, 169) }
		: BackdropRange{ QColor(132, 132, 132), QColor(255, 255, 255) };
}

QColor Composite(const QColor &over, const QColor &under) {
	const auto alpha = over.alphaF();
	const auto channel = [&](int above, int below) {
		return int(std::lround(above * alpha + below * (1. - alpha)));
	};
	return QColor(
		channel(over.red(), under.red()),
		channel(over.green(), under.green()),
		channel(over.blue(), under.blue()));
}

QColor ComputeFill(Surface surface, const FillInputs &inputs) {
	auto fill = inputs.surface;
	fill.setAlpha(255);
	const auto primary = ContrastOver(inputs.text, fill);
	const auto secondary = ContrastOver(inputs.secondaryText, fill);
	if (primary <= 1. || secondary <= 1.) {
		return fill;
	}
	const auto acceptable = [&](const QColor &background) {
		return ContrastOver(inputs.text, background) >= std::min(4.5, primary)
			&& ContrastOver(inputs.secondaryText, background)
				>= std::min(4.5, secondary);
	};
	const auto range = AcrylicRange(inputs.dark);
	const auto first = int(std::lround(
		EffectiveFloor(surface, inputs.dark) * 100));
	for (auto step = first; step <= 100; ++step) {
		fill.setAlphaF(step / 100.);
		if (acceptable(Composite(fill, range.darkest))
			&& acceptable(Composite(fill, range.brightest))) {
			return fill;
		}
	}
	fill.setAlpha(255);
	return fill;
}

QColor AmbientFill(const QColor &fill, const QColor &color, bool dark) {
	auto base = fill;
	base.setAlpha(255);
	const auto edge = dark ? QColor(0, 0, 0) : QColor(255, 255, 255);
	for (auto step = 0; step != kAmbientSteps; ++step) {
		auto toward = edge;
		toward.setAlphaF(step / float64(kAmbientSteps));
		auto tint = Composite(toward, color);
		tint.setAlphaF(kAmbientStrength);
		auto result = Composite(tint, base);
		if (Ui::CountContrast(result, base) <= kAmbientBrightness) {
			result.setAlpha(fill.alpha());
			return result;
		}
	}
	return fill;
}

QColor BorderColor(const QColor &text) {
	auto result = text;
	result.setAlphaF(0.10);
	return result;
}

ChatColors ComputeChatColors(const ChatColorInputs &inputs) {
	if (inputs.softTint.isValid()) {
		return ComputeSoftChatColors(inputs);
	}
	const auto blend = [](int from, int to) {
		return int(std::lround(from + (to - from) * 0.15));
	};
	const auto &bar = inputs.barFill;
	const auto selected = QColor(
		blend(bar.red(), inputs.accent.red()),
		blend(bar.green(), inputs.accent.green()),
		blend(bar.blue(), inputs.accent.blue()),
		bar.alpha());
	const auto range = AcrylicRange(inputs.dark);
	const auto backgrounds = std::vector<QColor>{
		Composite(bar, range.darkest),
		Composite(bar, range.brightest),
		Composite(selected, range.darkest),
		Composite(selected, range.brightest),
	};
	return {
		.serviceBg = bar,
		.serviceBgSelected = selected,
		.serviceFg = Ui::EnsureTextContrast(inputs.text, backgrounds, 4.5),
		.unreadBg = bar,
		.unreadBorder = inputs.barBorder,
		.unreadFg = Ui::EnsureTextContrast(
			inputs.unreadText,
			backgrounds,
			4.5),
	};
}

QColor ReadableOver(
		const QColor &text,
		const QColor &surface,
		Surface role,
		bool dark,
		float64 target) {
	auto fill = surface;
	fill.setAlphaF(EffectiveFloor(role, dark));
	const auto range = AcrylicRange(dark);
	return Ui::EnsureTextContrast(text, {
		Composite(fill, range.darkest),
		Composite(fill, range.brightest),
	}, target);
}

std::optional<ButtonTint> ComputeButtonTint(
		const QColor &label,
		const std::vector<QColor> &grounds,
		bool dark) {
	auto rest = label;
	rest.setAlphaF(dark ? kButtonTintDark : kButtonTintLight);
	auto over = label;
	over.setAlphaF(dark ? kButtonTintOverDark : kButtonTintOverLight);
	auto backgrounds = std::vector<QColor>();
	backgrounds.reserve(grounds.size());
	for (const auto &ground : grounds) {
		backgrounds.push_back(Composite(over, ground));
	}
	const auto readable = Ui::EnsureTextContrast(
		label,
		backgrounds,
		kButtonLabelContrast);
	for (const auto &background : backgrounds) {
		if (Ui::CountContrast(readable, background) < kButtonLabelContrast) {
			return std::nullopt;
		}
	}
	return ButtonTint{ .rest = rest, .over = over, .label = readable };
}

} // namespace Window::Material
