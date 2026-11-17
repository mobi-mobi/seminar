/*
 * Subor:     menu.c
 * Ucel:      vypis menu a nacitanie volby hraca
 * Vlastnik:  Ondrej
 * Tyzden:    3
 */
#include <stdio.h>
#include "rescue.h"
#include "utils.h"
#include "menu.h"

/* @TASK ondrej print_main_menu: vypis hlavneho menu */
void print_main_menu(void)
{
    /* @BEGIN */
    printf("\nCo urobite?\n");
    printf("  1 - ist na sever\n");
    printf("  2 - ist na juh\n");
    printf("  3 - ist na vychod\n");
    printf("  4 - ist na zapad\n");
    printf("  5 - opravit vozidlo\n");
    printf("  6 - prerusit vypravu\n");
    /* @END */
}

/* @TASK ondrej menu_main: vypis menu a nacitanie volby 1-6 */
int menu_main(void)
{
    /* @BEGIN */
    print_main_menu();
    return get_user_choice(MENU_NORTH, MENU_ABORT);
    /* @END */
}

/* @TASK ondrej menu_blocked: menu pri zablokovanej ceste */
int menu_blocked(void)
{
    /* @BEGIN */
    printf("Cesta pred vami je zablokovana.\n");
    printf("  1 - pokusit sa prekazku odstranit (%d kroky, -%d %% sil, sanca %d %%)\n",
           CLEAR_STEPS, CLEAR_STRENGTH, CLEAR_CHANCE);
    printf("  2 - vratit sa do menu\n");
    return get_user_choice(BLOCKED_CLEAR, BLOCKED_BACK);
    /* @END */
}
