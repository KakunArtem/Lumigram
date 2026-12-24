/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "window/window_motion.h"

#include "core/application.h"
#include "core/core_settings.h"
#include "ui/effects/animation_value.h"
#include "ui/effects/soft_motion.h"
#include "ui/ui_material.h"
#include "window/window_motion_policy.h"

#ifdef Q_OS_WIN
#include "platform/win/window_material_win.h"
#endif // Q_OS_WIN

namespace Window::Motion {
namespace {

constexpr auto kAdvancedPref = std::string_view("advanced_animations");

auto Initialized = false;
auto SystemAnimations = true;
auto Lifetime = rpl::lifetime();

[[nodiscard]] bool ReadSystemAnimations() {
#ifdef Q_OS_WIN
	return Platform::Material::SystemAnimationsEnabled();
#else // Q_OS_WIN
	return true;
#endif // Q_OS_WIN
}

void Push() {
	Ui::SetAdvancedMotion(AdvancedAllowed({
		.setting = AdvancedSettingEnabled(),
		.softPanels = Ui::Material::SoftPanels(),
		.animationsDisabled = anim::Disabled(),
		.systemAnimations = SystemAnimations,
	}));
}

} // namespace

bool AdvancedSettingAvailable() {
	return Ui::Material::SoftPanels();
}

bool AdvancedSettingEnabled() {
	return Core::App().settings().readPref<bool>(kAdvancedPref, true);
}

void SetAdvancedSettingEnabled(bool enabled) {
	Core::App().settings().writePref<bool>(kAdvancedPref, enabled);
	Core::App().saveSettingsDelayed();
	if (Initialized) {
		Push();
	}
}

void Initialize() {
	if (Initialized) {
		return;
	}
	Initialized = true;
	SystemAnimations = ReadSystemAnimations();
	anim::Disables() | rpl::on_next([] {
		Push();
	}, Lifetime);
}

void Refresh() {
	if (!Initialized) {
		return;
	}
	SystemAnimations = ReadSystemAnimations();
	Push();
}

} // namespace Window::Motion
