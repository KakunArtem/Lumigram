/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "window/window_ambient_glow.h"

#include "styles/palette.h"
#include "ui/chat/chat_style_radius.h"
#include "ui/chat/chat_theme_readability.h"
#include "ui/effects/animation_value.h"
#include "ui/rect.h"
#include "ui/rp_widget.h"
#include "ui/ui_brand.h"
#include "window/window_material.h"

namespace Window {
namespace {

constexpr auto kPassDuration = crl::time(30'000);
constexpr auto kFrameDelay = crl::time(100);

} // namespace

QRegion AreaAroundCard(QRect outer, QRect card) {
	const auto radius = Ui::PopupPanelRadius();
	return QRegion(outer) - card.marginsRemoved(Margins(radius));
}

AmbientGlow::AmbientGlow(
	not_null<Ui::RpWidget*> widget,
	Fn<QRegion()> area)
: _widget(widget)
, _area(std::move(area))
, _timer([=] { tick(); }) {
	widget->windowActiveValue() | rpl::on_next([=](bool active) {
		_active = active;
		if (!active) {
			_finished = false;
		}
		refresh();
	}, _lifetime);
	widget->events() | rpl::on_next([=](not_null<QEvent*> e) {
		const auto type = e->type();
		if (type == QEvent::Hide) {
			_finished = false;
		} else if (type != QEvent::Show) {
			return;
		}
		refresh();
	}, _lifetime);
	anim::Disables() | rpl::on_next([=] {
		refresh();
	}, _lifetime);
}

bool AmbientGlow::allowed() const {
	return _active
		&& !_finished
		&& !anim::Disabled()
		&& Material::AmbientColorEnabled()
		&& _widget->isVisible()
		&& !_area().isEmpty();
}

void AmbientGlow::refresh() {
	if (!allowed()) {
		pause();
	} else if (!_timer.isActive()) {
		_started = crl::now() - _elapsed;
		_timer.callEach(kFrameDelay);
	}
}

void AmbientGlow::pause() {
	_timer.cancel();
	const auto still = anim::Disabled() || !Material::AmbientColorEnabled();
	if (still && _elapsed) {
		_elapsed = 0;
		_widget->update();
	}
}

void AmbientGlow::tick() {
	if (!allowed()) {
		pause();
		return;
	}
	_elapsed = crl::now() - _started;
	if (_elapsed >= kPassDuration) {
		_elapsed = 0;
		_finished = true;
		_timer.cancel();
	}
	_widget->update(_area());
}

void AmbientGlow::paint(QPainter &p, float64 opacity) const {
	Ui::Brand::PaintWindowGlow(
		p,
		_widget->rect(),
		Ui::IsDarkPalette(*style::main_palette::get()),
		opacity,
		_elapsed / float64(kPassDuration));
}

} // namespace Window
