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

int attribuer_id_a_tuile(Tuile tuile){ // attribue un ID à chaque tuile (jeu de base, 24 types)
    // ID 1 : abbaye haut, route bas, pré ailleurs
    if (tuile.haut == TERRAIN_ABBAYE &&
        tuile.bas == TERRAIN_ROUTE &&
        tuile.gauche == TERRAIN_PRE &&
        tuile.droite == TERRAIN_PRE &&
        tuile.centre == TERRAIN_PRE)
        return 1 ;

    // ID 2 : abbaye haut, pré sur les 3 autres côtés (centre pré)
    if (tuile.haut == TERRAIN_ABBAYE &&
        tuile.bas == TERRAIN_PRE &&
        tuile.gauche == TERRAIN_PRE &&
        tuile.droite == TERRAIN_PRE &&
        tuile.centre == TERRAIN_PRE)
        return 2 ;

    // ID 3 : blason partout
    if (tuile.haut == TERRAIN_BLASON &&
        tuile.bas == TERRAIN_BLASON &&
        tuile.gauche == TERRAIN_BLASON &&
        tuile.droite == TERRAIN_BLASON &&
        tuile.centre == TERRAIN_BLASON)
        return 3 ;

    // ID 4 : ville haut, routes gauche/droite/centre, pré bas
    if (tuile.haut == TERRAIN_VILLE &&
        tuile.bas == TERRAIN_PRE &&
        tuile.gauche == TERRAIN_ROUTE &&
        tuile.droite == TERRAIN_ROUTE &&
        tuile.centre == TERRAIN_ROUTE)
        return 4 ;

    // ID 5 : ville haut, pré partout ailleurs
    if (tuile.haut == TERRAIN_VILLE &&
        tuile.bas == TERRAIN_PRE &&
        tuile.gauche == TERRAIN_PRE &&
        tuile.droite == TERRAIN_PRE &&
        tuile.centre == TERRAIN_PRE)
        return 5 ;

    // ID 6 : pré haut et bas, blason gauche/droite/centre
    if (tuile.haut == TERRAIN_PRE &&
        tuile.bas == TERRAIN_PRE &&
        tuile.gauche == TERRAIN_BLASON &&
        tuile.droite == TERRAIN_BLASON &&
        tuile.centre == TERRAIN_BLASON)
        return 6 ;

    // ID 7 : pré haut et bas, ville gauche/droite/centre
    if (tuile.haut == TERRAIN_PRE &&
        tuile.bas == TERRAIN_PRE &&
        tuile.gauche == TERRAIN_VILLE &&
        tuile.droite == TERRAIN_VILLE &&
        tuile.centre == TERRAIN_VILLE)
        return 7 ;

    // ID 8 : ville haut et bas, route gauche et droite (centre route)
    if (tuile.haut == TERRAIN_VILLE &&
        tuile.bas == TERRAIN_VILLE &&
        tuile.gauche == TERRAIN_ROUTE &&
        tuile.droite == TERRAIN_ROUTE &&
        tuile.centre == TERRAIN_ROUTE)
        return 8 ;

    // ID 9 : ville haut et gauche, pré centre/bas/droite
    if (tuile.haut == TERRAIN_VILLE &&
        tuile.gauche == TERRAIN_VILLE &&
        tuile.bas == TERRAIN_PRE &&
        tuile.droite == TERRAIN_PRE &&
        tuile.centre == TERRAIN_PRE)
        return 9 ;

    // ID 10 : ville haut, routes centre/bas/droite, pré gauche
    if (tuile.haut == TERRAIN_VILLE &&
        tuile.gauche == TERRAIN_PRE &&
        tuile.droite == TERRAIN_ROUTE &&
        tuile.bas == TERRAIN_ROUTE &&
        tuile.centre == TERRAIN_ROUTE)
        return 10 ;

    // ID 11 : ville haut, routes bas/gauche (centre route), pré droite
    if (tuile.haut == TERRAIN_VILLE &&
        tuile.droite == TERRAIN_PRE &&
        tuile.gauche == TERRAIN_ROUTE &&
        tuile.bas == TERRAIN_ROUTE &&
        tuile.centre == TERRAIN_ROUTE)
        return 11 ;

    // ID 12 : ville haut, village centre (autres côtés pré)
    if (tuile.haut == TERRAIN_VILLE &&
        tuile.centre == TERRAIN_VILLAGE &&
        tuile.bas == TERRAIN_PRE &&
        tuile.gauche == TERRAIN_PRE &&
        tuile.droite == TERRAIN_PRE)
        return 12 ;

    // ID 13 : blason haut, pré bas/gauche/droite (centre pré)
    if (tuile.haut == TERRAIN_BLASON &&
        tuile.bas == TERRAIN_PRE &&
        tuile.gauche == TERRAIN_PRE &&
        tuile.droite == TERRAIN_PRE &&
        tuile.centre == TERRAIN_PRE)
        return 13 ;

    // ID 14 : ville haut/droite/centre, pré bas/gauche
    if (tuile.haut == TERRAIN_VILLE &&
        tuile.droite == TERRAIN_VILLE &&
        tuile.centre == TERRAIN_VILLE &&
        tuile.bas == TERRAIN_PRE &&
        tuile.gauche == TERRAIN_PRE)
        return 14 ;

    // ID 15 : blason haut, route bas, pré gauche/droite (centre pré)
    if (tuile.haut == TERRAIN_BLASON &&
        tuile.bas == TERRAIN_ROUTE &&
        tuile.gauche == TERRAIN_PRE &&
        tuile.droite == TERRAIN_PRE &&
        tuile.centre == TERRAIN_PRE)
        return 15 ;

    // ID 16 : ville haut/gauche, routes bas/droite (centre route)
    if (tuile.haut == TERRAIN_VILLE &&
        tuile.gauche == TERRAIN_VILLE &&
        tuile.bas == TERRAIN_ROUTE &&
        tuile.droite == TERRAIN_ROUTE &&
        tuile.centre == TERRAIN_ROUTE)
        return 16 ;

    // ID 17 : blason haut, route bas, route à droite (ou gauche), le reste pré (centre pré)
    if (tuile.haut == TERRAIN_BLASON &&
        tuile.bas == TERRAIN_ROUTE &&
        tuile.centre == TERRAIN_PRE &&
        ((tuile.droite == TERRAIN_ROUTE && tuile.gauche == TERRAIN_PRE) ||
         (tuile.gauche == TERRAIN_ROUTE && tuile.droite == TERRAIN_PRE)))
        return 17 ;

    // ID 18 : ville haut/gauche, pré bas, pré droite, sans route (centre pré)
    if (tuile.haut == TERRAIN_VILLE &&
        tuile.gauche == TERRAIN_VILLE &&
        tuile.bas == TERRAIN_PRE &&
        tuile.droite == TERRAIN_PRE &&
        tuile.centre == TERRAIN_PRE)
        return 18 ;

    // ID 19 : blason haut et droite (bas/gauche/centre pré)
    if (tuile.haut == TERRAIN_BLASON &&
        tuile.droite == TERRAIN_BLASON &&
        tuile.bas == TERRAIN_PRE &&
        tuile.gauche == TERRAIN_PRE &&
        tuile.centre == TERRAIN_PRE)
        return 19 ;

    // ID 20 : ville haut/gauche, route bas, pré droite (centre route)
    if (tuile.haut == TERRAIN_VILLE &&
        tuile.gauche == TERRAIN_VILLE &&
        tuile.bas == TERRAIN_ROUTE &&
        tuile.droite == TERRAIN_PRE &&
        tuile.centre == TERRAIN_ROUTE)
        return 20 ;

    // ID 21 : route haut, pré bas/gauche/droite, centre pré
    if (tuile.haut == TERRAIN_ROUTE &&
        tuile.bas == TERRAIN_PRE &&
        tuile.gauche == TERRAIN_PRE &&
        tuile.droite == TERRAIN_PRE &&
        tuile.centre == TERRAIN_PRE)
        return 21 ;

    // ID 22 : pré partout (vrai cas par défaut)
    if (tuile.haut == TERRAIN_PRE &&
        tuile.bas == TERRAIN_PRE &&
        tuile.gauche == TERRAIN_PRE &&
        tuile.droite == TERRAIN_PRE &&
        tuile.centre == TERRAIN_PRE)
        return 22 ;

    // ID 23 : village centre, pré sur tous les côtés
    if (tuile.centre == TERRAIN_VILLAGE &&
        tuile.haut == TERRAIN_PRE &&
        tuile.bas == TERRAIN_PRE &&
        tuile.gauche == TERRAIN_PRE &&
        tuile.droite == TERRAIN_PRE)
        return 23 ;

    // ID 24 : village centre, route haut, routes sur les autres côtés
    if (tuile.centre == TERRAIN_VILLAGE &&
        tuile.haut == TERRAIN_ROUTE &&
        tuile.bas == TERRAIN_ROUTE &&
        tuile.gauche == TERRAIN_ROUTE &&
        tuile.droite == TERRAIN_ROUTE)
        return 24 ;

    return 22 ;
}

void parser_charger_tuiles_csv(const char* nom_fichier, Tuile* pile_tuiles) {
    char tmp[16];
    FILE* fic = fopen(nom_fichier, "r");
    if (fic == NULL) return; 

    for (int tuile_idx = 0; tuile_idx < NB_TUILES_TOTAL; tuile_idx++) {
        pile_tuiles[tuile_idx].id = tuile_idx ;
        // droite    
            fscanf(fic, "%15[^,\n]%*[, \n]", tmp) ;
            pile_tuiles[tuile_idx].droite = parser_convertir_texte_vers_terrain(tmp) ;
        // haut
            fscanf(fic, "%15[^,\n]%*[, \n]", tmp) ;
            pile_tuiles[tuile_idx].haut = parser_convertir_texte_vers_terrain(tmp) ;
        // gauche
            fscanf(fic, "%15[^,\n]%*[, \n]", tmp) ;
            pile_tuiles[tuile_idx].gauche = parser_convertir_texte_vers_terrain(tmp) ;
        // bas    
            fscanf(fic, "%15[^,\n]%*[, \n]", tmp) ;
            pile_tuiles[tuile_idx].bas = parser_convertir_texte_vers_terrain(tmp) ;
        // centre
            fscanf(fic, "%15[^,\n]%*[, \n]", tmp) ;
            pile_tuiles[tuile_idx].centre = parser_convertir_texte_vers_terrain(tmp) ;
        // attribution ID : les tuiles étant pivotées de manière irrégulière dans le csv,
        // nous allons tourner la tuile 4 fois pour essayer de trouver quelque chose correspondant au set de base de Carcassonne 
        // aucune tuile n'étant ambigüe une fois tournée (temporaire)
        pile_tuiles[tuile_idx].id = attribuer_id_a_tuile(pile_tuiles[tuile_idx]) ;
        if (pile_tuiles[tuile_idx].id == 22) { // 22 étant le cas "par défaut"
            for (int rotation_idx = 0; rotation_idx < 3; rotation_idx++) {
                tuile_pivoter_horaire(pile_tuiles + tuile_idx) ;
                int candidate_id = attribuer_id_a_tuile(pile_tuiles[tuile_idx]) ;
                if (candidate_id != 22) { // si, malgré les 3 rotations, l'id attribué est tjr 22, alors c'est son réel id
                    pile_tuiles[tuile_idx].id = candidate_id ;
                    break ;
                }
            }
        }
        // fin temporaire
    }
    fclose(fic) ;
}