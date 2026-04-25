#include <stdio.h>
#include <string.h>

#include "model/meeple.h"
#include "model/zone_placement.h"

static int meeple_zone_est_libre(Zone* zone) {
    Zone* racine;
    int somme_meeples = 0;

    if (zone == NULL) {
        return 0;
    }

    racine = zone_trouver_racine(zone);
    for (int i = 0; i < NB_JOUEURS_MAX; i++) {
        somme_meeples += racine->meeples[i];
    }

    return somme_meeples == 0;
}

static MeeplePos* meeple_trouver_slot_libre(MeepleRegistre* reg) {
    if (reg == NULL) {
        return NULL;
    }

    for (int i = 0; i < MEEPLES_POSES_MAX; i++) {
        if (!reg->meeples[i].actif) {
            return &reg->meeples[i];
        }
    }

    return NULL;
}

void meeple_registre_init(MeepleRegistre* reg) {
    if (reg == NULL) {
        return;
    }

    memset(reg, 0, sizeof(MeepleRegistre));
}

int meeple_poser(
    MeepleRegistre* reg,
    Partie*         partie,
    PlateauZones*   pz,
    int             id_joueur,
    int             x,
    int             y,
    SlotTuile       slot
) {
    int idx_x;
    int idx_y;
    ZonesLocales zones_locales;
    Zone* cible;
    Zone* racine;
    MeeplePos* emplacement;

    if (reg == NULL || partie == NULL || pz == NULL) {
        return 0;
    }

    if (id_joueur < 0 || id_joueur >= NB_JOUEURS_MAX) {
        return 0;
    }

    if (!joueur_a_meeple_disponible(&partie->joueurs[id_joueur])) {
        return 0;
    }

    if (!plateau_coordonnees_valides(x, y) || slot < SLOT_HAUT || slot > SLOT_CENTRE) {
        return 0;
    }

    idx_x = plateau_log_vers_idx(x);
    idx_y = plateau_log_vers_idx(y);
    zones_locales = pz->zones[idx_y][idx_x];
    cible = zones_locales.slots[slot];

    if (cible == NULL) {
        return 0;
    }

    if (!meeple_zone_est_libre(cible)) {
        return 0;
    }

    emplacement = meeple_trouver_slot_libre(reg);
    if (emplacement == NULL) {
        return 0;
    }

    racine = zone_trouver_racine(cible);
    emplacement->id_joueur = id_joueur;
    emplacement->x = x;
    emplacement->y = y;
    emplacement->slot = slot;
    emplacement->zone = cible;
    emplacement->actif = 1;

    reg->nb_actifs++;
    partie->joueurs[id_joueur].meeples_restants--;
    racine->meeples[id_joueur]++;

    return 1;
}

void meeple_restituer_zone(MeepleRegistre* reg, Partie* partie, Zone* zone) {
    Zone* racine;

    if (reg == NULL || partie == NULL || zone == NULL) {
        return;
    }

    racine = zone_trouver_racine(zone);

    for (int i = 0; i < MEEPLES_POSES_MAX; i++) {
        MeeplePos* mp = &reg->meeples[i];

        if (!mp->actif || mp->zone == NULL) {
            continue;
        }

        if (zone_trouver_racine(mp->zone) != racine) {
            continue;
        }

        if (mp->id_joueur >= 0 && mp->id_joueur < NB_JOUEURS_MAX) {
            joueur_restituer_meeples(partie, mp->id_joueur, 1);
        }
        mp->actif = 0;
        reg->nb_actifs--;
    }

    for (int i = 0; i < NB_JOUEURS_MAX; i++) {
        racine->meeples[i] = 0;
    }
}

int meeple_nb_poses(const MeepleRegistre* reg, int id_joueur) {
    int nb_poses = 0;

    if (reg == NULL) {
        return 0;
    }

    for (int i = 0; i < MEEPLES_POSES_MAX; i++) {
        if (reg->meeples[i].actif && reg->meeples[i].id_joueur == id_joueur) {
            nb_poses++;
        }
    }

    return nb_poses;
}

void meeple_registre_afficher_debug(const MeepleRegistre* reg) {
    if (reg == NULL) {
        printf("[MeepleRegistre NULL]\n");
        return;
    }

    printf("[MeepleRegistre nb_actifs=%d]\n", reg->nb_actifs);

    for (int i = 0; i < MEEPLES_POSES_MAX; i++) {
        const MeeplePos* meeple = &reg->meeples[i];

        if (!meeple->actif) {
            continue;
        }

        printf("  Joueur %d -> (%d,%d) slot=%d\n",
               meeple->id_joueur,
               meeple->x,
               meeple->y,
               meeple->slot);
    }
}
