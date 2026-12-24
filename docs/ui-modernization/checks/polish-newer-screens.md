# Newer screens checks

Date: 2026-12-24. Built during the night on the user's word to
continue without questions; the user approved the look the same day. Plan:
[newer screens without solid blocks](../plans/2026-12-24-polish-newer-screens.md).

Commit: `275a8ebfc2`, with one more `lib_ui` commit pinned by it. Windows: 11 Pro,
build 26300.

## What changed

- News, its rows, cards and fades paint the conversation panel; the card about a
  hidden post has the soft hover color.
- In the chat list, the line of a forum's last topic, "search in", the section
  bars of a search, the search suggestions and the loading rows are see-through.
- The pictures that move when a chat leaves the list or the archive row
  collapses have no solid ground.
- The text of a section bar in a search keeps 4.5:1 on its bar.

![News and search by day](images/polish-newer-screens/news-and-search-day.png)

![News and search at night](images/polish-newer-screens/news-and-search-night.png)

## Rows

| Row | Result |
| --- | --- |
| See-through | Pass at 100% and 200%, day and night: 12 checks in each run. Each measures the share of fully solid pixels in a widget. |
| Without transparency, and layout off | Pass: 6 checks in each run. Looked at, not compared with pictures from before. |
| Independent review | Eight findings over this part and the second round of buttons, all fixed: this part's are below, the others in the [buttons record](polish-buttons-second.md#review). |

Fixed after the review: the hidden post card, the result rows of search in a
chat, two archive rows over each other in a narrow list, the last topic's line
missing for one paint after transparency is turned on, and a light band
crossing the loading rows.

## Not checked

- The slide between the tabs of News: it does not run in a hidden window.
- The list at its narrowest, with pictures only. The scenario made the list
  narrower but did not reach that width.
- The band over the loading rows and the last topic's line right after
  transparency is turned on: fixed and read, not captured.
- Real posts with photos and video.
