#ifndef MEEPLE_H
#define MEEPLE_H

#include "model/joueur.h"
#include "model/plateau.h"
#include "model/zone.h"
#include "model/zone_identification.h"

typedef struct PlateauZones PlateauZones;

#define MEEPLES_POSES_MAX (NB_JOUEURS_MAX * NB_MEEPLES_INITIAL)

typedef struct MeeplePos {
    int       id_joueur;
    int       x;
    int       y;
    SlotTuile slot;
    Zone*     zone;
    int       actif;
} MeeplePos;

typedef struct MeepleRegistre {
    MeeplePos meeples[MEEPLES_POSES_MAX];
    int       nb_actifs;
} MeepleRegistre;

void meeple_registre_init(MeepleRegistre* reg);
int meeple_poser(
    MeepleRegistre* reg,
    Partie*         partie,
    PlateauZones*   pz,
    int             id_joueur,
    int             x,
    int             y,
    SlotTuile       slot
);
void meeple_restituer_zone(MeepleRegistre* reg, Partie* partie, Zone* zone);
int meeple_nb_poses(const MeepleRegistre* reg, int id_joueur);
void meeple_registre_afficher_debug(const MeepleRegistre* reg);

#endif // MEEPLE_H
