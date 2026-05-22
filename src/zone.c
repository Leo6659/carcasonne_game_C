#include "game_structures.h"
#include "tuile_validation.h"
#include <stdlib.h>
#include "zone.h"
#include <stdio.h>
#define MAX(a,b) ((a) > (b) ? (a) : (b))

Zone* init_zone(TypeTerrain type){
    Zone* zone_en_cours = (Zone*)malloc(sizeof(Zone));
    zone_en_cours->type = type ;
    zone_en_cours->bords_ouverts = 0 ;
    zone_en_cours->parent = NULL ;
    zone_en_cours->blasons = 0 ;
    for(int i = 0 ; i < 5 ; i++) zone_en_cours->meeples[i] = 0 ;
    zone_en_cours->taille = 1 ;
    return zone_en_cours ;
}

void zone_interne_tuile(Tuile* tuile_piochee){ // a pas oublier d'intégrer à chaque pioche et ce qui avec

    if (tuile_piochee == NULL) return ;

    Zone* zone_milieu = init_zone(tuile_piochee->cotes[CENTRE]);
    for(int i = 0 ; i < 4 ; i++){
        if(terrains_sont_compatibles(tuile_piochee->cotes[CENTRE],tuile_piochee->cotes[i])){
            tuile_piochee->zone_cote[i] = zone_milieu ;
            zone_milieu -> bords_ouverts++ ;
            if(tuile_piochee ->cotes[i] == TERRAIN_BLASON)
                (tuile_piochee -> zone_cote[i])->blasons = 1;
        }
        else {
            tuile_piochee -> zone_cote[i] = init_zone(tuile_piochee->cotes[i]);
            (tuile_piochee -> zone_cote[i])->bords_ouverts++ ;
            if(tuile_piochee ->cotes[i] == TERRAIN_BLASON) (tuile_piochee -> zone_cote[i])->blasons = 1;

        }
    }

    tuile_piochee -> zone_cote[CENTRE] = zone_milieu ;
    if(tuile_piochee ->cotes[CENTRE] == TERRAIN_BLASON) (tuile_piochee -> zone_cote[CENTRE])->blasons = 1;

}

Zone* trouver_racine(Zone* zone_a_chercher_parent){
    Zone* tmp = zone_a_chercher_parent ;
    while(tmp->parent != NULL){
        tmp = tmp->parent ;
        //printf("parent = %p, bords_ouverts = %d\n", tmp->parent, tmp->parent->bords_ouverts);
    }
    return tmp ;
}

void fusion_zones(Zone* zone1 , Zone* zone2){
    if (zone1 == NULL || zone2 == NULL) return;

    Zone* racine1 = trouver_racine(zone1);
    Zone* racine2 = trouver_racine(zone2);

    if(racine1 == racine2) {
        //racine1->bords_ouverts -= 2 ;// Les deux bouts de la zone se rejoignent et ferment 2 bords ouverts
        return ;
    }

    racine2 -> parent = racine1 ;
    racine1 -> taille += racine2->taille ;
    racine1 -> blasons += racine2 ->blasons ;
    for(int i = 0 ; i < 5 ; i++) racine1->meeples[i] += racine2->meeples[i];
    racine1 -> bords_ouverts += (racine2 -> bords_ouverts ) - 2 ;
}

int calcul_points(Zone* racine){
    if (racine == NULL) return 0 ;
    int res = 0 ;
    switch(racine->type){
        case(TERRAIN_ROUTE):
            res = racine->taille ;
            return res ;
        case(TERRAIN_BLASON):
        case(TERRAIN_VILLE):
            res = (racine->taille)*2 + (racine->blasons)*2 ;
            return res ;
        /*
        case(TERRAIN_ABBAYE):
            res = 9 ;
            return res ;
        */
        default:
            return 0 ;
    }
}

void attribuer_points_et_meeples(Zone* racine,Joueur* liste_joueur,int points_zones,Meeple** tab,int nombre_joueurs) {
    int maxi = 0;

    for(int i = 0; i < 5; i++){
        maxi = MAX(racine->meeples[i], maxi);
    }

    if(maxi == 0) return;

    for(int i = 0; i < 5; i++){
        if(racine->meeples[i] == maxi)
            liste_joueur[i].score += points_zones;

        liste_joueur[i].meeples_restants += racine->meeples[i];

        // vide les meeples de la zone
        racine->meeples[i] = 0;
    }

    // retire les meeples visuels du tableau
    for(int joueur = 0; joueur < nombre_joueurs; joueur++){
        for(int j = 0; j < 7; j++){

            if(tab[joueur][j].zone != NULL &&
               trouver_racine(tab[joueur][j].zone) == racine)
            {
                tab[joueur][j].position_interne = 'Z';
                tab[joueur][j].zone = NULL;
            }
        }
    }
}

void cote_reel(Tuile* tuile){//sert au debug
    Tuile tuile_originale = *tuile ;
    for (int i = 0; i<4; i++){
        tuile->zone_cote[i] = tuile_originale.zone_cote[(i + tuile->rota/90)%4] ;
    }
}

void initialiser_liste_abbayes(ListeAbbayes* liste) {
    liste->nombre = 0;
}

void abbaye_pose(ListeAbbayes* liste , int x , int y , Zone* zone_a_attribuer, Meeple cible, Meeple** set_meeples, int indice, int proprio){
    if (liste->nombre < MAX_ABBAYES) {
        liste->tableau[liste->nombre].x = x;
        liste->tableau[liste->nombre].y = y;
        liste->tableau[liste->nombre].zone_abbaye = zone_a_attribuer;
        liste->nombre++;
    }

    if(cible.position_interne != 'Z'){
        int indice = 0 ;
        for (; set_meeples[proprio][indice].position_interne != 'Z' && indice <7; indice++) ;
        set_meeples[proprio][indice] = cible ;
    }
}

void attribuer_points_abbaye(ListeAbbayes* liste,Tuile*** grille,Joueur* liste_joueur, Meeple** meeples, int nombre_joueurs){
    for (int i = 0; i < liste->nombre; i++) {
        int x = liste->tableau[i].x;
        int y = liste->tableau[i].y;

        if (compteur_voisin(grille, x, y) == 9) {
            attribuer_points_et_meeples(liste->tableau[i].zone_abbaye, liste_joueur,9, meeples, nombre_joueurs);

            liste->tableau[i] = liste->tableau[liste->nombre - 1];
            liste->nombre--;
            i--;
        }
    }
}


void desallouer_zones_tuile(Tuile* tuile, Plateau* plateau){
    for(int i = 0 ; i < 5 ; i++){
        if(tuile->zone_cote[i] == NULL) continue ;
        Zone* zone = tuile->zone_cote[i] ;
        if(zone->parent != NULL) {
            tuile->zone_cote[i] = NULL ;
            continue ;
        }
        free(zone) ;
        for(int c = i ; c < 5 ; c++)
            if(tuile->zone_cote[c] == zone)
                tuile->zone_cote[c] = NULL ;
        for(int a = 0; a < TAILLE_GRILLE; a++)
            for(int b = 0; b < TAILLE_GRILLE; b++)
                if(plateau->grille[a][b])
                    for(int c = 0; c < 5; c++)
                        if(plateau->grille[a][b]->zone_cote[c] == zone)
                            plateau->grille[a][b]->zone_cote[c] = NULL ;
    }
}