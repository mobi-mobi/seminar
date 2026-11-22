/*
 * Subor:     test_utils.c
 * Ucel:      testy citania vstupu a nahodnych cisel
 * Vlastnik:  Matej
 * Tyzden:    2
 */
#include "test.h"
#include "utils.h"

static void test_input(void)
{
    int first, second;

    /* pismena, prazdny riadok, obrovske cislo, cislo s textom, mimo rozsahu, dlhy riadok */
    set_input("abc\n\n99999999999999999999\n2abc\n7\n"
              "111111111111111111111111111111111111111111111111111111111111111111111111\n 3 \n");
    first = get_user_choice(1, 5);
    second = get_user_choice(1, 5);
    printf("\n");
    CHECK(first == 3, "Scenar 11: zly vstup sa preskoci, vrati sa prva platna volba (3)");
    CHECK(second == 5, "koniec vstupu (EOF) vrati max, posledna volba je bezpecna");
}

static void test_random(void)
{
    int i, v, in_range = 1, never = 1, always = 1, same = 1, a[10];

    init_random(5);
    for (i = 0; i < 1000; i++) {
        v = rand_range(3, 7);
        in_range = in_range && v >= 3 && v <= 7;
        never = never && !chance(0);
        always = always && chance(100);
    }
    CHECK(in_range, "rand_range(3, 7) vracia iba 3 az 7");
    CHECK(never && always, "chance(0) nenastane nikdy, chance(100) vzdy");
    init_random(123);
    for (i = 0; i < 10; i++) {
        a[i] = rand_range(0, 1000);
    }
    init_random(123);
    for (i = 0; i < 10; i++) {
        same = same && a[i] == rand_range(0, 1000);
    }
    CHECK(same, "Scenar 9: rovnaky seed da rovnaku postupnost cisel");
}

/* @TASK matej 2 test_clamp: prvy test s CHECK, funkcia clamp */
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
    test_random();
    test_clamp();
    test_input();
    return TEST_SUMMARY();
}
