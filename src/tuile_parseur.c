// tuile_parser.c
#include <stdio.h>
#include <string.h>
#include "game_structures.h"

TypeTerrain parser_convertir_texte_vers_terrain(const char* texte) {
    if (strcmp(texte, "village") == 0) return TERRAIN_VILLAGE;
    if (strcmp(texte, "ville") == 0) return TERRAIN_VILLE;
    if (strcmp(texte, "pre") == 0) return TERRAIN_PRE;
    if (strcmp(texte, "route") == 0) return TERRAIN_ROUTE;
    if (strcmp(texte, "blason") == 0) return TERRAIN_BLASON;
    if (strcmp(texte, "abbaye") == 0) return TERRAIN_ABBAYE;
    return TERRAIN_INCONNU;
}

void parser_charger_tuiles_csv(const char* nom_fichier, Tuile* tableau_tuiles) {
    char tmp[16];
    FILE* fic = fopen(nom_fichier, "r");
    if (fic == NULL) return; 

    for (int i = 0; i < NB_TUILES_TOTAL; i++) {
        tableau_tuiles[i].id = i;
        
        fscanf(fic, "%15[^,\n]%*[, \n]", tmp);
        tableau_tuiles[i].haut = parser_convertir_texte_vers_terrain(tmp);
        
        fscanf(fic, "%15[^,\n]%*[, \n]", tmp);
        tableau_tuiles[i].bas = parser_convertir_texte_vers_terrain(tmp);
        
        fscanf(fic, "%15[^,\n]%*[, \n]", tmp);
        tableau_tuiles[i].gauche = parser_convertir_texte_vers_terrain(tmp);
        
        fscanf(fic, "%15[^,\n]%*[, \n]", tmp);
        tableau_tuiles[i].droite = parser_convertir_texte_vers_terrain(tmp);
        
        fscanf(fic, "%15[^,\n]%*[, \n]", tmp);
        tableau_tuiles[i].centre = parser_convertir_texte_vers_terrain(tmp);
    }
    fclose(fic);
}