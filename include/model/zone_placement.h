#ifndef ZONE_PLACEMENT_H
#define ZONE_PLACEMENT_H

#include "model/plateau.h"
#include "model/zone.h"
#include "model/zone_identification.h"
#include "model/game_structures.h"

typedef struct MeepleRegistre MeepleRegistre;
typedef struct Partie Partie;

typedef struct PlateauZones {
    ZonesLocales zones[TAILLE_GRILLE][TAILLE_GRILLE];
} PlateauZones;

void zone_poser_tuile(
    const Plateau*  plateau,
    PlateauZones*   pz,
    ZonePool*       pool,
    const Tuile*    tuile,
    int             x,
    int             y,
    MeepleRegistre* reg,
    Partie*         partie
);

#endif // ZONE_PLACEMENT_H
