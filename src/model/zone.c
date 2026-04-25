#include <string.h>

#include "model/zone.h"

void zone_pool_init(ZonePool* pool) {
    memset(pool, 0, sizeof(ZonePool));
}

Zone* zone_creer(ZonePool* pool, TypeZone type, int nb_bords_ouverts_init) {
    Zone* z;

    if (pool->nb_zones >= ZONE_POOL_MAX) return NULL;

    z = &pool->zones[pool->nb_zones];
    z->id = pool->nb_zones;
    z->type = type;
    z->parent = NULL;
    z->taille = 1;
    z->nb_bords_ouverts = nb_bords_ouverts_init;
    z->nb_blasons = 0;
    z->est_fermee = 0;
    memset(z->meeples, 0, sizeof(z->meeples));

    pool->nb_zones++;
    return z;
}

Zone* zone_trouver_racine(Zone* z) {
    while (z->parent != NULL) {
        z = z->parent;
    }

    return z;
}

Zone* zone_fusionner(Zone* a, Zone* b) {
    Zone* racineA = zone_trouver_racine(a);
    Zone* racineB = zone_trouver_racine(b);

    if (racineA == racineB) return racineA;

    racineB->parent = racineA;
    racineA->taille += racineB->taille;
    racineA->nb_bords_ouverts += racineB->nb_bords_ouverts;
    racineA->nb_blasons += racineB->nb_blasons;

    for (int i = 0; i < 5; i++) {
        racineA->meeples[i] += racineB->meeples[i];
    }

    return racineA;
}

int zone_est_fermee(Zone* z) {
    return zone_trouver_racine(z)->nb_bords_ouverts == 0;
}

TypeZone terrain_vers_type_zone(TypeTerrain t) {
    switch (t) {
        case TERRAIN_VILLE: return ZONE_VILLE;
        case TERRAIN_BLASON: return ZONE_VILLE;
        case TERRAIN_ROUTE: return ZONE_ROUTE;
        case TERRAIN_PRE: return ZONE_PRE;
        case TERRAIN_ABBAYE: return ZONE_ABBAYE;
        default: return ZONE_INCONNUE;
    }
}
