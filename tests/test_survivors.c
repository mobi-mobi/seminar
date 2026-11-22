/*
 * Subor:     test_survivors.c
 * Ucel:      testy zachrany prezivsich
 * Vlastnik:  Matej
 * Tyzden:    5
 */
#include "test.h"
#include "survivors.h"

int main(void)
{
    GameState gs;

    setup_test_game(&gs);
    gs.current = 1;                         /* Les: 3 ludia, 1 zraneny */
    set_input("1\n");
    handle_survivors(&gs);
    CHECK(gs.rescued == 3 && gs.team.medkit == 13 && gs.locations[1].survivors == 0 && gs.steps == 1,
          "Scenar 4: pomoc - zachrania sa 3, zdravotnicky material -2, 1 krok");

    setup_test_game(&gs);
    gs.current = 1;
    set_input("2\n");
    handle_survivors(&gs);
    CHECK(gs.rescued == 0 && gs.locations[1].survivors == 3 && gs.team.medkit == 15,
          "Scenar 5: pokracovat dalej - nikto sa nezapocita, ludia zostanu");

    setup_test_game(&gs);
    gs.current = 2;                         /* Dedina: 2 zraneni */
    gs.team.medkit = 3;
    set_input("1\n");
    handle_survivors(&gs);
    CHECK(gs.rescued == 1 && gs.team.medkit == 1 && gs.locations[2].survivors == 1
          && gs.locations[2].injured == 1, "material staci iba na 1 zraneneho, druhy zostava");
    gs.team.medkit = 0;
    set_input("1\n");
    handle_survivors(&gs);
    CHECK(gs.rescued == 1 && gs.steps == 1, "bez materialu sa zraneny nezachrani a nie je to krok");
    return TEST_SUMMARY();
}
