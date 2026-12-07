/* Flashcard Set Up (C) - terminal version of flashcard-template/index.html.
 *
 * Build:  cc -O2 -o set_up set_up.c
 * Run:    ./set_up
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TITLE  "Flashcard Set Up (C)"
#define COURSE "Course name"
#define SAVE   "flashcards-progress.txt" /* change per deck so progress doesn't mix */
#define MAXF 8
#define MAXS 16

typedef struct {
    char type;               /* 'r' = free response, 't' = true or false, 0 = end of list */
    const char *key, *src, *tag, *q;
    const char *ans;                     /* free response */
    const char *formula[MAXF];           /* free response, optional */
    const char *steps[MAXS][2];          /* free response: {title, text} */
    int a;                               /* true or false: 1 = TRUE, 0 = FALSE */
    const char *why, *ex;                /* true or false */
    const char *tip;
} Card;

/* ===== Add cards here =====
 * Free response:
 *   {'r', "p1", "Test 1 · #1a", "Topic", "Problem text", "Final answer",
 *    {"y_hat = (y·u)/(u·u) · u"},
 *    {{"Step title", "What to do and why, every multiplication shown"}},
 *    0, NULL, NULL, "One-line rule to remember"},
 * True or False:
 *   {'t', "tf1", "Test 1 · #1b", "Topic", "Statement", NULL, {0}, {{0}},
 *    1, "Why", "Example or counterexample", "Rule"},
 * List them in the order to study (unit 1 first). Each lettered sub-part gets its own card. */
static Card CARDS[] = {
    {0} /* keep this last */
};

static int n_cards;
static char status[sizeof CARDS / sizeof *CARDS];   /* 'g' got it, 'a' review again, 0 none */
static signed char picked[sizeof CARDS / sizeof *CARDS]; /* -1 none, 0 false, 1 true */
static char mode = 'r';
static int only_miss = 0, shuffled = 0;
static int order[sizeof CARDS / sizeof *CARDS], n_order;

static void save(void) {
    FILE *fh = fopen(SAVE, "w");
    if (!fh) { perror(SAVE); return; }
    fprintf(fh, "mode %c\nmiss %d\n", mode, only_miss);
    for (int i = 0; i < n_cards; i++)
        if (status[i]) fprintf(fh, "%s %c %d\n", CARDS[i].key, status[i], picked[i]);
    fclose(fh);
}

static void load(void) {
    for (int i = 0; i < n_cards; i++) picked[i] = -1;
    FILE *fh = fopen(SAVE, "r");
    if (!fh) return;
    char key[128], s; int p;
    if (fscanf(fh, "mode %c\nmiss %d\n", &mode, &only_miss) != 2 || (mode != 'r' && mode != 't')) mode = 'r';
    while (fscanf(fh, "%127s %c %d\n", key, &s, &p) == 3)
        for (int i = 0; i < n_cards; i++)
            if (!strcmp(CARDS[i].key, key)) { status[i] = s; picked[i] = (signed char)p; }
    fclose(fh);
}

static int count_mode(void) {
    int n = 0;
    for (int i = 0; i < n_cards; i++) n += CARDS[i].type == mode;
    return n;
}

static void build_order(void) {
    n_order = 0;
    for (int i = 0; i < n_cards; i++)
        if (CARDS[i].type == mode && !(only_miss && status[i] == 'g')) order[n_order++] = i;
    if (shuffled)
        for (int i = n_order - 1; i > 0; i--) { int j = rand() % (i + 1), t = order[i]; order[i] = order[j]; order[j] = t; }
}

static void readline(char *buf, int n) {
    if (!fgets(buf, n, stdin)) { putchar('\n'); exit(0); }
    buf[strcspn(buf, "\r\n")] = 0;
}

static const char *pill(int c) {
    return status[c] == 'g' ? "  (Got it)" : status[c] == 'a' ? "  (Review again)" : "";
}

static void line(void) { puts("------------------------------------------------------------"); }

static void chips(int cur) {
    int n = 0;
    for (int i = 0; i < n_cards; i++) {
        if (CARDS[i].type != mode) continue;
        n++;
        if (only_miss && status[i] == 'g') continue;
        const char *m = status[i] == 'g' ? "✓" : status[i] == 'a' ? "✗" : "·";
        printf(i == cur ? "[%d%s]" : " %d%s ", n, m);
    }
    putchar('\n');
}

static void show_front(int c) {
    printf("\n%s%s    %s\n", CARDS[c].src, pill(c), CARDS[c].tag);
    line(); puts(CARDS[c].q); line();
}

static void show_back(int c) {
    const Card *k = &CARDS[c];
    printf("\n%s · %s%s    %s\n", k->src, k->type == 't' ? "Answer" : "Solution", pill(c), k->tag);
    line();
    if (k->type == 't') {
        puts(k->q);
        if (picked[c] >= 0)
            printf("\nYou said %s. %s\n", picked[c] ? "TRUE" : "FALSE", picked[c] == k->a ? "✓ Correct" : "✗ Not quite");
        printf("\nANSWER: %s\n\n1. Why\n   %s\n2. %s\n   %s\n", k->a ? "TRUE" : "FALSE", k->why,
               k->a ? "Example" : "Counterexample", k->ex);
    } else {
        printf("ANSWER: %s\n", k->ans);
        if (k->formula[0]) {
            puts("\nFORMULA");
            for (int i = 0; i < MAXF && k->formula[i]; i++) printf("   %s\n", k->formula[i]);
        }
        putchar('\n');
        for (int i = 0; i < MAXS && k->steps[i][0]; i++) printf("%d. %s\n   %s\n", i + 1, k->steps[i][0], k->steps[i][1]);
    }
    printf("\nREMEMBER: %s\n", k->tip);
    line();
}

static void mark(int c, char s) {
    status[c] = s;
    save();
    printf("✓ %s · %s\n", s == 'g' ? "Got it" : "Marked review again", CARDS[c].src);
}

static int pos_of(int c) {
    for (int i = 0; i < n_order; i++) if (order[i] == c) return i;
    return -1;
}

static void study(void) {
    char cmd[32];
    build_order();
    if (!count_mode()) { puts("\nNo cards yet. Add cards to CARDS near the top of this file."); return; }
    if (!n_order) { puts("\nNo missed cards here. Turn off \"only review missed\" to see them all."); return; }
    int i = 0, flipped = 0;
    for (;;) {
        int c = order[i], got = 0;
        for (int j = 0; j < n_order; j++) got += status[order[j]] == 'g';
        putchar('\n'); chips(c);
        printf("%s%sCard %d of %d · %d marked got it\n", only_miss ? "Missed only · " : "", shuffled ? "Shuffled · " : "",
               i + 1, n_order, got);
        if (flipped) {
            show_back(c);
            printf("[g] got it  [a] review again  [Enter] question  [n] next  [p] back  [#] jump  [q] menu > ");
        } else {
            show_front(c);
            printf("%s  [n] next  [p] back  [#] jump  [q] menu > ",
                   CARDS[c].type == 't' ? "[t] true  [f] false  [Enter] just show answer" : "[Enter] flip");
        }
        readline(cmd, sizeof cmd);
        if (!strcmp(cmd, "q")) return;
        if (!cmd[0]) flipped = !flipped;
        else if ((!strcmp(cmd, "t") || !strcmp(cmd, "f")) && CARDS[c].type == 't' && !flipped) {
            picked[c] = cmd[0] == 't';
            mark(c, picked[c] == CARDS[c].a ? 'g' : 'a');
            flipped = 1;
        } else if ((!strcmp(cmd, "g") || !strcmp(cmd, "a")) && flipped) {
            mark(c, cmd[0]);
            if (only_miss) {
                build_order();
                if (!n_order) { puts("\nNo missed cards left."); return; }
                if (cmd[0] == 'a') i = pos_of(c);
                if (i >= n_order) i = n_order - 1;
                flipped = 0;
            } else if (cmd[0] == 'g' && i < n_order - 1) { i++; flipped = 0; }
        } else if (!strcmp(cmd, "n")) { i = (i + 1) % n_order; flipped = 0; }
        else if (!strcmp(cmd, "p")) { i = (i - 1 + n_order) % n_order; flipped = 0; }
        else if (cmd[0] >= '0' && cmd[0] <= '9') {
            int want = atoi(cmd), n = 0;
            for (int k = 0; k < n_cards; k++)
                if (CARDS[k].type == mode && ++n == want && pos_of(k) >= 0) { i = pos_of(k); flipped = 0; }
        }
    }
}

static void clear_wrong(void) {
    char a[8];
    int wrong = 0;
    for (int i = 0; i < n_cards; i++) wrong += CARDS[i].type == mode && status[i] == 'a';
    if (!wrong) { puts("No wrong marks to clear."); return; }
    printf("Clear %d wrong marks? Type y > ", wrong); readline(a, sizeof a);
    if (strcmp(a, "y")) return;
    printf("Are you sure? Type y again > "); readline(a, sizeof a);
    if (strcmp(a, "y")) return;
    for (int i = 0; i < n_cards; i++)
        if (CARDS[i].type == mode && status[i] == 'a') { status[i] = 0; picked[i] = -1; }
    save();
    printf("Cleared %d.\n", wrong);
}

int main(void) {
    char cmd[32];
    while (CARDS[n_cards].type) n_cards++;
    srand((unsigned)time(NULL));
    load();
    for (;;) {
        int fr = 0, miss = 0, wrong = 0, n = count_mode();
        for (int i = 0; i < n_cards; i++) {
            fr += CARDS[i].type == 'r';
            if (CARDS[i].type == mode) { miss += status[i] != 'g'; wrong += status[i] == 'a'; }
        }
        printf("\n%s · %d FREE RESPONSE · %d TRUE OR FALSE\n%s\n", COURSE, fr, n_cards - fr, TITLE);
        printf("Mode: %s    Only review missed: %s (%d/%d)    Shuffle: %s\n",
               mode == 'r' ? "Free response" : "True or False", only_miss ? "on" : "off", miss, n, shuffled ? "on" : "off");
        printf("[Enter] study  [m] switch mode  [o] only missed  [s] shuffle  [c] clear wrong marks (%d)  [q] quit > ", wrong);
        readline(cmd, sizeof cmd);
        if (!strcmp(cmd, "q")) return 0;
        if (!cmd[0]) study();
        else if (!strcmp(cmd, "m")) { mode = mode == 'r' ? 't' : 'r'; shuffled = 0; save(); }
        else if (!strcmp(cmd, "o")) { only_miss = !only_miss; save(); }
        else if (!strcmp(cmd, "s")) shuffled = !shuffled;
        else if (!strcmp(cmd, "c")) clear_wrong();
    }
}
