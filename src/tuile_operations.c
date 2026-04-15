#include <stdlib.h>

#include "game_structures.h"
#include "tuile_operations.h"

void tuile_melanger_tableau(Tuile* tableau_tuiles) {
    for (int i = NB_TUILES_TOTAL -1; i > 0; i--) { // la 1ère tuile est celle de départ : elle doit rester au-dessus du paquet()
        int j = 0 ;
        while (j == 0) // empêche la tuile de départ de bouger
            j = rand() % (i + 1) ;
        Tuile tmp = tableau_tuiles[i] ; 
        tableau_tuiles[i] = tableau_tuiles[j] ;
        tableau_tuiles[j] = tmp ;
    }
}

void tuile_pivoter_horaire(Tuile* tuile) {
    TypeTerrain tmp = tuile->haut ;

    tuile->haut = tuile->gauche ;
    tuile->gauche = tuile->bas ;
    tuile->bas = tuile->droite ;
    tuile->droite = tmp ;

    tuile->rota = (tuile->rota+90)%360 ;
}

Tuile* piocher_tuile(Tuile* pile, int tour){
    Tuile* tmp = pile + tour ;
    return tmp ; // Retourne la tuile piochée
}