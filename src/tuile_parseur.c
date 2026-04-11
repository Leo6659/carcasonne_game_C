#include <stdio.h>
#include <string.h>
#include "game_structures.h"
#include "tuile_parseur.h"

void attribuer_id(Tuile* tuile, int i){
    if (i<4)
        tuile->id = 1 ;
    else if (i<8)
        tuile->id = 2 ;
    else if (i<9)
        tuile->id = 3 ;
    else if (i<11)
        tuile->id = 4 ;
    else if (i<16)
        tuile->id = 5 ;
    else if (i<18)
        tuile->id = 6 ;
    else if (i<19)
        tuile->id = 7 ;
    else if (i<22)
        tuile->id = 8 ;
    else if (i<24)
        tuile->id = 9 ;
    else if (i<27)
        tuile->id = 10 ;
    else if (i<30)
        tuile->id = 11 ;
    else if (i<33)
        tuile->id = 12 ;
    else if (i<35)
        tuile->id = 13 ;
    else if (i<38)
        tuile->id = 14 ;
    else if (i<40)
        tuile->id = 15 ;
    else if (i<43)
        tuile->id = 16 ;
    else if (i<44)
        tuile->id = 17 ;
    else if (i<47)
        tuile->id = 18 ;
    else if (i<49)
        tuile->id = 19 ;
    else if (i<50)
        tuile->id = 20 ;
    else if (i<58)
        tuile->id = 21 ;
    else if (i<67)
        tuile->id = 22 ;
    else if (i<71)
        tuile->id = 23 ;
    else if (i<72)
        tuile->id = 24 ;
    else
        tuile->id = 33 ; // tuile inconnue
}

TypeTerrain parser_convertir_texte_vers_terrain(const char* texte) {
    if (strcmp(texte, "village") == 0) return TERRAIN_VILLAGE;
    if (strcmp(texte, "ville") == 0) return TERRAIN_VILLE;
    if (strcmp(texte, "pre") == 0) return TERRAIN_PRE;
    if (strcmp(texte, "route") == 0) return TERRAIN_ROUTE;
    if (strcmp(texte, "blason") == 0) return TERRAIN_BLASON;
    if (strcmp(texte, "abbaye") == 0) return TERRAIN_ABBAYE;
    return TERRAIN_INCONNU;
}

// Le fichier .csv a été modifié pour correspondre à l'attribution des IDs, en effet les tuiles
// étaient tournées de manière irrégulière et pas dans un ordre précis.

void parser_charger_tuiles_csv(const char* nom_fichier, Tuile* pile_tuiles) {
    char tmp[16];
    FILE* fic = fopen(nom_fichier, "r");
    if (fic == NULL) return; 

    for (int i = 0; i < NB_TUILES_TOTAL; i++) {
        pile_tuiles[i].id = i ;
        // droite    
            fscanf(fic, "%15[^,\n]%*[, \n]", tmp) ;
            pile_tuiles[i].droite = parser_convertir_texte_vers_terrain(tmp) ;
        // haut
            fscanf(fic, "%15[^,\n]%*[, \n]", tmp) ;
            pile_tuiles[i].haut = parser_convertir_texte_vers_terrain(tmp) ;
        // gauche
            fscanf(fic, "%15[^,\n]%*[, \n]", tmp) ;
            pile_tuiles[i].gauche = parser_convertir_texte_vers_terrain(tmp) ;
        // bas    
            fscanf(fic, "%15[^,\n]%*[, \n]", tmp) ;
            pile_tuiles[i].bas = parser_convertir_texte_vers_terrain(tmp) ;
        // centre
            fscanf(fic, "%15[^,\n]%*[, \n]", tmp) ;
            pile_tuiles[i].centre = parser_convertir_texte_vers_terrain(tmp) ;
        // attribution id
            attribuer_id(pile_tuiles+i,i) ;  
        // tuiles tournées à 0° par defaut
            pile_tuiles[i].rota = 0 ;   
    }
    fclose(fic) ;
}