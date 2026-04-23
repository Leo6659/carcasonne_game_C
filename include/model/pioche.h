#ifndef MODEL_PIOCHE_H
#define MODEL_PIOCHE_H

#include "model/game_structures.h"

typedef struct {
    Tuile tuiles[NB_TUILES_TOTAL];
    int index_sommet;
} Pioche;

Pioche* init_pioche(const char* chemin_csv);
Tuile* piocher_tuile(Pioche* p);
int pioche_est_vide(const Pioche* p);
int pioche_nb_restantes(const Pioche* p);
void detruire_pioche(Pioche** p);

#endif // MODEL_PIOCHE_H
