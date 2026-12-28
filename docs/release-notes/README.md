# Release notes

What is new in each Lumigram release, written for the people who use it.

- [next.md](next.md) holds the notes for the next release. Add to it in the
  same change that brings something a user will notice.
- `images/next/` holds its pictures.
- Notes of published releases are on the
  [Releases page](https://github.com/KakunArtem/Lumigram/releases).

## Writing an entry

- One bullet per change: a short bold lead, then a sentence or two on what the
  user sees and where to find it. No code names, file names or plan numbers.
- Say which setting turns it off if there is one.
- Add a picture when the change is something to look at. Use a made-up
  account only: no real names, chats or phone numbers. A see-through window
  goes over a drawn backdrop, never over the real desktop.
- Give every picture alt text that says what it shows.

## Publishing

The Release workflow drafts the release with the install and signing lines.
When a release is published:

1. Put the text of `next.md`, without its first heading, above those lines.
2. Upload the pictures from `images/next/` to the release and point the
   picture links at the uploaded files, as earlier releases do.
3. Rename `next.md` to the release's label, such as `beta25.md`, and
   `images/next/` to `images/beta25/`, fix the links, and start a new
   `next.md`.
