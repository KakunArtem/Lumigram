/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "ui/controls/jump_down_button.h"

#include "ui/effects/ripple_animation.h"
#include "ui/effects/soft_motion.h"
#include "ui/painter.h"
#include "ui/unread_badge_paint.h"

#include "styles/style_chat_helpers.h"

namespace Ui {
namespace {

constexpr auto kBadgeDuration = crl::time(150);
constexpr auto kBadgeScale = 0.8;

} // namespace

JumpDownButton::JumpDownButton(
	QWidget *parent,
	const style::TwoIconButton &st)
: RippleButton(parent, st.ripple)
, _st(st) {
	resize(_st.width, _st.height);
	setCursor(style::cur_pointer);

	hide();
}

QImage JumpDownButton::prepareRippleMask() const {
	return Ui::RippleAnimation::EllipseMask(
		QSize(_st.rippleAreaSize, _st.rippleAreaSize));
}

QPoint JumpDownButton::prepareRippleStartPosition() const {
	return mapFromGlobal(QCursor::pos()) - _st.rippleAreaPosition;
}

void JumpDownButton::paintEvent(QPaintEvent *e) {
	auto p = QPainter(this);

	const auto over = isOver();
	const auto down = isDown();
	((over || down)
		? _st.iconBelowOver
		: _st.iconBelow).paint(p, _st.iconPosition, width());
	paintRipple(p, _st.rippleAreaPosition.x(), _st.rippleAreaPosition.y());
	((over || down)
		? _st.iconAboveOver
		: _st.iconAbove).paint(p, _st.iconPosition, width());
	if (_unreadCount > 0) {
		auto unreadString = QString::number(_unreadCount);

		Ui::UnreadBadgeStyle st;
		st.align = style::al_center;
		st.font = st::historyToDownBadgeFont;
		st.size = st::historyToDownBadgeSize;
		st.sizeId = Ui::UnreadBadgeSize::HistoryToDown;
		const auto shown = _badgeShown.value(1.);
		auto hq = std::optional<PainterHighQualityEnabler>();
		if (shown < 1.) {
			const auto scale = kBadgeScale + (1. - kBadgeScale) * shown;
			const auto center = QPointF(width() / 2., st.size / 2.);
			hq.emplace(p);
			p.setOpacity(shown);
			p.translate(center);
			p.scale(scale, scale);
			p.translate(-center);
		}
		Ui::PaintUnreadBadge(p, unreadString, width(), 0, st, 4);
	}
}

void JumpDownButton::setUnreadCount(int unreadCount) {
	if (_unreadCount != unreadCount) {
		const auto appears = (unreadCount > 0) && (_unreadCount <= 0);
		_unreadCount = unreadCount;
		if (appears && AdvancedMotion() && !isHidden()) {
			_badgeShown.stop();
			_badgeShown.start(
				[=] { update(); },
				0.,
				1.,
				kBadgeDuration,
				anim::easeOutCubic);
		}
		update();
	}
}

} // namespace Ui
