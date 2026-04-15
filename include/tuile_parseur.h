#ifndef TUILE_PARSEUR_H
#define TUILE_PARSEUR_H

#include "game_structures.h"

// Convertit une chaîne de caractères (ex: "ville") en TypeTerrain
TypeTerrain parser_convertir_texte_vers_terrain(const char* texte) ;

// Charge les 72 tuiles depuis le fichier CSV vers le tableau alloué
void parser_charger_tuiles_csv(const char* nom_fichier, Tuile* pile_tuiles) ;

// vérifie si 2 tuiles ont identiques ou non
int tuiles_identiques(Tuile t1, Tuile t2) ;

#endif // TUILE_PARSEUR_H