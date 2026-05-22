#include <stddef.h>
#include "game_structures.h"
#include <stdio.h>

// Règle du jeu : Une ville et un blason peuvent se connecter
int terrains_sont_compatibles(TypeTerrain t1, TypeTerrain t2) {
    if (t1 == t2) return 1;
    if ((t1 == TERRAIN_VILLE && t2 == TERRAIN_BLASON) ||
        (t1 == TERRAIN_BLASON && t2 == TERRAIN_VILLE)) return 1 ;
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
    if (y - 1 < 0 || grille[y - 1][x] == NULL) return 1 ;
    return terrains_sont_compatibles(
        tuile->cotes[HAUT],
        grille[y - 1][x]->cotes[BAS]
    );
}

int validation_bord_bas(Tuile*** grille, Tuile* tuile, int x, int y) {
    if (y + 1 >= TAILLE_GRILLE || grille[y + 1][x] == NULL) return 1 ;
    return terrains_sont_compatibles(
        tuile->cotes[BAS],
        grille[y + 1][x]->cotes[HAUT]
    ) ;
}

int validation_bord_gauche(Tuile*** grille, Tuile* tuile, int x, int y) {
    if (x - 1 < 0 || grille[y][x-1] == NULL) return 1 ;
    return terrains_sont_compatibles(
        tuile->cotes[GAUCHE],
        grille[y][x-1]->cotes[DROITE]
    ) ;
}

int validation_bord_droite(Tuile*** grille, Tuile* tuile, int x, int y) {
    if (x + 1 >= TAILLE_GRILLE || grille[y][x+1] == NULL) return 1 ;
    return terrains_sont_compatibles(
        tuile->cotes[DROITE],
        grille[y][x+1]->cotes[GAUCHE]
    ) ;
}

int validation_placement_autorise(Tuile*** grille, Tuile* tuile, int x, int y) {
    if (validation_tuile_est_isolee(grille, x, y)) return 0 ;

    return grille[y][x] == NULL &&
           validation_bord_haut(grille, tuile, x, y) &&
           validation_bord_bas(grille, tuile, x, y) &&
           validation_bord_gauche(grille, tuile, x, y) &&
           validation_bord_droite(grille, tuile, x, y) ;
}

int compteur_voisin(Tuile*** grille, int x, int y) {
    int cpt = 0;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            int voisin_x = x + dx;
            int voisin_y = y + dy;
            if (voisin_x >= 0 && voisin_x < TAILLE_GRILLE && voisin_y >= 0 && voisin_y < TAILLE_GRILLE) {
                if (grille[voisin_y][voisin_x] != NULL) {
                    cpt++;
                }
            }
        }
    }

    return cpt;
}

bool posable(Tuile* tuile , Tuile*** grille){
    for(int y = 0 ; y < TAILLE_GRILLE ; y++){
        for(int x = 0 ; x < TAILLE_GRILLE ; x++){
            if(validation_placement_autorise(grille,tuile,x,y) == 1) return 1 ;
        }
    }
    return 0 ;
}