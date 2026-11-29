/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "window/window_app_icons.h"

#include "base/platform/base_platform_info.h"
#include "core/application.h"
#include "core/core_settings.h"
#include "platform/platform_specific.h"
#include "tray.h"

namespace Window {
namespace {

constexpr auto kAppIconPref = std::string_view("app_icon");
constexpr auto kFirstResource = 201;

struct Colour {
	QString id;
	const tr::phrase<> *name = nullptr;
};

struct Family {
	QString id;
	tr::phrase<> name;
	QString tray;
	QPointF trayDot;
	std::vector<Colour> colours;
};

[[nodiscard]] std::vector<AppIcon> PrepareAppIcons() {
	const auto white = Colour{ u"white"_q, &tr::lng_settings_app_icon_white };
	const auto black = Colour{ u"black"_q, &tr::lng_settings_app_icon_black };
	const auto ember = Colour{ u"ember"_q, &tr::lng_settings_app_icon_ember };
	const auto violet = Colour{
		u"violet"_q,
		&tr::lng_settings_app_icon_violet,
	};
	const auto coral = Colour{ u"coral"_q, &tr::lng_settings_app_icon_coral };
	const auto lime = Colour{ u"lime"_q, &tr::lng_settings_app_icon_lime };
	const auto graphite = Colour{
		u"graphite"_q,
		&tr::lng_settings_app_icon_graphite,
	};
	const auto tile = u"monochrome"_q;
	const auto tileDot = QPointF(12.1, 3.9);
	const auto families = std::vector<Family>{
		{
			u"paper"_q,
			tr::lng_settings_app_icon_paper,
			tile,
			tileDot,
			{ white, black },
		},
		{
			u"script"_q,
			tr::lng_settings_app_icon_script,
			u"script"_q,
			{ 12.5, 3.5 },
			{ black, white, ember },
		},
		{
			u"flat"_q,
			tr::lng_settings_app_icon_flat,
			tile,
			tileDot,
			{ ember, violet, coral, lime },
		},
		{
			u"spark"_q,
			tr::lng_settings_app_icon_spark,
			u"spark"_q,
			{ 11., 4.25 },
			{ ember, lime, coral, violet },
		},
		{
			u"bloom"_q,
			tr::lng_settings_app_icon_bloom,
			tile,
			tileDot,
			{ violet, ember, lime },
		},
		{
			u"glass"_q,
			tr::lng_settings_app_icon_glass,
			tile,
			tileDot,
			{ violet, ember, graphite },
		},
	};
	auto result = std::vector<AppIcon>{ {
		.id = u"default"_q,
		.name = tr::lng_settings_app_icon_default,
		.logo = u":/gui/art/logo_256.png"_q,
		.logoNoMargin = u":/gui/art/logo_256_no_margin.png"_q,
		.tray = u":/gui/icons/tray/monochrome.svg"_q,
		.trayDot = tileDot,
	} };
	auto resource = kFirstResource; // Telegram.rc lists the icons in this order.
	for (const auto &family : families) {
		for (const auto &colour : family.colours) {
			const auto id = family.id + '_' + colour.id;
			const auto art = u":/gui/art/app_icons/"_q + id;
			result.push_back({
				.id = id,
				.name = family.name,
				.colour = colour.name,
				.logo = art + u"_256.png"_q,
				.logoNoMargin = art + u"_256_no_margin.png"_q,
				.tray = u":/gui/icons/tray/"_q + family.tray + u".svg"_q,
				.trayDot = family.trayDot,
				.resource = resource++,
			});
		}
	}
	return result;
}

} // namespace

const std::vector<AppIcon> &AppIcons() {
	static const auto result = PrepareAppIcons();
	return result;
}

const AppIcon &CurrentAppIcon() {
	const auto &list = AppIcons();
	if (!Platform::IsWindows() || !Core::IsAppLaunched()) {
		return list.front();
	}
	const auto id = QString::fromLatin1(
		Core::App().settings().readPref<QByteArray>(kAppIconPref));
	const auto i = ranges::find(list, id, &AppIcon::id);
	return (i != end(list)) ? *i : list.front();
}

void SetAppIcon(const QString &id) {
	if (CurrentAppIcon().id == id) {
		return;
	}
	auto &settings = Core::App().settings();
	if (id == AppIcons().front().id) {
		settings.clearPref(kAppIconPref);
	} else {
		settings.writePref<QByteArray>(kAppIconPref, id.toLatin1());
	}
	Core::App().saveSettingsDelayed();
	Core::App().refreshApplicationIcon();
	Core::App().tray().updateIconCounters();
	UpdateAppIconShortcuts();
}

void UpdateAppIconShortcuts() {
	crl::async([resource = CurrentAppIcon().resource] {
		Platform::SetShortcutsIcon(resource);
	});
}

} // namespace Window
