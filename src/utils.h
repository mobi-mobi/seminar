/*
 * Subor:     utils.h
 * Ucel:      citanie volby od hraca a nahodne cisla
 * Vlastnik:  Ondrej
 * Tyzden:    2
 */
#ifndef UTILS_H
#define UTILS_H

/* Nacita cislo min..max. Pri zlom vstupe sa pyta znova, pri konci vstupu vrati max. */
int get_user_choice(int min, int max);

void init_random(unsigned int seed);

/* Nahodne cislo od min po max (vratane). */
int rand_range(int min, int max);

/* Vrati 1 s pravdepodobnostou percent %. */
int chance(int percent);

/* Obmedzi hodnotu na interval min..max. */
int clamp(int value, int min, int max);

#endif
