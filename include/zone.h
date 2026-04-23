#ifndef ZONE_H
#define ZONE_H

#include "model/game_structures.h"

typedef enum {
    ZONE_VILLE,
    ZONE_ROUTE,
    ZONE_PRE,
    ZONE_ABBAYE,
    ZONE_INCONNUE
} TypeZone;

typedef struct Zone {
    int          id;
    TypeZone     type;
    struct Zone* parent;
    int          taille;
    int          nb_bords_ouverts;
    int          nb_blasons;
    int          meeples[5];
    int          est_fermee;
} Zone;

#define ZONE_POOL_MAX 300

typedef struct {
    Zone zones[ZONE_POOL_MAX];
    int  nb_zones;
} ZonePool;

void zone_pool_init(ZonePool* pool);
Zone* zone_creer(ZonePool* pool, TypeZone type, int nb_bords_ouverts_init);
Zone* zone_trouver_racine(Zone* z);
Zone* zone_fusionner(Zone* a, Zone* b);
int zone_est_fermee(Zone* z);
TypeZone terrain_vers_type_zone(TypeTerrain t);

#endif // ZONE_H
