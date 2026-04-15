#include <stddef.h>
#include "game_structures.h"
#include <stdio.h>
// Règle du jeu : Une ville et un blason peuvent se connecter
int terrains_sont_compatibles(TypeTerrain t1, TypeTerrain t2) {
    if (t1 == t2) return 1;
    if ((t1 == TERRAIN_VILLE && t2 == TERRAIN_BLASON) || 
        (t1 == TERRAIN_BLASON && t2 == TERRAIN_VILLE)) return 1;
    return 0 ;
}

int validation_tuile_est_isolee(Tuile*** grille, int x, int y) {
    int haut_vide   = (y + 1 >= TAILLE_GRILLE || grille[y+1][x] == NULL) ;
    int bas_vide    = (y - 1 < 0              || grille[y-1][x] == NULL) ;
    int droite_vide = (x + 1 >= TAILLE_GRILLE || grille[y][x+1] == NULL) ;
    int gauche_vide = (x - 1 < 0              || grille[y][x-1] == NULL) ;
    return haut_vide && bas_vide && droite_vide && gauche_vide ;
}

int validation_bord_haut(Tuile*** grille, Tuile* tuile, int x, int y) {
    if (y - 1 < 0 || grille[y - 1][x] == NULL) return 1;
    return terrains_sont_compatibles(
        tuile->haut,
        grille[y - 1][x]->bas
    );
}

int validation_bord_bas(Tuile*** grille, Tuile* tuile, int x, int y) {
    if (y + 1 >= TAILLE_GRILLE || grille[y + 1][x] == NULL) return 1;
    return terrains_sont_compatibles(
        tuile->bas,
        grille[y + 1][x]->haut
    );
}

int validation_bord_gauche(Tuile*** grille, Tuile* tuile, int x, int y) {
    if (x - 1 < 0 || grille[y][x-1] == NULL) return 1 ;
    return terrains_sont_compatibles(tuile->gauche, grille[y][x-1]->droite) ;
}

int validation_bord_droite(Tuile*** grille, Tuile* tuile, int x, int y) {
    if (x + 1 >= TAILLE_GRILLE || grille[y][x+1] == NULL) return 1 ;
    return terrains_sont_compatibles(tuile->droite, grille[y][x+1]->gauche) ;
}

int validation_placement_autorise(Tuile*** grille, Tuile* tuile, int x, int y) {
    if (validation_tuile_est_isolee(grille, x, y)) return 0 ;

    printf("CHECK [%d,%d] tile H=%d B=%d vs neighbor\n",
       x, y,
       tuile->haut,
       grille[y-1][x] ? grille[y-1][x]->bas : -1);

    return validation_bord_haut(grille, tuile, x, y) &&
           validation_bord_bas(grille, tuile, x, y) &&
           validation_bord_gauche(grille, tuile, x, y) &&
           validation_bord_droite(grille, tuile, x, y) ;
}
