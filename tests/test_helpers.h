/*
 * Subor:     test_helpers.h
 * Ucel:      pomocne funkcie pre testy: pevna mapa, spustenie hry, citanie vystupu
 * Vlastnik:  Matej
 * Tyzden:    3
 */
#ifndef TEST_HELPERS_H
#define TEST_HELPERS_H

#include "rescue.h"

/*
 * Pevna testovacia mapa (nezavisi od nahody):
 *
 *            [3] Vrch (hory, poskodena, poziar)
 *             |
 *            [1] Les (les, bezpecna)  3 ludia, 1 zraneny
 *             |
 *   [4] --- [0] Zakladna --- [2] Dedina (dedina, nebezpecna) 2 ludia, 2 zraneni
 *  Rieka
 *  (rieka, bezpecna, zosuv)
 */
void setup_test_game(GameState *gs);

/* Spusti hru so seedom a vstupom zo suboru, vystup zapise do out_file.
 * Vrati navratovy kod system(). Spusta sa z korena projektu. */
int run_game_with_input(unsigned int seed, const char *input_file, const char *out_file);

/* Vrati 1, ak niektory riadok suboru obsahuje text. */
int file_contains(const char *path, const char *text);

/* Vrati 1, ak su dva subory rovnake. */
int files_equal(const char *path_a, const char *path_b);

#endif
