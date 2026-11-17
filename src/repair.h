/*
 * Subor:     repair.h
 * Ucel:      oprava vozidla
 * Vlastnik:  Matej
 * Tyzden:    4
 */
#ifndef REPAIR_H
#define REPAIR_H

#include "rescue.h"

/* Oprava stoji 3 opravarenskeho materialu a vrati 20 % stavu (najviac 100 %).
 * Pokazene vozidlo sa podari opravit so sancou 75 %, material sa minie aj pri
 * neuspechu. Kazdy pokus, pri ktorom sa minul material, je jeden krok. */
RepairResult repair_vehicle(GameState *gs);

/* Vypise vysledok opravy. */
void print_repair_result(const GameState *gs, RepairResult result);

#endif
