#ifndef TUILE_PARSEUR_H
#define TUILE_PARSEUR_H

#include "model/game_structures.h"

// Convertit une chaîne de caractères (ex: "ville") en TypeTerrain
TypeTerrain parser_convertir_texte_vers_terrain(const char* texte);

// Charge les 72 tuiles depuis le fichier CSV vers le tableau alloué
void parser_charger_tuiles_csv(const char* nom_fichier, Tuile* pile_tuiles);
int attribuer_id_a_tuile(Tuile tuile);

#endif // TUILE_PARSEUR_H