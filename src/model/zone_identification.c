#include <stddef.h>

#include "model/zone_identification.h"

ZonesLocales zone_identifier_locales(const Tuile* t, ZonePool* pool) {
    ZonesLocales zones_locales = {0};
    TypeTerrain terrains_bords[4];
    TypeZone types_bords[4];
    int connectes_via_centre[4] = {0, 0, 0, 0};
    TypeZone type_centre;
    int nb_bords_connectes = 0;

    if (t == NULL || pool == NULL) return zones_locales;

    terrains_bords[SLOT_HAUT] = t->haut;
    terrains_bords[SLOT_BAS] = t->bas;
    terrains_bords[SLOT_GAUCHE] = t->gauche;
    terrains_bords[SLOT_DROITE] = t->droite;

    for (int i = SLOT_HAUT; i <= SLOT_DROITE; i++) {
        types_bords[i] = terrain_vers_type_zone(terrains_bords[i]);
    }

    type_centre = terrain_vers_type_zone(t->centre);

    if (t->centre == TERRAIN_ABBAYE) {
        zones_locales.slots[SLOT_CENTRE] = zone_creer(pool, ZONE_ABBAYE, 0);

        for (int i = SLOT_HAUT; i <= SLOT_DROITE; i++) {
            zones_locales.slots[i] = zone_creer(pool, ZONE_PRE, 1);
        }
    } else {
        if (t->centre != TERRAIN_VILLAGE) {
            for (int i = SLOT_HAUT; i <= SLOT_DROITE; i++) {
                if (types_bords[i] == type_centre) {
                    connectes_via_centre[i] = 1;
                    nb_bords_connectes++;
                }
            }
        }

        if (nb_bords_connectes > 0) {
            Zone* zone_centrale = zone_creer(pool, type_centre, nb_bords_connectes);

            zones_locales.slots[SLOT_CENTRE] = zone_centrale;

            for (int i = SLOT_HAUT; i <= SLOT_DROITE; i++) {
                if (connectes_via_centre[i]) {
                    zones_locales.slots[i] = zone_centrale;
                }
            }
        } else {
            zones_locales.slots[SLOT_CENTRE] = zone_creer(pool, type_centre, 0);
        }

        for (int i = SLOT_HAUT; i <= SLOT_DROITE; i++) {
            if (zones_locales.slots[i] == NULL) {
                zones_locales.slots[i] = zone_creer(pool, types_bords[i], 1);
            }
        }
    }

    if (t->centre == TERRAIN_BLASON && zones_locales.slots[SLOT_CENTRE] != NULL) {
        zone_trouver_racine(zones_locales.slots[SLOT_CENTRE])->nb_blasons++;
    }

    for (int i = SLOT_HAUT; i <= SLOT_DROITE; i++) {
        if (terrains_bords[i] == TERRAIN_BLASON && zones_locales.slots[i] != NULL) {
            zone_trouver_racine(zones_locales.slots[i])->nb_blasons++;
        }
    }

    return zones_locales;
}
