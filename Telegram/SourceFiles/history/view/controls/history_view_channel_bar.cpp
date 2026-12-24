/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "history/view/controls/history_view_channel_bar.h"

#include "api/api_chat_participants.h"
#include "api/api_news_feed.h"
#include "apiwrap.h"
#include "chat_helpers/compose/compose_show.h"
#include "core/application.h"
#include "data/data_changes.h"
#include "data/data_channel.h"
#include "history/history.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "menu/menu_mute.h"
#include "ui/boxes/confirm_box.h"
#include "ui/toast/toast.h"
#include "ui/widgets/menu/menu_add_action_callback.h"
#include "ui/widgets/menu/menu_add_action_callback_factory.h"
#include "ui/widgets/popup_menu.h"
#include "window/window_controller.h"
#include "window/window_peer_menu.h"

#include <QtGui/QScreen>

#include "styles/style_chat_helpers.h"
#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"
#include "styles/style_widgets.h"

namespace HistoryView {
namespace {

constexpr auto kOfferChatsDuration = crl::time(3000);

struct Feedback {
	QPointer<ChannelBarButton> owner;
	QPointer<QWidget> visit;
};

[[nodiscard]] rpl::producer<QString> StateLabel(ChannelBarState state) {
	switch (state) {
	case ChannelBarState::AddToNews:
		return tr::lng_channel_add_to_news(tr::upper);
	case ChannelBarState::AddToChats:
		return tr::lng_channel_add_to_chats(tr::upper);
	case ChannelBarState::AddedToNews:
		return tr::lng_channel_added_to_news(tr::upper);
	case ChannelBarState::AddedToChats:
		return tr::lng_channel_added_to_chats(tr::upper);
	case ChannelBarState::None:
		break;
	}
	Unexpected("State in StateLabel.");
}

[[nodiscard]] ChannelBarState CurrentState(not_null<ChannelData*> channel) {
	if (!Api::UsesNewsSubscription(channel)) {
		return ChannelBarState::None;
	} else if (channel->inNews()) {
		return ChannelBarState::AddedToNews;
	} else if (!channel->amIn()) {
		return ChannelBarState::AddToNews;
	} else if (!channel->canPostMessages()) {
		return ChannelBarState::AddedToChats;
	}
	return ChannelBarState::None;
}

[[nodiscard]] QRect MenuBounds(not_null<QWidget*> widget) {
	const auto window = widget->window();
	const auto result = QRect(window->mapToGlobal(QPoint()), window->size());
	const auto screen = window->screen();
	const auto bounded = screen
		? result.intersected(screen->availableGeometry())
		: result;
	return bounded.isEmpty() ? result : bounded;
}

void DismissOnChanges(
		not_null<Ui::PopupMenu*> menu,
		not_null<History*> history) {
	using PeerFlag = Data::PeerUpdate::Flag;
	const auto changes = &history->session().changes();
	rpl::merge(
		changes->peerUpdates(
			history->peer,
			PeerFlag::ChannelAmIn | PeerFlag::Rights | PeerFlag::Notifications
		) | rpl::to_empty,
		changes->historyUpdates(
			history,
			Data::HistoryUpdate::Flag::Folder
		) | rpl::to_empty
	) | rpl::on_next([=] {
		menu->hideMenu();
	}, menu->lifetime());
}

[[nodiscard]] ChannelBarButton *FeedbackOwner(
		const Feedback &feedback,
		not_null<ChannelData*> channel) {
	const auto owner = feedback.owner.data();
	return (owner
		&& feedback.visit
		&& owner->visit() == feedback.visit
		&& Api::UsesNewsSubscription(channel))
		? owner
		: nullptr;
}

[[nodiscard]] Ui::Toast::Config MoveToast(
		tr::phrase<> text,
		not_null<const style::icon*> icon) {
	return {
		.text = text(tr::now, tr::rich),
		.icon = icon,
		.attach = RectPart::Bottom,
	};
}

[[nodiscard]] Fn<void()> MoveDone(
		const Feedback &feedback,
		not_null<ChannelData*> channel,
		tr::phrase<> text,
		not_null<const style::icon*> icon) {
	return [=] {
		if (const auto owner = FeedbackOwner(feedback, channel)) {
			owner->showMoveToast(MoveToast(text, icon));
		}
	};
}

void AddToNews(
		not_null<ChannelData*> channel,
		const Feedback &feedback) {
	channel->session().api().joinChannel(
		channel,
		ApiWrap::JoinChannelMode::News,
		[=] {
			const auto owner = FeedbackOwner(feedback, channel);
			if (!owner) {
				return;
			}
			owner->showMoveToast(MoveToast(
				tr::lng_channel_added_to_news_toast,
				&st::historyChannelBarNewsToastIcon));
			channel->session().api().chatParticipants().applyInNews(
				channel,
				true);
			if (channel->inNews()) {
				owner->offerChats(channel);
			}
		});
}

void AddToChats(
		not_null<ChannelData*> channel,
		const Feedback &feedback) {
	channel->session().api().joinChannel(
		channel,
		ApiWrap::JoinChannelMode::Chats,
		MoveDone(
			feedback,
			channel,
			tr::lng_channel_added_to_chats_toast,
			&st::historyChannelBarChatsToastIcon));
}

void RemoveFromNews(
		not_null<ChannelData*> channel,
		const Feedback &feedback,
		std::shared_ptr<ChatHelpers::Show> show) {
	if (CurrentState(channel) != ChannelBarState::AddedToNews) {
		return;
	}
	const auto leave = [=] {
		channel->session().api().leaveChannel(channel, [=] {
			const auto owner = FeedbackOwner(feedback, channel);
			if (!owner) {
				return;
			}
			channel->session().api().chatParticipants().applyInNews(
				channel,
				false);
			auto toast = MoveToast(
				tr::lng_channel_removed_from_news_toast,
				&st::historyChannelBarNewsRemoveToastIcon);
			// Losing access to a private channel closes its chat.
			if (!channel->amParticipant() && !channel->isPublic()) {
				const auto window = Core::App().findWindow(owner);
				const auto thread = window ? window->id().thread : nullptr;
				if (window && (!thread || thread->peer() != channel)) {
					window->showToast(std::move(toast));
					return;
				}
				toast.title = channel->name();
				const auto account = not_null(&channel->account());
				const auto primary = Core::App().windowFor(account);
				if (primary
					&& primary->maybeSession() == &channel->session()
					&& !primary->locked()) {
					primary->showToast(std::move(toast));
				}
			} else {
				UpdateJoinBarButton(owner, channel);
				owner->showMoveToast(std::move(toast));
			}
		});
	};
	if (channel->hasUsername()) {
		leave();
		return;
	}
	show->showBox(Ui::MakeConfirmBox({
		.text = tr::lng_channel_remove_from_news_sure(),
		.confirmed = [=](Fn<void()> close) {
			if (CurrentState(channel) == ChannelBarState::AddedToNews) {
				leave();
			}
			close();
		},
		.confirmText = tr::lng_box_remove(),
		.confirmStyle = &st::attentionBoxButton,
		.title = tr::lng_channel_remove_from_news(),
	}));
}

void FillNewsMenu(
		not_null<Ui::PopupMenu*> menu,
		not_null<ChannelData*> channel,
		const Feedback &feedback,
		std::shared_ptr<ChatHelpers::Show> show) {
	const auto addAction = Ui::Menu::CreateAddActionCallback(menu);
	addAction(tr::lng_channel_add_to_chats(tr::now), [=] {
		if (CurrentState(channel) == ChannelBarState::AddedToNews) {
			AddToChats(channel, feedback);
		}
	}, &st::menuIconChatsAdd);
	addAction({
		.text = tr::lng_channel_remove_from_news(tr::now),
		.handler = [=] { RemoveFromNews(channel, feedback, show); },
		.icon = &st::menuIconNewsRemoveAttention,
		.isAttention = true,
	});
}

void FillChatsMenu(
		not_null<Ui::PopupMenu*> menu,
		not_null<History*> history,
		not_null<ChannelData*> channel,
		const Feedback &feedback,
		std::shared_ptr<ChatHelpers::Show> show) {
	const auto allowed = [=] {
		return (CurrentState(channel) == ChannelBarState::AddedToChats);
	};
	const auto canArchive = [=] {
		return Window::CanArchive(history, channel);
	};
	const auto addAction = Ui::Menu::CreateAddActionCallback(menu);
	const auto muted = history->muted();
	addAction((muted
		? tr::lng_channel_notify(tr::now)
		: tr::lng_channel_do_not_notify(tr::now)), [=] {
		if (allowed() && history->muted() == muted) {
			MuteMenu::ToggleMuteForever(history);
		}
	}, muted ? &st::menuIconUnmute : &st::menuIconMute);
	const auto archived = Window::IsArchived(history);
	const auto archive = addAction((archived
		? tr::lng_archived_remove(tr::now)
		: tr::lng_archived_add(tr::now)), [=] {
		if (allowed()
			&& canArchive()
			&& Window::IsArchived(history) == archived) {
			Window::ToggleHistoryArchived(show, history, !archived);
		}
	}, archived ? &st::menuIconUnarchive : &st::menuIconArchive);
	archive->setEnabled(canArchive());
	addAction({
		.text = tr::lng_channel_remove_from_chats(tr::now),
		.handler = [=] {
			if (allowed()) {
				channel->session().api().moveChannelToNews(
					channel,
					MoveDone(
						feedback,
						channel,
						tr::lng_channel_removed_from_chats_toast,
						&st::historyChannelBarChatsToastIcon));
			}
		},
		.icon = &st::menuIconChatsRemoveAttention,
		.isAttention = true,
	});
}

} // namespace

ChannelBarButton::ChannelBarButton(
	QWidget *parent,
	const QString &text,
	const style::FlatButton &st)
: FlatButton(parent, text, st)
, _st(st)
, _contentWidth(textWidth()) {
}

ChannelBarButton::~ChannelBarButton() = default;

ChannelBarState ChannelBarButton::channelState() const {
	return _channelState;
}

void ChannelBarButton::setChannelState(ChannelBarState state, bool muted) {
	hideMenu();
	if (state != ChannelBarState::AddToChats) {
		_offerTimer.cancel();
	}
	if (state == ChannelBarState::None) {
		hideMoveToast();
	}
	_muted = muted;
	if (_channelState != state) {
		_channelState = state;
		if (state == ChannelBarState::None) {
			_labelLifetime.destroy();
		} else {
			_labelLifetime = StateLabel(
				state
			) | rpl::on_next([=](const QString &label) {
				setText(label);
			});
		}
	}
	refreshContentWidth();
	update();
}

void ChannelBarButton::setText(const QString &text) {
	_label = text;
	FlatButton::setText(text);
	refreshContentWidth();
}

void ChannelBarButton::setMutedBell(bool muted) {
	_mutedBell = muted;
	refreshContentWidth();
	update();
}

bool ChannelBarButton::pill() const {
	return (&_st == &st::softPanelsPillButton);
}

int ChannelBarButton::contentWidth() const {
	return _contentWidth.current();
}

rpl::producer<int> ChannelBarButton::contentWidthValue() const {
	return _contentWidth.value();
}

void ChannelBarButton::refreshContentWidth() {
	_contentWidth = textWidth() + icons().width();
}

int ChannelBarButton::Icons::width() const {
	return (leading ? leading->width() : 0)
		+ leadingSkip
		+ trailingSkip
		+ (trailing ? trailing->width() : 0);
}

ChannelBarButton::Icons ChannelBarButton::icons() const {
	const auto bell = [](bool muted) {
		return muted
			? &st::historyChannelBarMutedIcon
			: &st::historyChannelBarUnmutedIcon;
	};
	switch (_channelState) {
	case ChannelBarState::None: return (_mutedBell && pill())
		? Icons{
			.leading = bell(*_mutedBell),
			.leadingSkip = st::historyChannelBarBellSkip,
		}
		: Icons();
	case ChannelBarState::AddToNews: return {
		.leading = &st::historyChannelBarAddIcon,
		.leadingSkip = st::historyChannelBarAddSkip,
	};
	case ChannelBarState::AddToChats: return {
		.leading = &st::historyChannelBarChatsAddIcon,
		.leadingSkip = st::historyChannelBarBellSkip,
	};
	case ChannelBarState::AddedToNews: return {
		.trailing = &st::historyChannelBarArrowIcon,
		.trailingSkip = st::historyChannelBarArrowSkip,
	};
	case ChannelBarState::AddedToChats: return {
		.leading = bell(_muted),
		.trailing = &st::historyChannelBarArrowIcon,
		.leadingSkip = st::historyChannelBarBellSkip,
		.trailingSkip = st::historyChannelBarArrowSkip,
	};
	}
	Unexpected("State in ChannelBarButton::icons.");
}

void ChannelBarButton::showMenu(Fn<void(not_null<Ui::PopupMenu*>)> fill) {
	if (_menu) {
		return;
	}
	_menu = base::make_unique_q<Ui::PopupMenu>(
		this,
		st::popupMenuWithIcons);
	fill(_menu.get());
	_menu->setForcedVerticalOrigin(Ui::PopupMenu::VerticalOrigin::Bottom);

	const auto bar = QRect(mapToGlobal(QPoint()), size());
	const auto bounds = MenuBounds(this);
	const auto anchor = QPoint(bar.x() + bar.width() / 2, bar.y());
	if (!_menu->prepareGeometryFor(anchor)) {
		_menu = nullptr;
		return;
	}
	if (_menu->inner().width() > bounds.width()) {
		const auto &padding = st::popupMenuWithIcons.scrollPadding;
		_menu->setForceWidth(
			bounds.width() - padding.left() - padding.right());
		_menu->prepareGeometryFor(anchor);
	}
	const auto inner = _menu->inner();
	const auto left = std::clamp(
		bar.x() + (bar.width() - inner.width()) / 2,
		bounds.x(),
		std::max(bounds.x(), bounds.x() + bounds.width() - inner.width()));
	_menu->move(left - inner.x(), bar.y() - inner.height() - inner.y());
	_menu->popupPrepared();
}

void ChannelBarButton::hideMenu() {
	if (_menu) {
		_menu->hideMenu();
	}
}

void ChannelBarButton::bindVisit(not_null<QWidget*> list) {
	_visit = list.get();
	_offerTimer.cancel();
	hideMoveToast();
}

QWidget *ChannelBarButton::visit() const {
	return _visit.data();
}

void ChannelBarButton::offerChats(not_null<ChannelData*> channel) {
	setChannelState(ChannelBarState::AddToChats);
	_offerTimer.setCallback([=, visit = _visit] {
		if (visit) {
			UpdateJoinBarButton(this, channel);
		}
	});
	_offerTimer.callOnce(kOfferChatsDuration);
}

bool ChannelBarButton::keepChatsOffer(
		not_null<ChannelData*> channel) const {
	return _offerTimer.isActive() && channel->inNews();
}

void ChannelBarButton::showMoveToast(Ui::Toast::Config &&config) {
	hideMoveToast();
	_toast = Ui::Toast::Show(_visit->parentWidget(), std::move(config));
}

void ChannelBarButton::hideMoveToast() {
	if (const auto strong = base::take(_toast).get()) {
		strong->hide();
	}
}

void ChannelBarButton::paintEvent(QPaintEvent *e) {
	const auto none = (_channelState == ChannelBarState::None);
	if (none && !icons().leading) {
		FlatButton::paintEvent(e);
		return;
	}
	auto p = QPainter(this);

	const auto over = isOver();
	const auto inner = QRect(0, height() - _st.height, width(), _st.height);
	p.fillRect(inner, over ? _st.overBgColor : _st.bgColor);

	paintRipple(p, 0, 0);

	const auto &font = over ? _st.overFont : _st.font;
	p.setFont(font);
	p.setRenderHint(QPainter::TextAntialiasing);

	const auto add = (_channelState == ChannelBarState::AddToNews);
	const auto [leading, trailing, leadingSkip, trailingSkip] = icons();
	const auto leadingWidth = leading ? leading->width() : 0;
	const auto edge = pill()
		? _st.capsulePadding
		: std::max(
			st::historyGiftToChannel.width,
			st::historyDirectMessage.width);
	const auto available = std::max(
		width() - 2 * edge - icons().width(),
		0);
	const auto full = font->width(_label);
	const auto fits = (full <= available);
	const auto label = fits ? _label : font->elided(_label, available);
	const auto labelWidth = fits ? full : font->width(label);
	const auto group = icons().width() + labelWidth;
	const auto outer = width();
	const auto left = (outer - group) / 2;
	const auto textLeft = left + leadingWidth + leadingSkip;
	const auto &color = (add || none)
		? (over ? _st.overColor : _st.color)
		: st::historyChannelBarFg;
	const auto tinted = paintCapsule(
		p,
		pill() ? inner : inner.marginsRemoved({ edge, 0, edge, 0 }),
		group,
		color->c);
	const auto paintIcon = [&](const style::icon &icon, int x) {
		const auto y = inner.y() + (_st.height - icon.height()) / 2;
		if (tinted || none) {
			icon.paint(p, x, y, outer, tinted.value_or(color->c));
		} else {
			icon.paint(p, x, y, outer);
		}
	};
	if (leading) {
		paintIcon(*leading, left);
	}
	p.setPen(tinted.value_or(color->c));
	auto option = QTextOption(style::al_top);
	option.setWrapMode(QTextOption::NoWrap);
	p.drawText(
		style::rtlrect(
			textLeft,
			inner.y() + _st.textTop,
			labelWidth,
			_st.height - _st.textTop,
			outer),
		label,
		option);
	if (trailing) {
		paintIcon(*trailing, textLeft + labelWidth + trailingSkip);
	}
}

void ChannelBarButton::hideEvent(QHideEvent *e) {
	hideMenu();
	FlatButton::hideEvent(e);
}

void UpdateJoinBarButton(
		not_null<ChannelBarButton*> button,
		not_null<ChannelData*> channel) {
	if (Api::UsesNewsSubscription(channel)) {
		if (!button->keepChatsOffer(channel)) {
			button->setChannelState(channel->inNews()
				? ChannelBarState::AddedToNews
				: ChannelBarState::AddToNews);
		}
		return;
	}
	button->setChannelState(ChannelBarState::None);
	button->setText(channel->isBroadcast()
		? tr::lng_profile_join_channel(tr::now, tr::upper)
		: (channel->requestToJoin() && !channel->amCreator())
		? tr::lng_profile_apply_to_join_group(tr::now, tr::upper)
		: tr::lng_profile_join_group(tr::now, tr::upper));
}

void UpdateMuteBarButton(
		not_null<ChannelBarButton*> button,
		not_null<History*> history) {
	const auto muted = history->muted();
	if (Api::UsesNewsSubscription(history->peer)) {
		button->setChannelState(ChannelBarState::AddedToChats, muted);
		return;
	}
	button->setChannelState(ChannelBarState::None);
	button->setText(muted
		? tr::lng_channel_unmute(tr::now, tr::upper)
		: tr::lng_channel_mute(tr::now, tr::upper));
	button->setMutedBell(muted);
}

bool HandleChannelBarClick(
		not_null<ChannelBarButton*> button,
		not_null<ChannelBarButton*> feedbackOwner,
		not_null<History*> history,
		std::shared_ptr<ChatHelpers::Show> show) {
	const auto channel = history->peer->asBroadcast();
	if (!channel) {
		return false;
	}
	const auto feedback = Feedback{
		.owner = feedbackOwner.get(),
		.visit = feedbackOwner->visit(),
	};
	const auto state = button->channelState();
	if (state == ChannelBarState::AddToChats) {
		if (FeedbackOwner(feedback, channel) && !channel->amIn()) {
			AddToChats(channel, feedback);
		}
		return true;
	} else if (state != CurrentState(channel)) {
		return true;
	} else if (state == ChannelBarState::None) {
		return false;
	} else if (state == ChannelBarState::AddToNews) {
		AddToNews(channel, feedback);
	} else {
		button->showMenu([=](not_null<Ui::PopupMenu*> menu) {
			if (state == ChannelBarState::AddedToNews) {
				FillNewsMenu(menu, channel, feedback, show);
			} else {
				FillChatsMenu(menu, history, channel, feedback, show);
			}
			DismissOnChanges(menu, history);
		});
	}
	return true;
}

} // namespace HistoryView
