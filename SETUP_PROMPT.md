# Flashcard Set Up: prompt for any AI agent

Copy everything below the line into an AI chat (ChatGPT, Claude, Gemini, etc.). Attach photos or text of the problems you want on cards.

---

You are building a study flashcard deck for me as one self-contained HTML file.

## 1. Start from the template

Use this template file as the base, and keep its layout, styling and features exactly:
https://github.com/dbj-oss/School-Stuff/blob/main/flashcard-template/index.html

If you can't open links, ask me to paste the file's contents. If I can't, rebuild it from the spec in section 4.

## 2. Make the cards from my problems

- **Use only the printed problem text.** Ignore anything handwritten (answers, scribbles, grader marks).
- **If you can't read a problem clearly, ask me** for the exact statement. Don't guess.
- **Give every lettered sub-part its own card:** 7a, 7b and 7c become three cards.
- **Label each card with its source,** like `Test 2 · #5b`.
- **Sort the cards in course order** (unit 1 first, then unit 2, and so on). Don't split them into subject sections.
- **Put each card in one of two modes:**
  - **True or False:** `tf({...})`, with the answer, a plain-English reason, and an example or counterexample.
  - **Free response:** `fr({...})`, with a final answer, numbered steps, and a one-line "Remember" tip.

## 3. How to write the solutions

- Show every step, including each multiplication. Leave nothing for me to figure out.
- Show the work in matrix or vector form where it applies, using the template's helpers (`m`, `col`, `reduce`, `av`, `mm`, `dot`).
- Use plain, simple language, as if explaining to a beginner.
- Add a **Formula** box to every free-response card that has a formula. Write the formula in LaTeX in the `FORM` map, so it renders as real math, not code. Keep long formulas on one line; it's fine if they scroll sideways.
- Check every answer by computing it (code or a careful re-check). Tell me which answers you weren't sure about.

## 4. Spec, in case you have to rebuild the template

The template is one HTML file with no build step. It loads KaTeX from cdnjs and has these features:

1. **Header:** course name, deck title, card counts.
2. **Collapsible "Quick rules" box.**
3. **Mode toggle:** Free response / True or False, each showing its card count.
4. **"Only review missed" checkbox:** hides cards marked Got it and grays out their number buttons. Next to it is a **"Clear wrong marks" button** (solid deep blue, needs two taps to confirm).
5. **A row of numbered buttons, one per card:** green if marked Got it, orange if Review again, outlined if it's the current card.
6. **The card:**
   - Tap it to flip either way.
   - The back shows the answer, the formula box, numbered steps and a "Remember" tip.
   - Got it and Review again buttons, which show a pop-up note and a label on the card.
   - True or False fronts have True and False buttons that grade you and mark the card automatically.
7. **Controls:** Back, Flip, Next, Shuffle (or back to original order), Reshuffle.
8. **Keyboard:** ← → to move, Space to flip, T and F to answer.
9. **Marks are saved** in localStorage.
10. **Theme:** aqua/blue (background `#CDEEF3`, paper `#EAF8FA`, accent `#7CCFDD`, ink `#0E2E3A`), with graph-paper card backgrounds.
11. **Phone-friendly:** works at 360 px wide.

## 5. Deliver

Give me the finished HTML file. Then list in one short line each:

- how many cards are in each mode
- any problem you couldn't read
- any answer you weren't sure of
