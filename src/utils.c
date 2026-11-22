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
#include "utils.h"

/* @TASK ondrej 2 get_user_choice: bezpecne citanie volby cez fgets a strtol */
int get_user_choice(int min, int max)
{
    /* @BEGIN */
    char line[64];
    char *end;
    long value;

    for (;;) {
        printf("> ");
        fflush(stdout);
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n(koniec vstupu)\n");
            return max;                    /* posledna volba je vzdy bezpecna */
        }
        if (strchr(line, '\n') == NULL) {  /* prilis dlhy riadok: zvysok zahodime */
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }
            line[0] = '\0';
        }
        value = strtol(line, &end, 10);
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (end != line && *end == '\0' && value >= min && value <= max) {
            return (int)value;
        }
        printf("Neplatna volba, zadaj cislo %d-%d.\n", min, max);
    }
    /* @END */
}

/* @TASK ondrej 2 init_random: nastavenie generatora podla seedu */
void init_random(unsigned int seed)
{
    /* @BEGIN */
    srand(seed);
    /* @END */
}

/* @TASK ondrej 2 rand_range: nahodne cislo v rozsahu min..max */
int rand_range(int min, int max)
{
    /* @BEGIN */
    if (max <= min) {
        return min;
    }
    return min + rand() % (max - min + 1);
    /* @END */
}

/* @TASK ondrej 2 chance: nahodna udalost s pravdepodobnostou v percentach */
int chance(int percent)
{
    /* @BEGIN */
    return rand_range(1, 100) <= percent;
    /* @END */
}

/* @TASK ondrej 2 clamp: obmedzenie hodnoty na interval */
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
