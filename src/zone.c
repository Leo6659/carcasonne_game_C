#include "game_structures.h"
#include "tuile_validation.h"
#include <stdlib.h>

Zone* init_zone(TypeTerrain type)
{
    Zone* zone_en_cours = (Zone*)malloc(sizeof(Zone));
    zone_en_cours -> type = type ;
    zone_en_cours -> bords_ouverts = 0 ;
    zone_en_cours -> parent = NULL ;
    for(int i = 0 ; i < 5 ; i++)zone_en_cours->meeples[i] = 0 ;
    zone_en_cours ->taille = 1 ;
    return zone_en_cours ;
}

void zone_interne_tuile(Tuile* tuile_piochee)// a pas oublier d'intégrer à chaque pioche et ce qui avec
{   Zone* zone_milieu = init_zone(tuile_piochee->cotes[CENTRE]);
    for(int i = 0 ; i < 4 ; i++)
    {
        if(terrains_sont_compatibles(tuile_piochee->cotes[CENTRE],tuile_piochee->cotes[i]))
        {
            tuile_piochee->zone_cote[i] = zone_milieu ;
            zone_milieu -> bords_ouverts++ ;
        }
        else
        {
            tuile_piochee -> zone_cote[i] = init_zone(tuile_piochee->cotes[i]);
            (tuile_piochee -> zone_cote[i])->bords_ouverts++ ;

        }
    }
    tuile_piochee -> zone_cote[CENTRE] = zone_milieu ;

}

Zone* trouver_racine(Zone* zone_a_chercher_parent)
{
    Zone* tmp = zone_a_chercher_parent ;
    while(tmp->parent != NULL)tmp = tmp->parent ;
    return tmp ;
}

void fusion_zones(Zone* zone1 , Zone* zone2)
{
    Zone* racine1 = trouver_racine(zone1);
    Zone* racine2 = trouver_racine(zone2);

}