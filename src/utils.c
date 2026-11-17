/*
 * Subor:     utils.c
 * Ucel:      citanie volby od hraca a nahodne cisla
 * Vlastnik:  Ondrej
 * Tyzden:    2
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "rescue.h"
#include "utils.h"

/* @TASK ondrej parse_choice: overenie, ci riadok obsahuje cislo v rozsahu */
int parse_choice(const char *text, int min, int max, int *out)
{
    /* @BEGIN */
    char *end;
    long value = strtol(text, &end, 10);

    if (end == text) {
        return 0;                      /* nie je tam ziadne cislo */
    }
    while (isspace((unsigned char)*end)) {
        end++;                         /* medzery a koniec riadku su v poriadku */
    }
    if (*end != '\0') {
        return 0;                      /* za cislom je iny text, napr. "2abc" */
    }
    if (value < min || value > max) {
        return 0;
    }
    *out = (int)value;
    return 1;
    /* @END */
}

/* @TASK ondrej get_user_choice: bezpecne citanie volby cez fgets a strtol */
int get_user_choice(int min, int max)
{
    /* @BEGIN */
    char line[INPUT_BUFFER_SIZE];
    int value;
    int c;

    for (;;) {
        printf("> ");
        fflush(stdout);
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n(koniec vstupu)\n");
            return max;                /* EOF: posledna volba je bezpecna */
        }
        if (strchr(line, '\n') == NULL) {
            /* riadok bol dlhsi ako buffer: zvysok zahodime */
            while ((c = getchar()) != '\n' && c != EOF) {
            }
            line[0] = '\0';            /* prilis dlhy vstup je neplatny */
        }
        if (parse_choice(line, min, max, &value)) {
            return value;
        }
        printf("Neplatna volba, zadaj cislo %d-%d.\n", min, max);
    }
    /* @END */
}

/* @TASK ondrej init_random: nastavenie generatora podla seedu */
void init_random(unsigned int seed)
{
    /* @BEGIN */
    srand(seed);
    /* @END */
}

/* @TASK ondrej rand_range: nahodne cislo v rozsahu min..max */
int rand_range(int min, int max)
{
    /* @BEGIN */
    if (max <= min) {
        return min;
    }
    return min + rand() % (max - min + 1);
    /* @END */
}

/* @TASK ondrej chance: nahodna udalost s pravdepodobnostou v percentach */
int chance(int percent)
{
    /* @BEGIN */
    return rand_range(1, 100) <= percent;
    /* @END */
}

/* @TASK ondrej clamp: obmedzenie hodnoty na interval */
int clamp(int value, int min, int max)
{
    /* @BEGIN */
    if (value < min) {
        return min;
    }
    if (value > max) {
        return max;
    }
    return value;
    /* @END */
}
