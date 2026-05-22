#ifndef TUILE_OPERATIONS_H
#define TUILE_OPERATIONS_H

#include "game_structures.h"

// Mélange aléatoirement le tableau de tuiles (Fisher-Yates)
void tuile_melanger_tableau(Tuile* tableau_tuiles) ;

// Fait pivoter une tuile de 90 degrés dans le sens des aiguilles d'une montre
void tuile_pivoter_horaire(Tuile* tuile) ;

//Pioche 1 Tuile et retourne son addresse
Tuile* piocher_tuile(Tuile* pile, int tour) ;

// Initalise le plateau
Plateau* init_plateau() ;

// Free le plateau
void desallouer_plateau(Plateau** plateau_jeu) ;

void desallouer_tuile(Tuile* tuile, Plateau* plateau);

#endif // TUILE_OPERATIONS_H