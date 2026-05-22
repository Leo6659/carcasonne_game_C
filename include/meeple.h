#ifndef MEEPLE
#define MEEPLE
#include "game_structures.h"
#include "raylib.h"

// Init un meeple (utile uniquement pour le graphique)
Meeple InitMeeple(Vector2 localisation , char position_interne, int id_joueur, Zone* zone) ;

// Init un tableau de 35 (5*7) meeples
Meeple** InitTabloMeeple() ;

// Libère les meeple alloués
void FreeMeeples(Meeple** tab) ;

#endif