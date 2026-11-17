/*
 * Subor:     utils.h
 * Ucel:      citanie volby od hraca a nahodne cisla
 * Vlastnik:  Ondrej
 * Tyzden:    2
 */
#ifndef UTILS_H
#define UTILS_H

/* Nacita cele cislo v rozsahu min..max. Pri zlom vstupe sa pyta znova.
 * Pri konci vstupu (EOF) vrati max, posledna volba menu je vzdy bezpecna. */
int get_user_choice(int min, int max);

/* Skontroluje text jedneho riadku. Ak je v nom cislo v rozsahu, zapise ho
 * do *out a vrati 1, inak vrati 0. */
int parse_choice(const char *text, int min, int max, int *out);

/* Nastavi generator nahodnych cisel podla seedu. */
void init_random(unsigned int seed);

/* Nahodne cele cislo od min po max (vratane oboch). */
int rand_range(int min, int max);

/* Vrati 1 s pravdepodobnostou percent %, inak 0. */
int chance(int percent);

/* Obmedzi hodnotu na interval min..max. */
int clamp(int value, int min, int max);

#endif
