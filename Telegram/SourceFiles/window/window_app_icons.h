/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "lang/lang_keys.h"

namespace Window {

struct AppIcon {
	QString id;
	tr::phrase<> name;
	const tr::phrase<> *colour = nullptr;
	QString logo;
	QString logoNoMargin;
	QString tray;
	QPointF trayDot;
	int resource = 0;
};

[[nodiscard]] const std::vector<AppIcon> &AppIcons();
[[nodiscard]] const AppIcon &CurrentAppIcon();
void SetAppIcon(const QString &id);
void UpdateAppIconShortcuts();

} // namespace Window
