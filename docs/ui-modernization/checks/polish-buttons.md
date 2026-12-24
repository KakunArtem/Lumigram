# V8 buttons checks

Date: 2026-12-22. Done: all five tasks are complete, and the user approved the
buttons on 2026-12-23. Plan: [buttons](../plans/2026-12-22-polish-buttons.md).
Reference: [V8 record](../polish-references/v8-buttons/README.md).

Commit: `cdc8f1af75`, with `lib_ui` `2a3dc83`, on Telegram 7.5.3 with Qt 6.12.1.
The rows below were first run on 7.4.7; see [after the merge](#after-the-merge).
Windows: 11 Pro, build 26300.
Interface scale: 100%, 125%, 150% and 200%, set with `-scale`.

## How it was checked

A disposable `-testagent` scenario runs the real sign-in, lock and box code in
signed-out throwaway profiles, with the layout and window transparency each on
and off, day and night. Its window is kept off every screen. It has no account,
so the conversation action is the real `FlatButton` with the real style on the
composer's fill, not an open chat.

These are captures of what the app paints, not of the desktop. Where a surface
is translucent, the ends of the measured Acrylic range (`AcrylicRange`) are put
behind it. The plan asked for native captures; those need a focused window in
front of the user, so they are left for the user's look.

The first contrast run was wrong and was thrown away: a material fill replaces
the pixels under it, and the capture dropped its transparency, so the ground
never showed. The numbers below are from the corrected run.

## Rows

| Row | Result |
| --- | --- |
| Solid parity | Pass at 100%. With "Use Soft Panels layout" off, all 34 comparable captures per run are identical to those taken at `0ca6e1aa8a`, with transparency on and off. Other scales have no captures from before to compare with. |
| Material | Seen in the captures only. Not seen over a real desktop. |
| Contrast | Pass for every tinted label: 4.51:1 at the lowest. The filled button and "Select messages" are lower; neither is tinted, and both colors are the theme's. See [contrast](#contrast). |
| States | Rest, hover and a held press were captured. Keyboard focus: see [keyboard focus](#keyboard-focus). `RoundButton` has no disabled look. |
| Scale | Pass at 100%, 125%, 150% and 200%: no clipped label, uneven corner or seam was seen, and each large button has its computed width and height and is centered. |
| RTL | Not applicable: the app never switches the layout to right-to-left ([final record](final.md#matrix)). With the toolkit's flag forced, the four places mirror and stay centered. A titled box cuts its body text then, with the layout on and off alike. |
| Unit tests | `test_window_material`: 193 checks, 0 failures. |

![The four places by day](images/polish-buttons/four-places-day.png)

![The four places at night](images/polish-buttons/four-places-night.png)

Both pictures are at 100% with transparency on.

## Sizes

| Button | Size at 100% |
| --- | --- |
| Sign-in "Start Messaging", phone step "Next" | 160 × 36 |
| Sign-in with a long German label | 305 × 36, centered |
| Lock "Submit" | 160 × 36, centered |
| Box "OK", "Delete", "Change" | 72, 74 and 81 wide, 34 high |
| "Join channel", "Unblock" | 133 × 32 and 102 × 32, in the 46 px strip |

The conversation strip takes a click at its edge as well as on the capsule. In
the narrowest chat column, where the strip is 356 px wide, a long German label
stays clear of the icons at both ends. A strip with no text draws no capsule.

## Contrast

Measured by the code `Measure-Contrast.ps1` uses, on the captures at 100%; 200%
gives the same passes and failures. Each cell is the lower of the two Acrylic
ends, or the one solid ground, at rest / hovered.

| Label | Day, transparency on | Night, transparency on | Day, solid | Night, solid |
| --- | --- | --- | --- | --- |
| Box, tinted | 6.28 / 5.53 `#005583` | 6.24 / 4.96 `#a0d1ff` | 5.04 / 4.58 `#00689f` | 5.44 / 4.53 `#73bcfc` |
| Box, tinted red | 5.27 / 4.74 `#b02e33` | 5.39 / 4.81 `#ff7975` | 5.05 / 4.54 `#b33236` | 5.06 / 4.51 `#ff6f6c` |
| "Join channel" | 6.05 / 5.29 `#005583` | 5.83 / 4.70 `#a1d2ff` | 5.04 / 4.58 `#00689f` | 5.49 / 4.57 `#73bdfd` |
| "Unblock" | 5.07 / 4.56 `#b02e33` | 5.03 / 4.54 `#ff7975` | 5.08 / 4.57 `#b33236` | 5.06 / 4.51 `#ff6f6c` |
| Filled (the theme's) | 2.67 / 2.77 `#ffffff` | 5.39 / 4.85 `#ffffff` | 2.67 / 2.77 `#ffffff` | 5.39 / 4.85 `#ffffff` |
| "Add to News" | 6.05 / 5.29 `#005583` | 5.83 / 4.70 `#a1d2ff` | 5.04 / 4.58 `#00689f` | 5.49 / 4.57 `#73bdfd` |
| The other News labels | 14.45 / 11.79 `#000000` | 7.52 / 5.76 `#f5f5f5` | 15.02 / 12.29 `#000000` | 8.13 / 6.12 `#f5f5f5` |
| "Select messages", nothing selected (no tint) | 7.66 `#505050` | 9.48 `#b9cfe6` | **2.82** `#999999` | **4.23** `#708499` |

The sheet's label colors were `#11689a` by day, `#9ecdf7` at night, `#a73e3e`
for red by day and `#f59297` for red at night.

## Keyboard focus

- **Without a screen reader, Tab never reaches a button.** `lib_ui` gives
  buttons a focus policy only while a screen reader is active. The scenario
  found every button without one. This is upstream's behavior.
- **With a screen reader, a focused button looks like any other.** Each button
  was given that policy, the focus and a focus event. Filled, tinted, tinted
  red and plain label buttons were unchanged to the pixel, with the layout on
  and off. The button code draws nothing for focus.

The scenario gave the focus directly. No real screen reader or Tab key was
used.

## Findings

- **The day tint is greyer with transparency on.** The tint is made from the
  palette's label color, which material mode has already darkened to
  `#005583`. With transparency off it is close to the sheet.
- **No focus mark on any button**, as above.

## Review

A fresh reviewer read the whole change on 2026-12-22 and found nothing
critical. Fixed after it, each with a check that failed first unless noted:

- **The sticker set box's Remove button** had a tint under a label that a child
  widget paints in the theme's red, so the label was not raised. A button with
  no text of its own now gets no tint and no 72 px minimum.
- **"Select messages" with nothing selected** sat on a grey capsule that lowered
  its contrast to 2.50 by day and 3.29 at night with transparency off. A label
  with a color override now gets no capsule, which is a change from the plan.
- **A theme where no label color reads on the tint** still got the tint, with
  the label unchanged. Such a button now stays plain, as the polish plan's risk
  table promises.
- **The selection bar's outer corners** stayed 8 px while the inner ones became
  10. All are 10 px now. This one needs an account and was only read, not run.

Left as they are:

- The lock button is centered on resize only. A language change while locked,
  with a label over 160 px, leaves it off center until the window is resized.
- Boxes and the conversation strip share one set of grounds. A theme that is
  light in one and dark in the other loses the tint in both.
- A button that gains or loses its tint after it is shown keeps its width until
  its text changes, at most 22 px off.
- The tint is computed again on every paint of a tinted button.

## After the merge

On 2026-12-22 and 23 the branch was merged with Telegram 7.5.3 and every
scenario check ran again at 100%, 125%, 150% and 200% and with the forced
right-to-left flag. All pass. Qt 6.12.1 sets text slightly tighter, with the
layout on and off alike, so most captures differ from those before the merge;
a sample of six places compared by eye shows the same buttons.

Telegram 7.5 draws the bottom button of a channel that uses News in its own
class, `ChannelBarButton`, which skipped the capsule. It now has one in all
five looks: "Add to News", "Add to Chats", "Added to News" and "Added to Chats"
with sound on and muted. The icons and the arrow take the label's color, and
the capsule keeps clear of the gift and message buttons. The new check failed
in all five looks, day and night, before the change. With the layout off the
captures are identical before and after it, except the sign-in QR code. The
clicks, the menu and the change from one look to the next need an account and
were not run.

## Differences from the sheet

Those the plan [lists](../plans/2026-12-22-polish-buttons.md#differences-from-the-sheet)
hold: four places, 34 px box buttons, the theme's hover on a plain label
button, no disabled or focus drawing, upper case in the conversation action and
the app's own label colors. Found in the captures: the greyer day tint above.

## What is left

The [second round](polish-buttons-second.md) built part of this list.
This is where the next button plan starts. Taken from the style files with
inheritance resolved.

### Boxes with one wide button

`buttonWide` is set in 13 places. 30 named box styles have it, their own or
inherited, and one more is a field inside `storiesSendStoryBoxStyle`. The
buttons are 42 px high except where noted.

| File | Box styles |
| --- | --- |
| `boxes/boxes.style`, `boxes/compose_ai_box.style` | `sendStoryBox`, `aiComposeBox`, `aiComposeBoxWithSend` |
| `boxes/connection_box.style` | `proxyApplyBox` (38 px) |
| `calls/calls.style` | `confcallLinkBoxInitial`, `confcallLinkBox`, `confcallJoinBox`, `groupCallLinkBox`, `groupCallUnlockBox` |
| `chat_helpers/chat_helpers.style` | `stickerSetBox` |
| `info/info.style` | `collectionEditBox` |
| `info/channel_statistics/boosts/giveaway/giveaway.style` | `giveawayGiftCodeBox`, `darkGiftCodeBox` |
| `media/view/media_view.style` | the box in `storiesSendStoryBoxStyle` (21 px radius) |
| `ui/chat/chat.style` | `stakeBox` |
| `ui/effects/credits.style` | `giftBox`, `giftLimitedBox`, `giftCraftBox`, `upgradeGiftBox`, `upgradeGiftWithPricesBox`, `darkUpgradeGiftBox`, `giftTooManyPinnedBox` |
| `ui/effects/premium.style` | `storyPostingLimitBox` (44 px), `boostBox`, `showOrBox`, `paidReactBox`, `darkEditStarsBox`, `starrefFooterBox` |
| `wallet/wallet.style` | `walletDetailsBox`, `walletReceiveBox`, `walletPillBox` |

### Buttons 40 px high or more

39 named `RoundButton` styles. Buttons written inside a box or another style are
not counted.

| Screen | Styles, with their height |
| --- | --- |
| Sign-in and lock, upstream's; Soft Panels has its own | `introNextButton` 42, `introFragmentButton` 42, `passcodeSubmit` 42 |
| Wallpaper preview | `backgroundConfirm` 44, `backgroundConfirmCancel` 44 |
| Boxes | `fragmentBoxButton` 42, `aiComposeBoxButton` 42, `aiToneDeleteButton` 42, `urlAuthCodesButton` 58, `stickerSetBoxRemoveButton` 42 |
| Calls | `confcallLinkButton` 42, `confcallLinkCopyButton` 42, `confcallLinkShareButton` 42 |
| Chat toasts and bars | `processingVideoView` 52, `historyPremiumViewSet` 44 |
| Chat list search | `postsSearchIntroButton` 42 |
| Export | `exportCancelButton` 44, `exportDoneButton` 44 |
| Profile, communities, stories | `infoOpenApp` 40, `communityAddChatButton` 40, `similarChannelsLock` 44, `storiesBottomButton` 40, `storiesUnsupportedUpdate` 42 |
| Giveaways, credits, Premium, affiliate programs | `giveawayGiftCodeStartButton` 42, `giveawayGiftCodeBoxButton` 42, `creditsSettingsBigBalanceButton` 40, `showOrShowButton` 42, `starrefFooterButton` 42, `starrefCopyButton` 42, `starrefBottomButton` 44 |
| Passport | `passportPasswordSubmit` 44, `passportPanelAuthorize` 49, `passportPanelSaveValue` 49 |
| Mini Apps, location picker | `botWebViewBottomButton` 40, `pickLocationChooseOnMap` 44 |
| Wallet | `walletSendButton` 40, `walletReceiveBuyButton` 42, `walletConnectCancelButton` 40 |
| Theme editor | `themeEditorSoftSave` 40, a pill already |

### Styles that keep a 6 or 8 px corner

| Style | Radius | Height |
| --- | --- | --- |
| `collectibleCopy`, `collectibleMore` | 6 | 36 |
| `inviteLinkButton`, with its Copy, Share, Reactivate and Delete variants | 6 | 36 |
| `giveawayGiftCodeStartButton` | 6 | 42 |
| `aiTonePreviewAnotherExampleButton` | 8 | 26 |
| `channelEarnHistoryRecipientButton` | 8 | 34 |
| `uniqueAttributeModel`, with Backdrop and Symbol | 8 | 34 |

`fragmentBoxButton` also has 6 px, inherited from `introNextButton`.

### Conversation buttons without a capsule

| Place | Style |
| --- | --- |
| Topics, comments and sublists (`HistoryView::BottomControls`): join, start, mute, report, unblock | `historyComposeButton`, `historyUnblock` |
| Admin log filter, search in chat, pinned messages | `historyComposeButton` |
| The frozen-account bar in the chat list | `historyComposeButton` |
| Contact status bar, "Mark as read" in the chat preview | `historyContactStatusButton`, `previewMarkRead`, both derived from it |

## The user's look

On 2026-12-23 the user was sent the two pictures above, confirmed that their
"all good" covered these buttons too, and asked to mark the workstream done.
They did not name the places one by one. These were on the list to look at, and
none is recorded as checked on its own:

- sign-in, lock, a confirming box and the conversation action, judged for shape
  and size over the real desktop;
- the conversation action in an unjoined channel, a joined one with its gift and
  message icons, a bot that was not started, a blocked user and a frozen account;
- the password and sign-up steps, and the code step's Fragment button;
- the selection bar's Forward and Delete, and a settings search that highlights
  a button;
- a real delete-chat box and a sticker set box.
