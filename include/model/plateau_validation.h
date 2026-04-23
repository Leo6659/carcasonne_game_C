#ifndef MODEL_PLATEAU_VALIDATION_H
#define MODEL_PLATEAU_VALIDATION_H

#include "model/game_structures.h"
#include "model/plateau.h"

int plateau_placement_autorise(const Plateau* p, const Tuile* t,
                               int x, int y, int est_premiere_tuile);

#endif // MODEL_PLATEAU_VALIDATION_H
