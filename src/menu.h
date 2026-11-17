/*
 * Subor:     menu.h
 * Ucel:      vypis menu a nacitanie volby hraca
 * Vlastnik:  Ondrej
 * Tyzden:    3
 */
#ifndef MENU_H
#define MENU_H

#define MENU_NORTH   1
#define MENU_SOUTH   2
#define MENU_EAST    3
#define MENU_WEST    4
#define MENU_REPAIR  5
#define MENU_ABORT   6

#define BLOCKED_CLEAR 1
#define BLOCKED_BACK  2

/* Vypise hlavne menu. */
void print_main_menu(void);

/* Vypise hlavne menu a vrati volbu 1-6. */
int menu_main(void);

/* Cesta je zablokovana: 1 = pokusit sa odstranit prekazku, 2 = spat do menu. */
int menu_blocked(void);

#endif
