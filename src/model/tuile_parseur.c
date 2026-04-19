// tuile_parser.c
#include <stdio.h>
#include <string.h>
#include "model/game_structures.h"
#include "model/tuile_operations.h"

TypeTerrain parser_convertir_texte_vers_terrain(const char* texte) {
    if (strcmp(texte, "village") == 0) return TERRAIN_VILLAGE ;
    if (strcmp(texte, "ville") == 0) return TERRAIN_VILLE ;
    if (strcmp(texte, "pre") == 0) return TERRAIN_PRE ;
    if (strcmp(texte, "route") == 0) return TERRAIN_ROUTE ;
    if (strcmp(texte, "blason") == 0) return TERRAIN_BLASON ;
    if (strcmp(texte, "abbaye") == 0) return TERRAIN_ABBAYE ;
    return TERRAIN_INCONNU ;
}

int attribuer_id_a_tuile(Tuile tuile){ //attribue un ID à chaque tuile (pas fini)
    if (tuile.haut == TERRAIN_ABBAYE){
        if (tuile.bas == TERRAIN_ROUTE)
            return 1 ;
        return 2 ;
    }
    if (tuile.bas == TERRAIN_BLASON && tuile.centre == TERRAIN_BLASON &&
    tuile.gauche == TERRAIN_BLASON && tuile.droite == TERRAIN_BLASON && tuile.haut == TERRAIN_BLASON)
        return 3 ;
    if (tuile.centre == tuile.gauche && tuile.gauche == tuile.droite && tuile.droite == TERRAIN_ROUTE
    && tuile.haut == TERRAIN_VILLE && tuile.bas == TERRAIN_PRE)
        return 4 ;
    if (tuile.haut == TERRAIN_VILLE &&
        tuile.bas == tuile.centre && tuile.centre == tuile.gauche
        && tuile.gauche == tuile.droite && tuile.droite == TERRAIN_PRE)
        return 5 ;
    if (tuile.haut == TERRAIN_PRE && tuile.bas == TERRAIN_PRE){
        if (tuile.gauche == tuile.centre && tuile.centre == tuile.droite){
            if (tuile.centre == TERRAIN_BLASON)
                return 6 ;
            if (tuile.centre == TERRAIN_VILLE)
                return 7 ;
        }
    }
    if (tuile.bas == TERRAIN_VILLE && tuile.haut == TERRAIN_VILLE)
        return 8 ;
    if (tuile.gauche == TERRAIN_VILLE && tuile.haut == TERRAIN_VILLE){
        if (tuile.centre == TERRAIN_PRE)
            return 9 ;
        if(tuile.bas == TERRAIN_ROUTE){
            if (tuile.droite == TERRAIN_ROUTE)
                return 16 ;
            return 20 ;
        }
        return 18 ;
    }
    if (tuile.haut == TERRAIN_VILLE && tuile.gauche == TERRAIN_PRE
    && tuile.centre == TERRAIN_ROUTE && tuile.bas == TERRAIN_ROUTE && tuile.droite == TERRAIN_ROUTE)
        return 10 ;
    if (tuile.haut == TERRAIN_VILLE && tuile.droite == TERRAIN_PRE && tuile.bas == TERRAIN_ROUTE && tuile.gauche == TERRAIN_ROUTE)
        return 11 ;
    if (tuile.haut == TERRAIN_VILLE && tuile.centre == TERRAIN_VILLAGE)
        return 12 ;
    if (tuile.haut == TERRAIN_BLASON && tuile.bas == TERRAIN_PRE){
        if (tuile.gauche == TERRAIN_PRE)
            return 13 ;
        return 17 ;
    }
    if (tuile.haut == TERRAIN_VILLE && tuile.droite == TERRAIN_VILLE && tuile.centre == TERRAIN_VILLE &&
    tuile.bas == TERRAIN_PRE && tuile.gauche == TERRAIN_PRE)
        return 14 ;
    if (tuile.haut == TERRAIN_BLASON){
        if (tuile.droite == TERRAIN_BLASON)
            return 19 ;
        return 15 ;
    }
    if (tuile.centre == TERRAIN_VILLAGE){
        if (tuile.haut == TERRAIN_ROUTE)
            return 24 ;
        return 23 ;
    }
    if (tuile.haut == TERRAIN_ROUTE)
        return 21 ;
    return 22 ;
}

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
        // attribution ID : les tuiles étant pivotées de manière irrégulière dans le csv,
        // nous allons tourner la tuile 4 fois pour essayer de trouver quelque chose correspondant au set de base de Carcassonne 
        // aucune tuile n'étant ambigüe une fois tournée (temporaire)
        pile_tuiles[i].id = attribuer_id_a_tuile(pile_tuiles[i]) ;
        if (pile_tuiles[i].id == 22) // 22 étant le cas "par défaut"
            for (int i = 0; i<3; i++){
                tuile_pivoter_horaire(pile_tuiles+i) ;
                int tmp = attribuer_id_a_tuile(pile_tuiles[i]) ;
                if (tmp != 22){ // si, malgré les 3 rotations, l'id attribué est tjr 22, alors c'est son réel id
                    pile_tuiles[i].id = tmp ;
                    break ;
                }
            }
        // fin temporaire
    }
    fclose(fic) ;
}