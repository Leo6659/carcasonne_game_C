#ifndef TUILE_VALIDATION_H
#define TUILE_VALIDATION_H

#include "model/game_structures.h"

// Règle spécifique : vérifie si deux terrains peuvent se toucher (gère l'exception Ville/Blason)
int terrains_sont_compatibles(TypeTerrain t1, TypeTerrain t2);

// Vérifie si la position (x, y) est complètement isolée (4 cases adjacentes vides)
int validation_tuile_est_isolee(Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE], int x, int y);

// Vérifications individuelles par direction (retourne 1 si valide ou vide)
int validation_bord_haut(Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE], int x, int y);
int validation_bord_bas(Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE], int x, int y);
int validation_bord_gauche(Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE], int x, int y);
int validation_bord_droite(Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE], int x, int y);

// Fonction principale : retourne 1 si la tuile peut être posée légalement aux coordonnées x, y
int validation_placement_autorise(
    Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE],
    const Tuile* tuile_a_poser,
    int x,
    int y,
    int est_premiere_tuile
);

#endif // TUILE_VALIDATION_H