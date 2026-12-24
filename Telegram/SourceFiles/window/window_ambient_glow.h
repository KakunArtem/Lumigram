/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "base/timer.h"

class QPainter;

namespace Ui {
class RpWidget;
} // namespace Ui

namespace Window {

[[nodiscard]] QRegion AreaAroundCard(QRect outer, QRect card);

class AmbientGlow final {
public:
	AmbientGlow(not_null<Ui::RpWidget*> widget, Fn<QRegion()> area);

	void refresh();
	void paint(QPainter &p, float64 opacity = 1.) const;

private:
	[[nodiscard]] bool allowed() const;
	void tick();
	void pause();

	const not_null<Ui::RpWidget*> _widget;
	const Fn<QRegion()> _area;
	base::Timer _timer;
	crl::time _started = 0;
	crl::time _elapsed = 0;
	bool _active = false;
	bool _finished = false;
	rpl::lifetime _lifetime;

};

} // namespace Window
