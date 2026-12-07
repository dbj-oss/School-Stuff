#!/usr/bin/env python3
"""Flashcard Set Up (Python) - terminal version of flashcard-template/index.html.

Run:   python3 set_up.py
Needs: Python 3.8+, nothing else.
"""
import json
import os
import random

TITLE = "Flashcard Set Up (Python)"
COURSE = "Course name"
SAVE = "flashcards-progress.json"  # change per deck so progress doesn't mix

# ===== Add cards here =====
# Free response:
#   {"type": "fr", "key": "p1", "src": "Test 1 · #1a", "tag": "Topic",
#    "q": "Problem text", "ans": "Final answer",
#    "formula": ["y_hat = (y·u)/(u·u) · u"],
#    "steps": [("Step title", "What to do and why, every multiplication shown")],
#    "tip": "One-line rule to remember"},
# True or False:
#   {"type": "tf", "key": "tf1", "src": "Test 1 · #1b", "tag": "Topic",
#    "q": "Statement", "a": True, "why": "Why", "ex": "Example or counterexample",
#    "tip": "Rule"},
# List them in the order to study (unit 1 first). Each lettered sub-part gets its own card.
CARDS = []

MODES = {"fr": "Free response", "tf": "True or False"}


def load():
    try:
        with open(SAVE) as fh:
            d = json.load(fh)
        return d.get("status", {}), d.get("picked", {}), d.get("miss", False), d.get("mode", "fr")
    except (OSError, ValueError):
        return {}, {}, False, "fr"


def save():
    with open(SAVE, "w") as fh:
        json.dump({"status": status, "picked": picked, "miss": only_miss, "mode": mode}, fh)


status, picked, only_miss, mode = load()
if mode not in MODES:
    mode = "fr"
shuffled = False


def in_mode():
    return [c for c in CARDS if c["type"] == mode]


def build_order():
    o = [c for c in in_mode() if not (only_miss and status.get(c["key"]) == "got")]
    if shuffled:
        random.shuffle(o)
    return o


def chips(order, cur):
    # one chip per card in this mode: ✓ got it, ✗ review again, · not marked, [n] = current
    out = []
    for n, c in enumerate(in_mode(), 1):
        s = status.get(c["key"])
        if only_miss and s == "got":
            continue
        mark = "✓" if s == "got" else "✗" if s == "again" else "·"
        out.append(f"[{n}{mark}]" if c is cur else f" {n}{mark} ")
    return "".join(out)


def pill(c):
    s = status.get(c["key"])
    return "  (Got it)" if s == "got" else "  (Review again)" if s == "again" else ""


def show_front(c):
    print(f"\n{c['src']}{pill(c)}    {c['tag'].upper()}")
    print("-" * 60)
    print(c["q"])
    print("-" * 60)


def show_back(c):
    print(f"\n{c['src']} · {'Answer' if c['type'] == 'tf' else 'Solution'}{pill(c)}    {c['tag'].upper()}")
    print("-" * 60)
    if c["type"] == "tf":
        print(c["q"])
        if c["key"] in picked:
            ok = picked[c["key"]] == c["a"]
            print(f"\nYou said {'TRUE' if picked[c['key']] else 'FALSE'}. {'✓ Correct' if ok else '✗ Not quite'}")
        print(f"\nANSWER: {'TRUE' if c['a'] else 'FALSE'}")
        print(f"\n1. Why\n   {c['why']}")
        print(f"2. {'Example' if c['a'] else 'Counterexample'}\n   {c['ex']}")
    else:
        print(f"ANSWER: {c['ans']}")
        if c.get("formula"):
            print("\nFORMULA")
            for line in c["formula"]:
                print("   " + line)
        print()
        for i, (title, body) in enumerate(c["steps"], 1):
            print(f"{i}. {title}\n   {body}")
    print(f"\nREMEMBER: {c['tip']}")
    print("-" * 60)


def mark(c, s):
    status[c["key"]] = s
    save()
    print(f"✓ {'Got it' if s == 'got' else 'Marked review again'} · {c['src']}")


def study():
    order = build_order()
    if not in_mode():
        print("\nNo cards yet. Add cards to CARDS at the top of this file.")
        return
    if not order:
        print('\nNo missed cards here. Turn off "only review missed" to see them all.')
        return
    i, flipped = 0, False
    while True:
        c = order[i]
        got = sum(1 for x in order if status.get(x["key"]) == "got")
        print("\n" + chips(order, c))
        print(f"{'Missed only · ' if only_miss else ''}{'Shuffled · ' if shuffled else ''}"
              f"Card {i + 1} of {len(order)} · {got} marked got it")
        if flipped:
            show_back(c)
            cmd = input("[g] got it  [a] review again  [Enter] question  [n] next  [p] back  [#] jump  [q] menu > ").strip().lower()
        else:
            show_front(c)
            keys = "[t] true  [f] false  [Enter] just show answer" if c["type"] == "tf" else "[Enter] flip"
            cmd = input(f"{keys}  [n] next  [p] back  [#] jump  [q] menu > ").strip().lower()
        if cmd == "q":
            return
        if cmd == "":
            flipped = not flipped
        elif cmd in ("t", "f") and c["type"] == "tf" and not flipped:
            picked[c["key"]] = cmd == "t"
            mark(c, "got" if picked[c["key"]] == c["a"] else "again")
            flipped = True
        elif cmd in ("g", "a") and flipped:
            mark(c, "got" if cmd == "g" else "again")
            if only_miss:
                order = build_order()
                if not order:
                    print("\nNo missed cards left.")
                    return
                i = min(i if cmd == "g" else order.index(c), len(order) - 1)
                flipped = False
            elif cmd == "g" and i < len(order) - 1:
                i, flipped = i + 1, False
        elif cmd == "n":
            i, flipped = (i + 1) % len(order), False
        elif cmd == "p":
            i, flipped = (i - 1) % len(order), False
        elif cmd.isdigit():
            all_cards = in_mode()
            n = int(cmd)
            if 1 <= n <= len(all_cards) and all_cards[n - 1] in order:
                i, flipped = order.index(all_cards[n - 1]), False


def clear_wrong():
    wrong = [c for c in in_mode() if status.get(c["key"]) == "again"]
    if not wrong:
        print("No wrong marks to clear.")
        return
    if input(f"Clear {len(wrong)} wrong marks? Type y > ").strip().lower() != "y":
        return
    if input("Are you sure? Type y again > ").strip().lower() != "y":
        return
    for c in wrong:
        status.pop(c["key"], None)
        picked.pop(c["key"], None)
    save()
    print(f"Cleared {len(wrong)}.")


def main():
    global mode, only_miss, shuffled
    while True:
        fr = sum(c["type"] == "fr" for c in CARDS)
        tf = len(CARDS) - fr
        cards = in_mode()
        miss = sum(1 for c in cards if status.get(c["key"]) != "got")
        wrong = sum(1 for c in cards if status.get(c["key"]) == "again")
        print(f"\n{COURSE.upper()} · {fr} FREE RESPONSE · {tf} TRUE OR FALSE")
        print(TITLE)
        print(f"Mode: {MODES[mode]}    Only review missed: {'on' if only_miss else 'off'} ({miss}/{len(cards)})"
              f"    Shuffle: {'on' if shuffled else 'off'}")
        cmd = input("[Enter] study  [m] switch mode  [o] only missed  [s] shuffle  "
                    f"[c] clear wrong marks ({wrong})  [q] quit > ").strip().lower()
        if cmd == "q":
            return
        if cmd == "":
            study()
        elif cmd == "m":
            mode, shuffled = ("tf" if mode == "fr" else "fr"), False
            save()
        elif cmd == "o":
            only_miss = not only_miss
            save()
        elif cmd == "s":
            shuffled = not shuffled
        elif cmd == "c":
            clear_wrong()


if __name__ == "__main__":
    try:
        main()
    except (EOFError, KeyboardInterrupt):
        print()
