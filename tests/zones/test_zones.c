#include <string.h>

#include "tests/test_utils.h"

#include "model/game_structures.h"
#include "model/plateau.h"
#include "model/zone.h"
#include "model/zone_identification.h"
#include "model/zone_placement.h"

static Tuile tuile_make5(
    TypeTerrain h,
    TypeTerrain b,
    TypeTerrain g,
    TypeTerrain d,
    TypeTerrain c
) {
    Tuile t;
    t.id = 0;
    t.haut = h;
    t.bas = b;
    t.gauche = g;
    t.droite = d;
    t.centre = c;
    return t;
}

static void plateau_reset(Plateau* p) {
    memset(p->grille, 0, sizeof(p->grille));
}

static void plateau_zones_reset(PlateauZones* pz) {
    memset(pz, 0, sizeof(*pz));
}

static void poser_tuile_avec_zones(
    Plateau* plateau,
    PlateauZones* pz,
    ZonePool* pool,
    Tuile* tuile,
    int x,
    int y
) {
    plateau_placer_tuile(plateau, tuile, x, y);
    zone_poser_tuile(plateau, pz, pool, tuile, x, y, NULL, NULL);
}

TestResult run_suite_zones(void) {
    TestResult res = {0, 0};

    {
        ZonePool pool;
        Zone* z1;
        Zone* z2;
        Zone* z3;

        zone_pool_init(&pool);
        EXPECT_EQUAL(pool.nb_zones, 0, "Zones/Pool : nb_zones=0 apres init", &res);

        z1 = zone_creer(&pool, ZONE_PRE, 4);
        z2 = zone_creer(&pool, ZONE_ROUTE, 2);
        z3 = zone_creer(&pool, ZONE_VILLE, 3);

        EXPECT_EQUAL(z1 != NULL, 1, "Zones/Pool : zone_creer retourne non-NULL", &res);
        EXPECT_EQUAL(pool.nb_zones, 3, "Zones/Pool : nb_zones=3 apres 3 creations", &res);
        EXPECT_EQUAL(z1->type == ZONE_PRE, 1, "Zones/Pool : type zone 1 correct", &res);
        EXPECT_EQUAL(z1->nb_bords_ouverts, 4, "Zones/Pool : bords init zone 1 corrects", &res);
        EXPECT_EQUAL(z2->type == ZONE_ROUTE, 1, "Zones/Pool : type zone 2 correct", &res);
        EXPECT_EQUAL(z2->nb_bords_ouverts, 2, "Zones/Pool : bords init zone 2 corrects", &res);
        EXPECT_EQUAL(z3->type == ZONE_VILLE, 1, "Zones/Pool : type zone 3 correct", &res);
        EXPECT_EQUAL(z3->nb_bords_ouverts, 3, "Zones/Pool : bords init zone 3 corrects", &res);
    }

    {
        ZonePool pool;
        Zone* a;
        Zone* b;
        Zone* racine;
        int taille_apres_fusion;
        int bords_apres_fusion;

        zone_pool_init(&pool);
        a = zone_creer(&pool, ZONE_PRE, 4);
        b = zone_creer(&pool, ZONE_PRE, 2);
        a->taille = 2;
        b->taille = 3;

        EXPECT_EQUAL(zone_trouver_racine(a) == a, 1, "Zones/UF : racine d'une zone seule = elle-meme", &res);

        racine = zone_fusionner(a, b);
        EXPECT_EQUAL(zone_trouver_racine(a) == zone_trouver_racine(b), 1, "Zones/UF : racines identiques apres fusion", &res);
        EXPECT_EQUAL(racine->taille, 5, "Zones/UF : taille cumulee apres fusion", &res);
        EXPECT_EQUAL(racine->nb_bords_ouverts, 6, "Zones/UF : bords ouverts cumules apres fusion", &res);

        taille_apres_fusion = racine->taille;
        bords_apres_fusion = racine->nb_bords_ouverts;
        racine = zone_fusionner(a, b);

        EXPECT_EQUAL(racine->taille, taille_apres_fusion, "Zones/UF : fusion idempotente sur taille", &res);
        EXPECT_EQUAL(racine->nb_bords_ouverts, bords_apres_fusion, "Zones/UF : fusion idempotente sur bords", &res);
    }

    {
        ZonePool pool;
        Zone* route;
        Plateau plateau;
        PlateauZones pz;
        Tuile abbaye = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_ABBAYE);
        Tuile pre = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Zone* zone_centre;

        zone_pool_init(&pool);
        route = zone_creer(&pool, ZONE_ROUTE, 1);
        EXPECT_EQUAL(zone_est_fermee(route), 0, "Zones/Fermeture : zone ouverte != fermee", &res);
        route->nb_bords_ouverts = 0;
        EXPECT_EQUAL(zone_est_fermee(route), 1, "Zones/Fermeture : zone a 0 bord ouvert = fermee", &res);

        plateau_reset(&plateau);
        plateau_zones_reset(&pz);
        zone_pool_init(&pool);
        poser_tuile_avec_zones(&plateau, &pz, &pool, &abbaye, 0, 0);
        zone_centre = pz.zones[plateau_log_vers_idx(0)][plateau_log_vers_idx(0)].slots[SLOT_CENTRE];
        EXPECT_EQUAL(zone_centre != NULL, 1, "Zones/Fermeture : abbaye seule cree une zone centre", &res);
        EXPECT_EQUAL(zone_trouver_racine(zone_centre)->est_fermee, 0, "Zones/Fermeture : abbaye seule non fermee", &res);

        plateau_reset(&plateau);
        plateau_zones_reset(&pz);
        zone_pool_init(&pool);
        poser_tuile_avec_zones(&plateau, &pz, &pool, &pre, 0, 1);
        poser_tuile_avec_zones(&plateau, &pz, &pool, &pre, 0, -1);
        poser_tuile_avec_zones(&plateau, &pz, &pool, &pre, -1, 0);
        poser_tuile_avec_zones(&plateau, &pz, &pool, &pre, 1, 0);
        poser_tuile_avec_zones(&plateau, &pz, &pool, &pre, -1, 1);
        poser_tuile_avec_zones(&plateau, &pz, &pool, &pre, 1, 1);
        poser_tuile_avec_zones(&plateau, &pz, &pool, &pre, -1, -1);
        poser_tuile_avec_zones(&plateau, &pz, &pool, &pre, 1, -1);
        poser_tuile_avec_zones(&plateau, &pz, &pool, &abbaye, 0, 0);
        zone_centre = pz.zones[plateau_log_vers_idx(0)][plateau_log_vers_idx(0)].slots[SLOT_CENTRE];
        EXPECT_EQUAL(zone_trouver_racine(zone_centre)->est_fermee, 1, "Zones/Fermeture : abbaye entouree fermee a la pose", &res);
    }

    {
        ZonePool pool;
        ZonesLocales zones;
        Zone* racine;
        Tuile tout_pre = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile ville_mixte = tuile_make5(TERRAIN_VILLE, TERRAIN_VILLE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_VILLE);
        Tuile abbaye = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_ABBAYE);
        Tuile route_droite = tuile_make5(TERRAIN_ROUTE, TERRAIN_ROUTE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_ROUTE);

        zone_pool_init(&pool);
        zones = zone_identifier_locales(&tout_pre, &pool);
        racine = zone_trouver_racine(zones.slots[SLOT_HAUT]);
        EXPECT_EQUAL(pool.nb_zones, 1, "Zones/Locales : tout PRE cree une seule zone", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_BAS]) == racine, 1, "Zones/Locales : bas meme zone PRE", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_GAUCHE]) == racine, 1, "Zones/Locales : gauche meme zone PRE", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_DROITE]) == racine, 1, "Zones/Locales : droite meme zone PRE", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_CENTRE]) == racine, 1, "Zones/Locales : centre meme zone PRE", &res);
        EXPECT_EQUAL(racine->nb_bords_ouverts, 4, "Zones/Locales : tout PRE a 4 bords ouverts", &res);

        zone_pool_init(&pool);
        zones = zone_identifier_locales(&ville_mixte, &pool);
        racine = zone_trouver_racine(zones.slots[SLOT_HAUT]);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_BAS]) == racine, 1, "Zones/Locales : haut/bas meme ville", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_CENTRE]) == racine, 1, "Zones/Locales : centre relie a la ville", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_GAUCHE]) == racine, 0, "Zones/Locales : gauche pas dans la ville", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_DROITE]) == racine, 0, "Zones/Locales : droite pas dans la ville", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_GAUCHE]) == zone_trouver_racine(zones.slots[SLOT_DROITE]), 0, "Zones/Locales : gauche/droite pres separes", &res);
        EXPECT_EQUAL(racine->nb_bords_ouverts, 2, "Zones/Locales : ville a 2 bords ouverts", &res);

        zone_pool_init(&pool);
        zones = zone_identifier_locales(&abbaye, &pool);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_CENTRE])->type == ZONE_ABBAYE, 1, "Zones/Locales : centre abbaye distinct", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_HAUT]) == zone_trouver_racine(zones.slots[SLOT_CENTRE]), 0, "Zones/Locales : haut distinct de l'abbaye", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_HAUT]) == zone_trouver_racine(zones.slots[SLOT_BAS]), 0, "Zones/Locales : haut/bas pres separes", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_HAUT]) == zone_trouver_racine(zones.slots[SLOT_GAUCHE]), 0, "Zones/Locales : haut/gauche pres separes", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_HAUT]) == zone_trouver_racine(zones.slots[SLOT_DROITE]), 0, "Zones/Locales : haut/droite pres separes", &res);

        zone_pool_init(&pool);
        zones = zone_identifier_locales(&route_droite, &pool);
        racine = zone_trouver_racine(zones.slots[SLOT_HAUT]);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_BAS]) == racine, 1, "Zones/Locales : route haut/bas connectes", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_CENTRE]) == racine, 1, "Zones/Locales : centre relie a la route", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_GAUCHE]) == racine, 0, "Zones/Locales : gauche hors route", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_DROITE]) == racine, 0, "Zones/Locales : droite hors route", &res);
        EXPECT_EQUAL(zone_trouver_racine(zones.slots[SLOT_GAUCHE]) == zone_trouver_racine(zones.slots[SLOT_DROITE]), 0, "Zones/Locales : pres lateraux separes", &res);
        EXPECT_EQUAL(racine->nb_bords_ouverts, 2, "Zones/Locales : route droite a 2 bords ouverts", &res);
    }

    {
        Plateau plateau;
        PlateauZones pz;
        ZonePool pool;
        Tuile tout_pre_1 = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile tout_pre_2 = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile route_ns_1 = tuile_make5(TERRAIN_ROUTE, TERRAIN_ROUTE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_ROUTE);
        Tuile route_ns_2 = tuile_make5(TERRAIN_ROUTE, TERRAIN_ROUTE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_ROUTE);
        Tuile route_oe = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_ROUTE, TERRAIN_ROUTE, TERRAIN_ROUTE);
        Tuile route_o = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_ROUTE, TERRAIN_ROUTE);
        Tuile route_e = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_ROUTE, TERRAIN_PRE, TERRAIN_ROUTE);
        Zone* racine_pre_1;
        Zone* racine_pre_2;
        Zone* racine_route;

        plateau_reset(&plateau);
        plateau_zones_reset(&pz);
        zone_pool_init(&pool);

        poser_tuile_avec_zones(&plateau, &pz, &pool, &tout_pre_1, 0, 0);
        racine_pre_1 = zone_trouver_racine(
            pz.zones[plateau_log_vers_idx(0)][plateau_log_vers_idx(0)].slots[SLOT_HAUT]
        );
        EXPECT_EQUAL(racine_pre_1->type, ZONE_PRE, "Zones/Pose : premiere tuile tout PRE cree une zone PRE", &res);
        EXPECT_EQUAL(racine_pre_1->nb_bords_ouverts, 4, "Zones/Pose : premiere tuile tout PRE a 4 bords ouverts", &res);

        poser_tuile_avec_zones(&plateau, &pz, &pool, &tout_pre_2, 1, 0);
        racine_pre_1 = zone_trouver_racine(
            pz.zones[plateau_log_vers_idx(0)][plateau_log_vers_idx(0)].slots[SLOT_DROITE]
        );
        racine_pre_2 = zone_trouver_racine(
            pz.zones[plateau_log_vers_idx(0)][plateau_log_vers_idx(1)].slots[SLOT_GAUCHE]
        );
        EXPECT_EQUAL(racine_pre_1 == racine_pre_2, 1, "Zones/Pose : bords adjacents PRE fusionnes", &res);
        EXPECT_EQUAL(racine_pre_1->nb_bords_ouverts, 6, "Zones/Pose : deux tuiles tout PRE donnent 6 bords ouverts", &res);

        plateau_reset(&plateau);
        plateau_zones_reset(&pz);
        zone_pool_init(&pool);

        poser_tuile_avec_zones(&plateau, &pz, &pool, &route_ns_1, 0, 0);
        poser_tuile_avec_zones(&plateau, &pz, &pool, &route_ns_2, 0, 1);
        racine_route = zone_trouver_racine(
            pz.zones[plateau_log_vers_idx(0)][plateau_log_vers_idx(0)].slots[SLOT_HAUT]
        );
        EXPECT_EQUAL(racine_route->nb_bords_ouverts, 2, "Zones/Pose : deux routes verticales restent ouvertes des deux cotes", &res);
        EXPECT_EQUAL(zone_est_fermee(racine_route), 0, "Zones/Pose : la route verticale n'est pas encore fermee", &res);

        plateau_reset(&plateau);
        plateau_zones_reset(&pz);
        zone_pool_init(&pool);

        poser_tuile_avec_zones(&plateau, &pz, &pool, &route_o, 0, 0);
        poser_tuile_avec_zones(&plateau, &pz, &pool, &route_oe, 1, 0);
        poser_tuile_avec_zones(&plateau, &pz, &pool, &route_e, 2, 0);
        racine_route = zone_trouver_racine(
            pz.zones[plateau_log_vers_idx(0)][plateau_log_vers_idx(1)].slots[SLOT_GAUCHE]
        );
        EXPECT_EQUAL(zone_est_fermee(racine_route), 1, "Zones/Pose : une chaine de route fermee sur 3 tuiles est detectee", &res);
        EXPECT_EQUAL(racine_route->est_fermee, 1, "Zones/Pose : la route fermee est marquee comme telle", &res);
    }

    return res;
}
