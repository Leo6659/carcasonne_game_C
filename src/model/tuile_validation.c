#include <stddef.h>
#include "model/game_structures.h"

// Règle du jeu : Une ville et un blason peuvent se connecter
int terrains_sont_compatibles(TypeTerrain t1, TypeTerrain t2) {
    if (t1 == t2) return 1;
    if ((t1 == TERRAIN_VILLE && t2 == TERRAIN_BLASON) || 
        (t1 == TERRAIN_BLASON && t2 == TERRAIN_VILLE)) return 1;
    return 0;
}

int validation_tuile_est_isolee(Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE], int x, int y) {
    int haut_vide = (y + 1 >= TAILLE_GRILLE || grille[x][y+1] == NULL);
    int bas_vide = (y - 1 < 0 || grille[x][y-1] == NULL);
    int droite_vide = (x + 1 >= TAILLE_GRILLE || grille[x+1][y] == NULL);
    int gauche_vide = (x - 1 < 0 || grille[x-1][y] == NULL);
    return haut_vide && bas_vide && droite_vide && gauche_vide;
}

int validation_bord_haut(Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE], int x, int y) {
    if (y + 1 >= TAILLE_GRILLE || grille[x][y+1] == NULL) return 1;
    return terrains_sont_compatibles(grille[x][y]->haut, grille[x][y+1]->bas);
}

int validation_bord_bas(Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE], int x, int y) {
    if (y - 1 < 0 || grille[x][y-1] == NULL) return 1;
    return terrains_sont_compatibles(grille[x][y]->bas, grille[x][y-1]->haut);
}

int validation_bord_gauche(Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE], int x, int y) {
    if (x - 1 < 0 || grille[x-1][y] == NULL) return 1;
    return terrains_sont_compatibles(grille[x][y]->gauche, grille[x-1][y]->droite);
}

int validation_bord_droite(Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE], int x, int y) {
    if (x + 1 >= TAILLE_GRILLE || grille[x+1][y] == NULL) return 1;
    return terrains_sont_compatibles(grille[x][y]->droite, grille[x+1][y]->gauche);
}

int validation_placement_autorise(
    Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE],
    const Tuile* tuile_a_poser,
    int x,
    int y,
    int est_premiere_tuile
) {
    if (tuile_a_poser == NULL) return 0;
    if (x < 0 || x >= TAILLE_GRILLE || y < 0 || y >= TAILLE_GRILLE) return 0;

    // La case de pose doit être vide
    if (grille[x][y] != NULL) return 0;

    // Première tuile : autorisée même sans voisin
    if (est_premiere_tuile == 1) return 1;

    // On place temporairement la tuile pour réutiliser les validations de bords existantes
    grille[x][y] = (Tuile*)tuile_a_poser;

    int ok = 1;
    if (validation_tuile_est_isolee(grille, x, y)) {
        ok = 0;
    } else {
        ok = validation_bord_haut(grille, x, y) &&
             validation_bord_bas(grille, x, y) &&
             validation_bord_gauche(grille, x, y) &&
             validation_bord_droite(grille, x, y);
    }

    grille[x][y] = NULL;
    return ok;
}