/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

namespace Window::Motion {

[[nodiscard]] bool AdvancedSettingAvailable();
[[nodiscard]] bool AdvancedSettingEnabled();
void SetAdvancedSettingEnabled(bool enabled);
void Initialize();
void Refresh();

} // namespace Window::Motion
