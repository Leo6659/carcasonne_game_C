#include <stdio.h>
#include <stdlib.h>

#include "model/game_structures.h"

const char* terrain_vers_texte(TypeTerrain t) {
    switch (t) {
        case TERRAIN_VILLE: return "VILLE";
        case TERRAIN_PRE: return "PRE";
        case TERRAIN_ROUTE: return "ROUTE";
        case TERRAIN_BLASON: return "BLASON";
        case TERRAIN_ABBAYE: return "ABBAYE";
        case TERRAIN_VILLAGE: return "VILLAGE";
        default: return "INCONNU";
    }
}

void tuile_afficher_debug(const Tuile* t) {
    if (t == NULL) {
        printf("[Tuile NULL]\n");
        return;
    }

    printf("[Tuile id=%d]\n", t->id);
    printf("  haut   : %s\n", terrain_vers_texte(t->haut));
    printf("  bas    : %s\n", terrain_vers_texte(t->bas));
    printf("  gauche : %s\n", terrain_vers_texte(t->gauche));
    printf("  droite : %s\n", terrain_vers_texte(t->droite));
    printf("  centre : %s\n", terrain_vers_texte(t->centre));
}

void tuile_melanger_tableau(Tuile* tableau_tuiles) {
    for (int i = NB_TUILES_TOTAL - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Tuile tmp = tableau_tuiles[i]; 
        tableau_tuiles[i] = tableau_tuiles[j];
        tableau_tuiles[j] = tmp;
    }
}

void tuile_pivoter_horaire(Tuile* tuile) {
    TypeTerrain tmp = tuile->haut ;

    tuile->haut = tuile->gauche ;
    tuile->gauche = tuile->bas ;
    tuile->bas = tuile->droite ;
    tuile->droite = tmp ;
}