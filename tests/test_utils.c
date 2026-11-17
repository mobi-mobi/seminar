/*
 * Subor:     test_utils.c
 * Ucel:      testy citania vstupu a nahodnych cisel
 * Vlastnik:  Matej
 * Tyzden:    2
 */
#include <stdio.h>
#include "test_framework.h"
#include "rescue.h"
#include "utils.h"

static void test_parse_choice(void)
{
    int v = 0;

    CHECK(parse_choice("3\n", 1, 6, &v) && v == 3, "parse_choice: '3' je platna volba");
    CHECK(parse_choice("  4  \n", 1, 6, &v) && v == 4, "parse_choice: medzery okolo cisla nevadia");
    CHECK(!parse_choice("abc\n", 1, 6, &v), "parse_choice: pismena su neplatne");
    CHECK(!parse_choice("\n", 1, 6, &v), "parse_choice: prazdny riadok je neplatny");
    CHECK(!parse_choice("2abc\n", 1, 6, &v), "parse_choice: cislo s textom je neplatne");
    CHECK(!parse_choice("7\n", 1, 6, &v), "parse_choice: cislo nad rozsahom je neplatne");
    CHECK(!parse_choice("0\n", 1, 6, &v), "parse_choice: cislo pod rozsahom je neplatne");
    CHECK(!parse_choice("99999999999999999999\n", 1, 6, &v), "parse_choice: obrovske cislo je neplatne");
}

static void test_get_user_choice(void)
{
    int first, second;

    if (freopen("tests/inputs/vstup_odolnost.txt", "r", stdin) == NULL) {
        CHECK(0, "get_user_choice: subor tests/inputs/vstup_odolnost.txt sa neda otvorit");
        return;
    }
    first = get_user_choice(1, 5);
    second = get_user_choice(1, 5);
    printf("\n");
    CHECK(first == 3, "get_user_choice: preskoci zly vstup a vrati prvu platnu volbu (3)");
    CHECK(second == 5, "get_user_choice: pri konci vstupu (EOF) vrati max");
}

static void test_random(void)
{
    int i, v, ok_range = 1, all_zero = 1, all_hundred = 1;
    int seq_a[10], seq_b[10], same = 1;

    init_random(5);
    for (i = 0; i < 1000; i++) {
        v = rand_range(3, 7);
        if (v < 3 || v > 7) {
            ok_range = 0;
        }
        if (chance(0)) {
            all_zero = 0;
        }
        if (!chance(100)) {
            all_hundred = 0;
        }
    }
    CHECK(ok_range, "rand_range: vysledok je vzdy v rozsahu 3-7");
    CHECK(rand_range(4, 4) == 4, "rand_range: rozsah s jednym cislom");
    CHECK(all_zero, "chance(0) nenastane nikdy");
    CHECK(all_hundred, "chance(100) nastane vzdy");
    init_random(123);
    for (i = 0; i < 10; i++) {
        seq_a[i] = rand_range(0, 1000);
    }
    init_random(123);
    for (i = 0; i < 10; i++) {
        seq_b[i] = rand_range(0, 1000);
        if (seq_a[i] != seq_b[i]) {
            same = 0;
        }
    }
    CHECK(same, "rovnaky seed da rovnaku postupnost cisel");
}

/* @TASK matej test_clamp: testy funkcie clamp (prvy test s CHECK) */
static void test_clamp(void)
{
    /* @BEGIN */
    CHECK(clamp(-5, 0, 100) == 0, "clamp: pod minimom vrati minimum");
    CHECK(clamp(150, 0, 100) == 100, "clamp: nad maximom vrati maximum");
    CHECK(clamp(42, 0, 100) == 42, "clamp: v rozsahu vrati hodnotu");
    /* @END */
}

int main(void)
{
    test_parse_choice();
    test_random();
    test_clamp();
    test_get_user_choice();
    return TEST_SUMMARY();
}
