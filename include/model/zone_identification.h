#ifndef ZONE_IDENTIFICATION_H
#define ZONE_IDENTIFICATION_H

#include "model/zone.h"
#include "model/game_structures.h"

typedef enum {
    SLOT_HAUT = 0,
    SLOT_BAS = 1,
    SLOT_GAUCHE = 2,
    SLOT_DROITE = 3,
    SLOT_CENTRE = 4
} SlotTuile;

typedef struct {
    Zone* slots[5];
} ZonesLocales;

ZonesLocales zone_identifier_locales(const Tuile* t, ZonePool* pool);

#endif // ZONE_IDENTIFICATION_H
