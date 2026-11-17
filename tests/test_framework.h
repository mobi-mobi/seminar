/*
 * Subor:     test_framework.h
 * Ucel:      jednoduchy testovaci ramec: CHECK a TEST_SUMMARY
 * Vlastnik:  Matej
 * Tyzden:    2
 */
#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>

/* Pocitadla su iba v testoch, v hre ziadne globalne premenne nie su. */
static int tf_passed = 0;
static int tf_failed = 0;

/* Overi podmienku a vypise OK alebo FAIL s popisom. */
#define CHECK(cond, desc)                                              \
    do {                                                               \
        if (cond) {                                                    \
            tf_passed++;                                               \
            printf("OK   %s\n", desc);                                 \
        } else {                                                       \
            tf_failed++;                                               \
            printf("FAIL %s  (%s:%d)\n", desc, __FILE__, __LINE__);    \
        }                                                              \
    } while (0)

/* Vypise sucet a vrati 1, ak nieco zlyhalo (pouzitie: return TEST_SUMMARY();). */
#define TEST_SUMMARY()                                                 \
    (printf("\nSpolu: %d OK, %d FAIL\n", tf_passed, tf_failed),        \
     tf_failed > 0 ? 1 : 0)

#endif
