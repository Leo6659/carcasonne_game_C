#ifndef VERIF_TUILES_H
#define VERIF_TUILES_H

#include "game_structures.h"

int voisin_NULL(Tuile* current[143][143], int x, int y);
int verif_haut(Tuile* current[143][143], int x, int y);
int verif_bas(Tuile* current[143][143], int x, int y);
int verif_gauche(Tuile* current[143][143], int x, int y);
int verif_droite(Tuile* current[143][143], int x, int y);
int adjacent_correspondant(Tuile* current[143][143], int x, int y);

#endif // VERIF_TUILES_H