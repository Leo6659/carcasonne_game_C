#ifndef TUILE_OPERATIONS_H
#define TUILE_OPERATIONS_H

#include "model/game_structures.h"

// Mélange aléatoirement le tableau de tuiles (Fisher-Yates)
void tuile_melanger_tableau(Tuile* tableau_tuiles) ;

// Fait pivoter une tuile de 90 degrés dans le sens des aiguilles d'une montre
void tuile_pivoter_horaire(Tuile* tuile) ;

// Convertit un TypeTerrain en texte lisible
const char* terrain_vers_texte(TypeTerrain t);

// Affiche une tuile sur stdout (debug)
void tuile_afficher_debug(const Tuile* t);

#endif // TUILE_OPERATIONS_H