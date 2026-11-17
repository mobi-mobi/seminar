/*
 * Subor:     test_summary.c
 * Ucel:      testy zaverecneho hodnotenia
 * Vlastnik:  Matej
 * Tyzden:    5
 */
#include <string.h>
#include "test_framework.h"
#include "rescue.h"
#include "summary.h"
#include "test_helpers.h"

int main(void)
{
    GameState gs;
    Stats stats = { 0, 0, 0, 3, 12 };

    CHECK(strcmp(result_title(RESULT_SUCCESS), "USPECH") == 0, "nazov vysledku: uspech");
    CHECK(strcmp(result_title(RESULT_ABORTED), "PRERUSENIE") == 0, "nazov vysledku: prerusenie");
    CHECK(strcmp(result_title(RESULT_STUCK), "NEUSPECH") == 0, "nazov vysledku: neuspech");
    CHECK(rescued_percent(&stats) == 25, "3 z 12 zachranenych je 25 %");
    stats.total_survivors = 0;
    CHECK(rescued_percent(&stats) == 0, "bez prezivsich na mape 0 % (ziadne delenie nulou)");

    setup_test_game(&gs);
    gs.result = RESULT_NO_FUEL;
    gs.current = 2;                          /* Dedina je nebezpecna */
    CHECK(strstr(result_reason(&gs), "nebezpecnej zony") != NULL,
          "doslo palivo v nebezpecnej zone ma osobitnu hlasku");
    gs.current = 1;
    CHECK(strstr(result_reason(&gs), "nebezpecnej") == NULL, "mimo nebezpecnej zony obycajna hlaska");
    gs.result = RESULT_EXHAUSTED;
    CHECK(strstr(result_reason(&gs), "vycerpany") != NULL, "dovod: vycerpany tim");
    return TEST_SUMMARY();
}
