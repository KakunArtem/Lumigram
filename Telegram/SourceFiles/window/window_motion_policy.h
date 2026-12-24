/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

namespace Window::Motion {

struct Environment {
	bool setting = true;
	bool softPanels = false;
	bool animationsDisabled = false;
	bool systemAnimations = true;
};

[[nodiscard]] constexpr bool AdvancedAllowed(const Environment &environment) {
	return environment.setting
		&& environment.softPanels
		&& !environment.animationsDisabled
		&& environment.systemAnimations;
}

} // namespace Window::Motion
