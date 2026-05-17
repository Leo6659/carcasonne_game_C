#include <stdio.h>
#include <string.h>
#include "game_structures.h"
#include "tuile_parseur.h"

int tuiles_identiques(Tuile t1, Tuile t2){
    return (t1.cotes[BAS] == t2.cotes[BAS] && t1.cotes[HAUT] == t2.cotes[HAUT] && t1.cotes[DROITE] == t2.cotes[DROITE] && t1.cotes[GAUCHE] == t2.cotes[GAUCHE] && t1.cotes[CENTRE] == t2.cotes[CENTRE]) ;
}

TypeTerrain parser_convertir_texte_vers_terrain(const char* texte) {
    if (strcmp(texte, "village") == 0) return TERRAIN_VILLAGE ;
    if (strcmp(texte, "ville") == 0) return TERRAIN_VILLE ;
    if (strcmp(texte, "pre") == 0) return TERRAIN_PRE ;
    if (strcmp(texte, "route") == 0) return TERRAIN_ROUTE ;
    if (strcmp(texte, "blason") == 0) return TERRAIN_BLASON ;
    if (strcmp(texte, "abbaye") == 0) return TERRAIN_ABBAYE ;
    return TERRAIN_INCONNU;
}

// Le fichier .csv a été modifié pour correspondre à l'attribution des IDs, en effet les tuiles
// étaient tournées de manière irrégulière et pas dans un ordre précis.

void parser_charger_tuiles_csv(const char* nom_fichier, Tuile* pile_tuiles) {
    char tmp[16];
    int id = 1 ;
    FILE* fic = fopen(nom_fichier, "r");
    if (fic == NULL) return;

    for (int i = 0; i < NB_TUILES_TOTAL; i++) {
        // gauche
            fscanf(fic, "%15[^,\n]%*[, \n]", tmp) ;
            pile_tuiles[i].cotes[GAUCHE] = parser_convertir_texte_vers_terrain(tmp) ;
        // haut
            fscanf(fic, "%15[^,\n]%*[, \n]", tmp) ;
            pile_tuiles[i].cotes[HAUT] = parser_convertir_texte_vers_terrain(tmp) ;
        // droite
            fscanf(fic, "%15[^,\n]%*[, \n]", tmp) ;
            pile_tuiles[i].cotes[DROITE] = parser_convertir_texte_vers_terrain(tmp) ;
        // bas
            fscanf(fic, "%15[^,\n]%*[, \n]", tmp) ;
            pile_tuiles[i].cotes[BAS] = parser_convertir_texte_vers_terrain(tmp) ;
        // centre
            fscanf(fic, "%15[^,\n]%*[, \n]", tmp) ;
            pile_tuiles[i].cotes[CENTRE] = parser_convertir_texte_vers_terrain(tmp) ;
        // attribution id
            if (i>0 && !tuiles_identiques(pile_tuiles[i],pile_tuiles[i-1]))
                id ++ ;
            pile_tuiles[i].id = id ;
        // tuiles tournées à 0° par defaut
            pile_tuiles[i].rota = 0 ;
    }
    fclose(fic) ;
}