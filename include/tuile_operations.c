#include <stdlib.h>
#include "game_structures.h"

void tuile_melanger_tableau(Tuile* tableau_tuiles) {
    for (int i = NB_TUILES_TOTAL - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Tuile tmp = tableau_tuiles[i]; 
        tableau_tuiles[i] = tableau_tuiles[j];
        tableau_tuiles[j] = tmp;
    }
}

void tuile_pivoter_horaire(Tuile* tuile) {
    TypeTerrain tmp = tuile->bas;
    tuile->bas = tuile->droite;
    tuile->droite = tuile->haut;
    tuile->haut = tuile->gauche;
    tuile->gauche = tmp;
}