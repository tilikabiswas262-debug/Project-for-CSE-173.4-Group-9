/*
 * ==========================================================================
 *  RELATION CLOSURE ENGINE   -   single-file version
 *  CSE 173, Group 9 - North South University
 * ==========================================================================
 *  Represents a relation as an n x n matrix of 0/1 values and computes its
 *  reflexive, symmetric and transitive closures.
 *
 *  TEAM and who wrote which part:
 *    Part 1  Matrix, input, display, main menu   Raiana Tabassum Roza (Roza)   2625101642
 *    Part 2  Reflexive and symmetric closures    Tilika Biswas (Tilika)        2621946042
 *    Part 3  Transitive closure (Warshall)       Fatima Jannat (Fatima)        2613331642
 *    Part 4  Verification and testing            Alima Binta Ahamed (Mishuli)  2622652042
 *
 *  Build:  gcc -Wall -Wextra -o relations main.c
 *  Run:    ./relations            interactive menu
 *          ./relations --demo     built-in example with all closures
 *          ./relations --test     built-in test suite
 *          ./relations --no-color plain output (can be combined)
 * ==========================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 12

typedef struct {
    int n;
    int m[MAX][MAX];
} Relation;

/* ---------- declarations: lets every part call the others ---------- */
/* ===== PART 1 : matrix, input, display, main  -  by Roza ===== */
void colors_off(void);
void read_line(char *buf, size_t sz);
int  read_int(const char *prompt, int lo, int hi);
void pause_enter(void);
void title(const char *t);
void rel_init(Relation *r, int n);
int  count_pairs(const Relation *r);
void print_pairs(const Relation *r);
void print_matrix(const Relation *r, const char *name, const Relation *base);
void print_new_pairs(const Relation *after, const Relation *before);

/* ===== PART 2 : reflexive and symmetric closures  -  by Tilika ===== */
Relation reflexive_closure(const Relation *r);
Relation symmetric_closure(const Relation *r);
void reflexive_report(const Relation *r);
void symmetric_report(const Relation *r);

/* ===== PART 3 : transitive closure (Warshall)  -  by Fatima ===== */
Relation transitive_closure(const Relation *r, int trace, int stepmode);
void transitive_report(const Relation *r, int stepmode);

/* ===== PART 4 : verification and testing  -  by Mishuli ===== */
int  is_reflexive(const Relation *r);
int  is_symmetric(const Relation *r);
int  is_transitive(const Relation *r);
void property_table(const Relation *r);
Relation transitive_closure_by_powers(const Relation *r);
int  verify_closures(const Relation *r, int quiet);
int  run_self_tests(void);

/* ======================================================================== */
/*  PART 1 : matrix, input, display, main menu   -   by Roza */
/* ======================================================================== */
/*
 * PART 1 : matrix representation, input, display, main
 * CSE 173 Group 9 - North South University
 * Author : Raiana Tabassum Roza (Roza) - ID 2625101642
 *
 * Owns: the Relation matrix, entering a relation (pairs or matrix),
 *       printing pairs and matrices (new pairs in green), the menu and main().
 */

const char *RED = "\033[31m", *GRN = "\033[1;32m", *CYN = "\033[36m",
           *DIM = "\033[2m",  *BLD = "\033[1m",    *RST = "\033[0m";

/* @author Roza */
void colors_off(void) {
    RED = GRN = CYN = DIM = BLD = RST = "";
}

/* ---------- safe input ---------- */
/* @author Roza */
void read_line(char *buf, size_t sz) {
    if (!fgets(buf, (int)sz, stdin)) {
        printf("\nInput closed. Goodbye!\n");
        exit(0);
    }
}

/* @author Roza */
int read_int(const char *prompt, int lo, int hi) {
    char buf[64];
    int v;
    for (;;) {
        printf("%s", prompt);
        read_line(buf, sizeof buf);
        if (sscanf(buf, "%d", &v) == 1 && v >= lo && v <= hi) return v;
        printf("%s  Please enter a number from %d to %d.%s\n", RED, lo, hi, RST);
    }
}

/* @author Roza */
void pause_enter(void) {
    char b[16];
    printf("%s  [Press Enter to continue]%s", DIM, RST);
    read_line(b, sizeof b);
}

/* @author Roza */
void title(const char *t) {
    printf("\n%s=== %s ===%s\n", BLD, t, RST);
}

/* ---------- the matrix ---------- */
/* @author Roza */
void rel_init(Relation *r, int n) {
    r->n = n;
    memset(r->m, 0, sizeof r->m);
}

/* @author Roza */
int count_pairs(const Relation *r) {
    int c = 0;
    for (int i = 0; i < r->n; i++)
        for (int j = 0; j < r->n; j++) c += r->m[i][j];
    return c;
}

/* @author Roza */
void print_pairs(const Relation *r) {
    int first = 1;
    printf("{ ");
    for (int i = 0; i < r->n; i++)
        for (int j = 0; j < r->n; j++)
            if (r->m[i][j]) {
                printf("%s(%d,%d)", first ? "" : ", ", i + 1, j + 1);
                first = 0;
            }
    printf("%s }\n", first ? "empty" : "");
}

/* entries that are 1 here but 0 in `base` are shown in green */
/* @author Roza */
void print_matrix(const Relation *r, const char *name, const Relation *base) {
    printf("\n  %s\n      ", name);
    for (int j = 0; j < r->n; j++) printf("%2d ", j + 1);
    printf("\n      ");
    for (int j = 0; j < r->n; j++) printf("---");
    printf("\n");
    for (int i = 0; i < r->n; i++) {
        printf("  %2d |", i + 1);
        for (int j = 0; j < r->n; j++) {
            if (r->m[i][j] && base && !base->m[i][j]) printf("%s%2d%s ", GRN, 1, RST);
            else if (r->m[i][j])                      printf("%s%2d%s ", CYN, 1, RST);
            else                                      printf("%s%2d%s ", DIM, 0, RST);
        }
        printf("\n");
    }
}

/* @author Roza */
void print_new_pairs(const Relation *after, const Relation *before) {
    int any = 0;
    printf("  New pairs: ");
    for (int i = 0; i < after->n; i++)
        for (int j = 0; j < after->n; j++)
            if (after->m[i][j] && !before->m[i][j]) {
                printf("%s(%d,%d)%s ", GRN, i + 1, j + 1, RST);
                any = 1;
            }
    printf("%s\n", any ? "" : "none");
}

/* ---------- entering a relation ---------- */
/* @author Roza */
static void enter_pairs(Relation *r) {
    int n = read_int("  Size of the set n (1-12): ", 1, MAX);
    rel_init(r, n);
    printf("  Type pairs as 'a b' (meaning a R b). Type 0 to finish.\n");
    char buf[64];
    for (;;) {
        printf("  pair> ");
        read_line(buf, sizeof buf);
        int a, b;
        int got = sscanf(buf, "%d %d", &a, &b);
        if (got >= 1 && a == 0) break;
        if (got != 2 || a < 1 || a > n || b < 1 || b > n) {
            printf("%s  Enter two numbers from 1 to %d, or 0 to finish.%s\n", RED, n, RST);
            continue;
        }
        r->m[a - 1][b - 1] = 1;
    }
}

/* @author Roza */
static void enter_matrix(Relation *r) {
    int n = read_int("  Size of the set n (1-12): ", 1, MAX);
    rel_init(r, n);
    printf("  Enter each row as %d numbers (0 or 1) separated by spaces.\n", n);
    for (int i = 0; i < n; i++) {
        for (;;) {
            printf("  row %2d> ", i + 1);
            char buf[256];
            read_line(buf, sizeof buf);
            int vals[MAX], cnt = 0, ok = 1;
            char *p = buf, *end;
            while (cnt < n) {
                long v = strtol(p, &end, 10);
                if (end == p || (v != 0 && v != 1)) { ok = 0; break; }
                vals[cnt++] = (int)v;
                p = end;
            }
            if (ok && cnt == n) {
                for (int j = 0; j < n; j++) r->m[i][j] = vals[j];
                break;
            }
            printf("%s  Need exactly %d values, each 0 or 1.%s\n", RED, n, RST);
        }
    }
}

/* @author Roza */
static void load_chain(Relation *r) {
    rel_init(r, 4);
    r->m[0][1] = r->m[1][2] = r->m[2][3] = 1;   /* 1->2->3->4 */
}

/* @author Roza */
static void show_relation(const Relation *r) {
    title("CURRENT RELATION");
    printf("  Set A = {1..%d}   |R| = %d\n  R = ", r->n, count_pairs(r));
    print_pairs(r);
    print_matrix(r, "Matrix M_R:", NULL);
}

/* ---------- all closures side by side ---------- */
/* @author Roza */
static void all_closures(const Relation *r) {
    Relation a = reflexive_closure(r);
    Relation b = symmetric_closure(r);
    Relation c = transitive_closure(r, 0, 0);
    title("ALL THREE CLOSURES");
    printf("  R    = "); print_pairs(r);
    printf("  r(R) = "); print_pairs(&a);
    printf("  s(R) = "); print_pairs(&b);
    printf("  t(R) = "); print_pairs(&c);
    printf("\n  Pairs added:  r(R) +%d    s(R) +%d    t(R) +%d\n",
           count_pairs(&a) - count_pairs(r),
           count_pairs(&b) - count_pairs(r),
           count_pairs(&c) - count_pairs(r));
    printf("\n  Which properties does each one have?\n");
    property_table(r);
}

/* @author Roza */
static void run_demo(void) {
    Relation r;
    load_chain(&r);
    title("DEMO : chain 1 -> 2 -> 3 -> 4");
    printf("  R = "); print_pairs(&r);
    print_matrix(&r, "Matrix M_R:", NULL);
    reflexive_report(&r);
    symmetric_report(&r);
    transitive_report(&r, 0);
    all_closures(&r);
    verify_closures(&r, 0);
}

/* @author Roza */
static void banner(const Relation *r) {
    printf("\n+------------------------------------------------------+\n"
           "|        RELATION CLOSURE ENGINE   (CSE 173)           |\n"
           "+------------------------------------------------------+\n");
    printf("  Current relation: n = %d, |R| = %d\n", r->n, count_pairs(r));
    printf("   1) Enter relation as pairs\n"
           "   2) Enter relation as matrix\n"
           "   3) Load example (chain 1->2->3->4)\n"
           "   4) Show current relation\n"
           "   5) Reflexive closure\n"
           "   6) Symmetric closure\n"
           "   7) Transitive closure (Warshall)\n"
           "   8) All three closures + property table\n"
           "   9) Verify the results (self-check)\n"
           "  10) Run the built-in test suite\n"
           "   0) Exit\n");
}

/* @author Roza */
int main(int argc, char *argv[]) {
    int demo = 0, test = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--no-color") == 0) colors_off();
        else if (strcmp(argv[i], "--demo") == 0) demo = 1;
        else if (strcmp(argv[i], "--test") == 0) test = 1;
    }
    if (test) return run_self_tests() ? 1 : 0;
    if (demo) { run_demo(); return 0; }

    Relation r;
    load_chain(&r);   /* start with an example so every option works */

    for (;;) {
        banner(&r);
        int c = read_int("\n  Your choice: ", 0, 10);
        switch (c) {
        case 0:  printf("\n  Goodbye!\n"); return 0;
        case 1:  enter_pairs(&r);  show_relation(&r); break;
        case 2:  enter_matrix(&r); show_relation(&r); break;
        case 3:  load_chain(&r);   show_relation(&r); break;
        case 4:  show_relation(&r); break;
        case 5:  reflexive_report(&r); break;
        case 6:  symmetric_report(&r); break;
        case 7: {
            int s = read_int("  Pause at every step? (1 = yes, 0 = no): ", 0, 1);
            transitive_report(&r, s);
            break; }
        case 8:  all_closures(&r); break;
        case 9:  verify_closures(&r, 0); break;
        default: run_self_tests(); break;
        }
        pause_enter();
    }
}

/* ======================================================================== */
/*  PART 2 : reflexive and symmetric closures    -   by Tilika */
/* ======================================================================== */
/*
 * PART 2 : reflexive and symmetric closures
 * CSE 173 Group 9 - North South University
 * Author : Tilika Biswas (Tilika) - ID 2621946042
 *
 * Reflexive closure : r(R) = R U I       (add (a,a) for every a)
 * Symmetric closure : s(R) = R U R^-1    (for every (a,b) add (b,a))
 */

/* R U I : put a 1 on the whole diagonal */
/* @author Tilika */
Relation reflexive_closure(const Relation *r) {
    Relation c = *r;
    for (int i = 0; i < c.n; i++) c.m[i][i] = 1;
    return c;
}

/* R U R^-1 : M OR transpose(M) */
/* @author Tilika */
Relation symmetric_closure(const Relation *r) {
    Relation c = *r;
    for (int i = 0; i < c.n; i++)
        for (int j = 0; j < c.n; j++)
            if (r->m[i][j]) c.m[j][i] = 1;
    return c;
}

/* @author Tilika */
void reflexive_report(const Relation *r) {
    Relation c = reflexive_closure(r);
    title("REFLEXIVE CLOSURE");
    printf("  Rule:  r(R) = R U I   (add (a,a) for every element a)\n");
    printf("  r(R) = "); print_pairs(&c);
    print_matrix(&c, "Matrix (green = added):", r);
    print_new_pairs(&c, r);
    printf("  |R| = %d   ->   |r(R)| = %d\n", count_pairs(r), count_pairs(&c));
}

/* @author Tilika */
void symmetric_report(const Relation *r) {
    Relation c = symmetric_closure(r);
    title("SYMMETRIC CLOSURE");
    printf("  Rule:  s(R) = R U R^-1   (for every (a,b) add (b,a))\n");
    printf("  s(R) = "); print_pairs(&c);
    print_matrix(&c, "Matrix (green = added):", r);
    print_new_pairs(&c, r);
    printf("  |R| = %d   ->   |s(R)| = %d\n", count_pairs(r), count_pairs(&c));
}

/* ======================================================================== */
/*  PART 3 : transitive closure (Warshall)       -   by Fatima */
/* ======================================================================== */
/*
 * PART 3 : transitive closure (Warshall's algorithm)
 * CSE 173 Group 9 - North South University
 * Author : Fatima Jannat (Fatima) - ID 2613331642
 *
 * Transitive closure : t(R) = R U R^2 U ... U R^n
 * Warshall computes it in one pass, O(n^3):
 *      m[i][j] = m[i][j] OR ( m[i][k] AND m[k][j] )      for k = 1..n
 * After step k, (i,j) is 1 when a path i -> j exists using only the
 * intermediate nodes 1..k.  The loop over k MUST be the outermost loop.
 */

/* trace = print the matrix after each step; stepmode = wait for Enter */
/* @author Fatima */
Relation transitive_closure(const Relation *r, int trace, int stepmode) {
    Relation c = *r;
    for (int k = 0; k < c.n; k++) {
        Relation before = c;
        for (int i = 0; i < c.n; i++)
            for (int j = 0; j < c.n; j++)
                c.m[i][j] = c.m[i][j] || (c.m[i][k] && c.m[k][j]);
        if (trace) {
            char t[96];
            snprintf(t, sizeof t, "Warshall step k = %d  (paths may pass through nodes 1..%d)", k + 1, k + 1);
            print_matrix(&c, t, &before);
            print_new_pairs(&c, &before);
            if (stepmode && k < c.n - 1) pause_enter();
        }
    }
    return c;
}

/* @author Fatima */
void transitive_report(const Relation *r, int stepmode) {
    title("TRANSITIVE CLOSURE (WARSHALL)");
    printf("  Rule:  m[i][j] = m[i][j] OR (m[i][k] AND m[k][j])  for k = 1..%d\n", r->n);
    Relation c = transitive_closure(r, 1, stepmode);
    printf("\n  t(R) = "); print_pairs(&c);
    print_matrix(&c, "Final matrix (green = added overall):", r);
    printf("  |R| = %d   ->   |t(R)| = %d\n", count_pairs(r), count_pairs(&c));
}

/* ======================================================================== */
/*  PART 4 : verification and testing            -   by Mishuli */
/* ======================================================================== */
/*
 * PART 4 : verification and testing
 * CSE 173 Group 9 - North South University
 * Author : Alima Binta Ahamed (Mishuli) - ID 2622652042
 *
 * Owns: the three property tests, the property table, an independent way to
 *       compute the transitive closure (R U R^2 U ... U R^n by matrix powers)
 *       to cross-check Warshall, the self-check and the built-in test suite.
 */

/* ---------- property tests ---------- */
/* @author Mishuli */
int is_reflexive(const Relation *r) {
    for (int i = 0; i < r->n; i++)
        if (!r->m[i][i]) return 0;
    return 1;
}

/* @author Mishuli */
int is_symmetric(const Relation *r) {
    for (int i = 0; i < r->n; i++)
        for (int j = 0; j < r->n; j++)
            if (r->m[i][j] != r->m[j][i]) return 0;
    return 1;
}

/* @author Mishuli */
int is_transitive(const Relation *r) {
    for (int i = 0; i < r->n; i++)
        for (int k = 0; k < r->n; k++)
            if (r->m[i][k])
                for (int j = 0; j < r->n; j++)
                    if (r->m[k][j] && !r->m[i][j]) return 0;
    return 1;
}

/* @author Mishuli */
static void cell(int ok) {
    printf("%s%-11s%s", ok ? GRN : DIM, ok ? "YES" : "no", RST);
}

/* @author Mishuli */
void property_table(const Relation *r) {
    Relation a = reflexive_closure(r);
    Relation b = symmetric_closure(r);
    Relation c = transitive_closure(r, 0, 0);
    const Relation *rows[4] = { r, &a, &b, &c };
    const char *names[4] = { "R", "r(R)", "s(R)", "t(R)" };
    printf("\n  %-8s%-11s%-11s%-11s\n", "", "Reflexive", "Symmetric", "Transitive");
    for (int i = 0; i < 4; i++) {
        printf("  %-8s", names[i]);
        cell(is_reflexive(rows[i]));
        cell(is_symmetric(rows[i]));
        cell(is_transitive(rows[i]));
        printf("\n");
    }
}

/* ---------- independent method: boolean matrix powers ---------- */
/* @author Mishuli */
static Relation compose(const Relation *a, const Relation *b) {
    Relation c;
    rel_init(&c, a->n);
    for (int i = 0; i < a->n; i++)
        for (int k = 0; k < a->n; k++)
            if (a->m[i][k])
                for (int j = 0; j < a->n; j++)
                    if (b->m[k][j]) c.m[i][j] = 1;
    return c;
}

/* t(R) = R U R^2 U ... U R^n */
/* @author Mishuli */
Relation transitive_closure_by_powers(const Relation *r) {
    Relation result = *r, power = *r;
    for (int k = 2; k <= r->n; k++) {
        power = compose(&power, r);
        for (int i = 0; i < r->n; i++)
            for (int j = 0; j < r->n; j++)
                if (power.m[i][j]) result.m[i][j] = 1;
    }
    return result;
}

/* @author Mishuli */
static int equal(const Relation *a, const Relation *b) {
    for (int i = 0; i < a->n; i++)
        for (int j = 0; j < a->n; j++)
            if (a->m[i][j] != b->m[i][j]) return 0;
    return 1;
}

/* every pair of `small` is also in `big` */
/* @author Mishuli */
static int contains(const Relation *big, const Relation *small) {
    for (int i = 0; i < big->n; i++)
        for (int j = 0; j < big->n; j++)
            if (small->m[i][j] && !big->m[i][j]) return 0;
    return 1;
}

/* ---------- self-check ---------- */
/* @author Mishuli */
static int check(int quiet, const char *label, int ok) {
    if (!quiet) printf("  %s%s%s  %s\n", ok ? GRN : RED, ok ? "[PASS]" : "[FAIL]", RST, label);
    return ok ? 0 : 1;
}

/* returns the number of failed checks */
/* @author Mishuli */
int verify_closures(const Relation *r, int quiet) {
    int fails = 0;
    Relation rc = reflexive_closure(r);
    Relation sc = symmetric_closure(r);
    Relation tc = transitive_closure(r, 0, 0);
    Relation tp = transitive_closure_by_powers(r);

    if (!quiet) title("VERIFYING THE CLOSURES");

    fails += check(quiet, "r(R) is reflexive and contains R", is_reflexive(&rc) && contains(&rc, r));
    fails += check(quiet, "s(R) is symmetric and contains R", is_symmetric(&sc) && contains(&sc, r));
    fails += check(quiet, "t(R) is transitive and contains R", is_transitive(&tc) && contains(&tc, r));
    fails += check(quiet, "Warshall result equals R U R^2 U ... U R^n (independent method)", equal(&tc, &tp));

    Relation rr = reflexive_closure(&rc), ss = symmetric_closure(&sc), tt = transitive_closure(&tc, 0, 0);
    fails += check(quiet, "closing a closure changes nothing (r, s and t are idempotent)",
                   equal(&rr, &rc) && equal(&ss, &sc) && equal(&tt, &tc));

    int minimal = 1;   /* only necessary pairs were added */
    for (int i = 0; i < r->n; i++)
        for (int j = 0; j < r->n; j++) {
            if (rc.m[i][j] && !r->m[i][j] && i != j) minimal = 0;
            if (sc.m[i][j] && !r->m[i][j] && !r->m[j][i]) minimal = 0;
        }
    fails += check(quiet, "r(R) and s(R) add only the pairs that were required (smallest closures)", minimal);

    if (!quiet) printf("\n  %s\n", fails ? "Some checks FAILED." : "All checks passed.");
    return fails;
}

/* ---------- built-in test suite ---------- */
typedef struct {
    const char *name;
    int n, np, gen;          /* gen: 0 = listed pairs, 1 = chain i->i+1, 2 = every pair */
    int pairs[12][2];
    int er, es, et;          /* expected |r(R)|, |s(R)|, |t(R)| */
} Case;

/* UPGRADE: many random relations are checked with verify_closures.
 * Warshall and the matrix-power method are two DIFFERENT algorithms,
 * so if they agree on hundreds of random inputs we can trust the code.
 * srand with a fixed seed -> same result every run. */
/* @author Mishuli */
static int random_tests(int rounds) {
    int failed = 0;
    srand(173);
    for (int t = 0; t < rounds; t++) {
        Relation r;
        rel_init(&r, 1 + rand() % MAX);
        int density = 1 + rand() % 40;                 /* 1% .. 40% ones */
        for (int i = 0; i < r.n; i++)
            for (int j = 0; j < r.n; j++)
                r.m[i][j] = (rand() % 100) < density;
        if (verify_closures(&r, 1) != 0) failed++;
    }
    return failed;
}

/* @author Mishuli */
int run_self_tests(void) {
    static const Case cases[] = {
        { "Chain 1->2->3->4",        4, 3, 0, {{1,2},{2,3},{3,4}}, 7, 6, 6 },
        { "Cycle 1->2->3->1",        3, 3, 0, {{1,2},{2,3},{3,1}}, 6, 6, 9 },
        { "Empty relation (n=3)",    3, 0, 0, {{0,0}}, 3, 0, 0 },
        { "Identity (n=3)",          3, 3, 0, {{1,1},{2,2},{3,3}}, 3, 3, 3 },
        { "Full relation (n=3)",     3, 0, 2, {{0,0}}, 9, 9, 9 },
        { "Star 1->2, 1->3, 1->4",   4, 3, 0, {{1,2},{1,3},{1,4}}, 7, 6, 3 },
        { "Two-way link 1<->2, 2->3",3, 3, 0, {{1,2},{2,1},{2,3}}, 6, 4, 6 },
        { "Long chain (n=12)",      12, 0, 1, {{0,0}}, 23, 22, 66 },
        /* new edge cases */
        { "Single element, empty",   1, 0, 0, {{0,0}}, 1, 0, 0 },
        { "Single self-loop",        1, 1, 0, {{1,1}}, 1, 1, 1 },
        { "Two-way pair 1<->2",      2, 2, 0, {{1,2},{2,1}}, 4, 2, 4 },
        { "Loop + edge 1->1, 1->2",  2, 2, 0, {{1,1},{1,2}}, 3, 3, 2 },
    };
    const int rounds = 300;
    int total = (int)(sizeof cases / sizeof cases[0]) + 1, failed = 0;   /* +1 = random test */

    title("BUILT-IN TEST SUITE");
    printf("  %-27s %-9s %-9s %-9s %s\n", "Test", "|r(R)|", "|s(R)|", "|t(R)|", "Result");
    for (int t = 0; t < total - 1; t++) {
        const Case *c = &cases[t];
        Relation r;
        rel_init(&r, c->n);
        if (c->gen == 1) for (int i = 0; i + 1 < c->n; i++) r.m[i][i + 1] = 1;
        else if (c->gen == 2) for (int i = 0; i < c->n; i++) for (int j = 0; j < c->n; j++) r.m[i][j] = 1;
        else for (int p = 0; p < c->np; p++) r.m[c->pairs[p][0] - 1][c->pairs[p][1] - 1] = 1;

        Relation a = reflexive_closure(&r), b = symmetric_closure(&r), d = transitive_closure(&r, 0, 0);
        int ga = count_pairs(&a), gb = count_pairs(&b), gd = count_pairs(&d);
        int ok = ga == c->er && gb == c->es && gd == c->et && verify_closures(&r, 1) == 0;
        if (!ok) failed++;
        printf("  %-27s %3d/%-5d %3d/%-5d %3d/%-5d %s%s%s\n", c->name,
               ga, c->er, gb, c->es, gd, c->et, ok ? GRN : RED, ok ? "PASS" : "FAIL", RST);
    }
    printf("\n  (each cell shows  got/expected )\n");

    int rf = random_tests(rounds);
    if (rf) failed++;
    printf("  %-27s %d random relations, %d failed   %s%s%s\n", "Random cross-check:", rounds, rf,
           rf ? RED : GRN, rf ? "FAIL" : "PASS", RST);

    printf("  %d of %d tests passed.\n", total - failed, total);
    return failed;
}
