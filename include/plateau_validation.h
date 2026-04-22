#ifndef PLATEAU_VALIDATION_H
#define PLATEAU_VALIDATION_H

#include "model/game_structures.h"
#include "plateau.h"

int plateau_placement_autorise(const Plateau* p, const Tuile* t,
                               int x, int y, int est_premiere_tuile);

#endif // PLATEAU_VALIDATION_H
