/*
 * Subor:     test.h
 * Ucel:      testovaci ramec (CHECK, TEST_SUMMARY) a pomocne funkcie pre testy
 * Vlastnik:  Matej
 * Tyzden:    2
 */
#ifndef TEST_H
#define TEST_H

#include <stdio.h>
#include "rescue.h"

/* Pocitadla su iba v testoch, v hre ziadne globalne premenne nie su. */
static int tests_ok = 0;
static int tests_failed = 0;

/* Overi podmienku a vypise OK alebo FAIL s popisom a riadkom. */
#define CHECK(cond, desc)                                              \
    do {                                                               \
        if (cond) {                                                    \
            tests_ok++;                                                \
            printf("OK   %s\n", desc);                                 \
        } else {                                                       \
            tests_failed++;                                            \
            printf("FAIL %s  (%s:%d)\n", desc, __FILE__, __LINE__);    \
        }                                                              \
    } while (0)

/* Vypise sucet, vrati 1 pri chybe. Pouzitie: return TEST_SUMMARY(); */
#define TEST_SUMMARY() \
    (printf("\nSpolu: %d OK, %d FAIL\n", tests_ok, tests_failed), tests_failed > 0)

/*
 * Pevna testovacia mapa (bez nahody):
 *
 *            [3] Vrch (hory, poskodena, poziar)
 *             |
 *            [1] Les (les, bezpecna): 3 ludia, 1 zraneny
 *             |
 *  [4] ---- [0] Zakladna ---- [2] Dedina (dedina, nebezpecna): 2 ludia, obaja zraneni
 *  Rieka (rieka, bezpecna)
 */
void setup_test_game(GameState *gs);

/* Pripravi vstup hraca, napr. set_input("1\n"): funkcie potom citaju tento text. */
void set_input(const char *text);

#endif
