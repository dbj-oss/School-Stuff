# School Stuff

**Start here:** open `flashcard-template/index.html` in a browser. It should look right, with no cards yet.

## Add cards (about 10 min for your first card)

1. Open `flashcard-template/index.html` in a text editor
2. Find `/* ===== Add cards here =====`
3. Copy the `fr({...})` or `tf({...})` example under it and fill it in
4. Add the card's `key` to `SRC` with its label, like `'p1':'Test 1 · #1a'`
5. Save and refresh the browser

## What's in the template

- Two modes: True or False, and Free response
- "Only review missed", plus Got it / Review again marks
- Shuffle, and tap to flip
- Formula box with real math (KaTeX)

## Terminal versions

- **Python:** `python3 flashcard-set-up-python/set_up.py`
- **C:** `cc -O2 -o set_up flashcard-set-up-c/set_up.c && ./set_up`

They have the same features as the HTML version. Add cards to `CARDS` at the top of each file. Formulas show as plain text.

## Want an AI to build a deck for you?

Paste `SETUP_PROMPT.md` into any AI chat, along with photos of your problems.
