#include <stdlib.h>

#include "game_structures.h"
#include "tuile_operations.h"
#include "zone.h"

void tuile_melanger_tableau(Tuile* tableau_tuiles) {
    for (int i = NB_TUILES_TOTAL -1; i > 0; i--) {
        int j = 0 ;
        while (j == 0) // empêche la tuile de départ de bouger
            j = rand() % (i + 1) ;
        Tuile tmp = tableau_tuiles[i] ;
        tableau_tuiles[i] = tableau_tuiles[j] ;
        tableau_tuiles[j] = tmp ;
    }
}

void tuile_pivoter_horaire(Tuile* tuile) {
    TypeTerrain tmp = tuile->cotes[HAUT] ;

    tuile->cotes[HAUT] = tuile->cotes[GAUCHE] ;
    tuile->cotes[GAUCHE] = tuile->cotes[BAS] ;
    tuile->cotes[BAS] = tuile->cotes[DROITE] ;
    tuile->cotes[DROITE] = tmp ;

    tuile->rota = (tuile->rota+90)%360 ;
}

Tuile* piocher_tuile(Tuile* pile, int tour){
    Tuile* tmp = pile + tour ;
    return tmp ; // Retourne la tuile piochée
}


void desallouer_tuile(Tuile* tuile, Plateau* plateau) {
    if (!tuile) return;
    desallouer_zones_tuile(tuile, plateau);
}