#include <stdio.h>
#include <string.h>

#include "meeple.h"

static int meeple_id_joueur_valide(const Partie* partie, int id_joueur) {
    return partie != NULL && id_joueur >= 0 && id_joueur < partie->nb_joueurs;
}

static int meeple_slot_valide(SlotTuile slot) {
    return slot >= SLOT_HAUT && slot <= SLOT_CENTRE;
}

static Zone* meeple_obtenir_zone(PlateauZones* pz, int x, int y, SlotTuile slot) {
    int idx_x;
    int idx_y;
    Zone* zone;

    if (pz == NULL || !plateau_coordonnees_valides(x, y) || !meeple_slot_valide(slot)) {
        return NULL;
    }

    idx_x = plateau_log_vers_idx(x);
    idx_y = plateau_log_vers_idx(y);
    zone = pz->zones[idx_y][idx_x].slots[slot];
    if (zone == NULL) {
        return NULL;
    }

    return zone_trouver_racine(zone);
}

static int meeple_zone_est_revendiquee(const Zone* zone) {
    if (zone == NULL) {
        return 1;
    }

    for (int i = 0; i < NB_JOUEURS_MAX; i++) {
        if (zone->meeples[i] > 0) {
            return 1;
        }
    }

    return 0;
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
    Joueur* joueur;
    Zone* zone;
    MeeplePos* emplacement;

    if (reg == NULL || partie == NULL || pz == NULL) {
        return 0;
    }

    if (!meeple_id_joueur_valide(partie, id_joueur)) {
        return 0;
    }

    joueur = &partie->joueurs[id_joueur];
    if (!joueur_a_meeple_disponible(joueur)) {
        return 0;
    }

    zone = meeple_obtenir_zone(pz, x, y, slot);
    if (zone == NULL || meeple_zone_est_revendiquee(zone)) {
        return 0;
    }

    emplacement = meeple_trouver_slot_libre(reg);
    if (emplacement == NULL) {
        return 0;
    }

    emplacement->id_joueur = id_joueur;
    emplacement->x = x;
    emplacement->y = y;
    emplacement->slot = slot;
    emplacement->zone = zone;
    emplacement->actif = 1;

    zone->meeples[id_joueur]++;
    joueur->meeples_restants--;
    reg->nb_actifs++;

    return 1;
}

void meeple_restituer_zone(MeepleRegistre* reg, Partie* partie, Zone* zone) {
    Zone* racine;

    if (reg == NULL || partie == NULL || zone == NULL) {
        return;
    }

    racine = zone_trouver_racine(zone);

    for (int i = 0; i < MEEPLES_POSES_MAX; i++) {
        MeeplePos* meeple = &reg->meeples[i];

        if (!meeple->actif || meeple->zone == NULL) {
            continue;
        }

        if (zone_trouver_racine(meeple->zone) != racine) {
            continue;
        }

        if (meeple_id_joueur_valide(partie, meeple->id_joueur) && racine->meeples[meeple->id_joueur] > 0) {
            racine->meeples[meeple->id_joueur]--;
            joueur_restituer_meeples(partie, meeple->id_joueur, 1);
        }

        meeple->actif = 0;
        reg->nb_actifs--;
    }
}

int meeple_nb_poses(const MeepleRegistre* reg, int id_joueur) {
    int nb_poses = 0;

    if (reg == NULL || id_joueur < 0 || id_joueur >= NB_JOUEURS_MAX) {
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

        printf("  Meeple joueur=%d tuile=(%d,%d) slot=%d zone=%d\n",
               meeple->id_joueur,
               meeple->x,
               meeple->y,
               meeple->slot,
               meeple->zone != NULL ? zone_trouver_racine(meeple->zone)->id : -1);
    }
}
