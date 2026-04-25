#include <stddef.h>

#include "model/meeple.h"
#include "model/zone_placement.h"
#include "model/tuile_validation.h"

static TypeTerrain zone_obtenir_terrain_slot(const Tuile* tuile, SlotTuile slot) {
    switch (slot) {
        case SLOT_HAUT: return tuile->haut;
        case SLOT_BAS: return tuile->bas;
        case SLOT_GAUCHE: return tuile->gauche;
        case SLOT_DROITE: return tuile->droite;
        case SLOT_CENTRE: return tuile->centre;
        default: return TERRAIN_INCONNU;
    }
}

static int zone_abbaye_est_entouree(const Plateau* plateau, int x, int y) {
    Tuile* voisins[8];

    if (plateau == NULL) return 0;
    if (plateau_get_tuile(plateau, x, y) == NULL) return 0;

    plateau_get_voisins_8(plateau, x, y, voisins);
    for (int i = 0; i < 8; i++) {
        if (voisins[i] == NULL) return 0;
    }

    return 1;
}

static void zone_verifier_fermeture_abbaye(
    const Plateau* plateau,
    const PlateauZones* pz,
    MeepleRegistre* reg,
    Partie* partie,
    int x,
    int y
) {
    int idx_x;
    int idx_y;
    Zone* centre;
    Zone* racine;

    if (plateau == NULL || pz == NULL) return;
    if (!plateau_coordonnees_valides(x, y)) return;

    idx_x = plateau_log_vers_idx(x);
    idx_y = plateau_log_vers_idx(y);
    centre = pz->zones[idx_y][idx_x].slots[SLOT_CENTRE];
    if (centre == NULL) return;

    racine = zone_trouver_racine(centre);
    if (racine->type != ZONE_ABBAYE) return;
    if (racine->est_fermee) return;
    if (!zone_abbaye_est_entouree(plateau, x, y)) return;

    racine->est_fermee = 1;
    if (reg != NULL && partie != NULL) {
        meeple_restituer_zone(reg, partie, racine);
    }
    // TODO: scoring_zone_fermee(z, partie)
}

void zone_poser_tuile(
    const Plateau*  plateau,
    PlateauZones*   pz,
    ZonePool*       pool,
    const Tuile*    tuile,
    int             x,
    int             y,
    MeepleRegistre* reg,
    Partie*         partie
) {
    static const SlotTuile slots_nouvelle[4] = {
        SLOT_HAUT, SLOT_BAS, SLOT_GAUCHE, SLOT_DROITE
    };
    static const SlotTuile slots_voisin[4] = {
        SLOT_BAS, SLOT_HAUT, SLOT_DROITE, SLOT_GAUCHE
    };
    static const int delta_x[4] = {0, 0, -1, 1};
    static const int delta_y[4] = {1, -1, 0, 0};
    ZonesLocales locales;
    Tuile* voisins[4];
    int idx_x;
    int idx_y;
    Zone* zones_uniques[5];
    int nb_zones_uniques = 0;

    if (plateau == NULL || pz == NULL || pool == NULL || tuile == NULL) return;
    if (!plateau_coordonnees_valides(x, y)) return;

    locales = zone_identifier_locales(tuile, pool);
    idx_x = plateau_log_vers_idx(x);
    idx_y = plateau_log_vers_idx(y);
    pz->zones[idx_y][idx_x] = locales;

    plateau_get_voisins(plateau, x, y, voisins);

    for (int i = 0; i < 4; i++) {
        int voisin_x = x + delta_x[i];
        int voisin_y = y + delta_y[i];
        int voisin_idx_x;
        int voisin_idx_y;
        ZonesLocales zones_voisin;
        Zone* z_nouvelle;
        Zone* z_voisin;
        Zone* racine;
        TypeTerrain terrain_nouvelle;
        TypeTerrain terrain_voisin;

        if (voisins[i] == NULL) continue;
        if (!plateau_coordonnees_valides(voisin_x, voisin_y)) continue;

        voisin_idx_x = plateau_log_vers_idx(voisin_x);
        voisin_idx_y = plateau_log_vers_idx(voisin_y);
        zones_voisin = pz->zones[voisin_idx_y][voisin_idx_x];

        z_nouvelle = locales.slots[slots_nouvelle[i]];
        z_voisin = zones_voisin.slots[slots_voisin[i]];

        if (z_nouvelle == NULL || z_voisin == NULL) continue;

        terrain_nouvelle = zone_obtenir_terrain_slot(tuile, slots_nouvelle[i]);
        terrain_voisin = zone_obtenir_terrain_slot(voisins[i], slots_voisin[i]);

        if (!terrains_sont_compatibles(terrain_nouvelle, terrain_voisin)) continue;

        racine = zone_fusionner(z_nouvelle, z_voisin);
        if (racine != NULL) {
            racine->nb_bords_ouverts -= 2;
        }
    }

    for (int i = 0; i < 5; i++) {
        Zone* racine;
        int deja_vue = 0;

        if (locales.slots[i] == NULL) continue;

        racine = zone_trouver_racine(locales.slots[i]);

        for (int j = 0; j < nb_zones_uniques; j++) {
            if (zones_uniques[j] == racine) {
                deja_vue = 1;
                break;
            }
        }

        if (deja_vue) continue;
        zones_uniques[nb_zones_uniques] = racine;
        nb_zones_uniques++;
    }

    for (int i = 0; i < nb_zones_uniques; i++) {
        Zone* z = zones_uniques[i];

        if (z->type == ZONE_ABBAYE) continue;

        if (zone_est_fermee(z) && !zone_trouver_racine(z)->est_fermee) {
            zone_trouver_racine(z)->est_fermee = 1;
            if (reg != NULL && partie != NULL) {
                meeple_restituer_zone(reg, partie, z);
            }
            // TODO: scoring_zone_fermee(z, partie)
        }
    }

    zone_verifier_fermeture_abbaye(plateau, pz, reg, partie, x, y);
    zone_verifier_fermeture_abbaye(plateau, pz, reg, partie, x, y + 1);
    zone_verifier_fermeture_abbaye(plateau, pz, reg, partie, x, y - 1);
    zone_verifier_fermeture_abbaye(plateau, pz, reg, partie, x - 1, y);
    zone_verifier_fermeture_abbaye(plateau, pz, reg, partie, x + 1, y);
    zone_verifier_fermeture_abbaye(plateau, pz, reg, partie, x - 1, y + 1);
    zone_verifier_fermeture_abbaye(plateau, pz, reg, partie, x + 1, y + 1);
    zone_verifier_fermeture_abbaye(plateau, pz, reg, partie, x - 1, y - 1);
    zone_verifier_fermeture_abbaye(plateau, pz, reg, partie, x + 1, y - 1);
}
