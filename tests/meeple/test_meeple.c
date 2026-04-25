#include <string.h>

#include "tests/test_utils.h"

#include "model/joueur.h"
#include "model/meeple.h"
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

TestResult run_suite_meeple(void) {
    TestResult res = {0, 0};

    {
        Joueur j;

        joueur_init(&j, 2, "Alice", JOUEUR_HUMAIN);
        EXPECT_EQUAL(j.score, 0, "Joueur : joueur_init initialise score a 0", &res);
        EXPECT_EQUAL(j.meeples_restants, NB_MEEPLES_INITIAL, "Joueur : joueur_init initialise les meeples a 7", &res);
    }

    {
        Partie p;

        partie_init(&p, 3);
        EXPECT_EQUAL(p.nb_joueurs, 3, "Joueur : partie_init a 3 joueurs", &res);
        EXPECT_EQUAL(p.joueur_actif, 0, "Joueur : partie_init fixe joueur_actif a 0", &res);

        partie_joueur_suivant(&p);
        EXPECT_EQUAL(p.joueur_actif, 1, "Joueur : joueur actif passe de 0 a 1", &res);
        partie_joueur_suivant(&p);
        EXPECT_EQUAL(p.joueur_actif, 2, "Joueur : joueur actif passe de 1 a 2", &res);
        partie_joueur_suivant(&p);
        EXPECT_EQUAL(p.joueur_actif, 0, "Joueur : rotation circulaire de 2 a 0", &res);
    }

    {
        Joueur j;

        joueur_init(&j, 0, "Bob", JOUEUR_HUMAIN);
        EXPECT_EQUAL(joueur_a_meeple_disponible(&j), 1, "Joueur : meeple disponible a l'initialisation", &res);

        for (int i = 0; i < NB_MEEPLES_INITIAL; i++) {
            j.meeples_restants--;
        }

        EXPECT_EQUAL(joueur_a_meeple_disponible(&j), 0, "Joueur : plus de meeple disponible apres 7 decrements", &res);
    }

    {
        Partie p;

        partie_init(&p, 3);
        joueur_ajouter_points(&p, 1, 5);
        joueur_ajouter_points(&p, 1, 7);
        EXPECT_EQUAL(p.joueurs[1].score, 12, "Joueur : score cumulatif correct", &res);
    }

    {
        Partie p;

        partie_init(&p, 2);
        p.joueurs[0].meeples_restants = 3;
        joueur_restituer_meeples(&p, 0, 2);
        EXPECT_EQUAL(p.joueurs[0].meeples_restants, 5, "Joueur : restitution remonte correctement", &res);
        joueur_restituer_meeples(&p, 0, 10);
        EXPECT_EQUAL(p.joueurs[0].meeples_restants, NB_MEEPLES_INITIAL, "Joueur : restitution plafonnee a 7", &res);
    }

    {
        MeepleRegistre reg;

        meeple_registre_init(&reg);
        EXPECT_EQUAL(reg.nb_actifs, 0, "MeepleRegistre : nb_actifs = 0 apres init", &res);
        EXPECT_EQUAL(meeple_nb_poses(&reg, 0), 0, "MeepleRegistre : nb_poses = 0 sur registre vide", &res);
    }

    {
        Plateau plateau;
        PlateauZones pz;
        ZonePool pool;
        Partie partie;
        MeepleRegistre reg;
        Tuile tout_pre = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        int pose_ok;
        int pose_refusee_zone;
        int pose_refusee_reserve;

        plateau_reset(&plateau);
        plateau_zones_reset(&pz);
        zone_pool_init(&pool);
        partie_init(&partie, 2);
        meeple_registre_init(&reg);

        poser_tuile_avec_zones(&plateau, &pz, &pool, &tout_pre, 0, 0);

        pose_ok = meeple_poser(&reg, &partie, &pz, 0, 0, 0, SLOT_HAUT);
        EXPECT_EQUAL(pose_ok, 1, "Meeple/Pose : pose joueur 0 sur SLOT_HAUT acceptee", &res);
        EXPECT_EQUAL(meeple_nb_poses(&reg, 0), 1, "Meeple/Pose : un meeple actif pour joueur 0", &res);
        EXPECT_EQUAL(partie.joueurs[0].meeples_restants, 6, "Meeple/Pose : joueur 0 a 6 meeples restants", &res);

        pose_refusee_zone = meeple_poser(&reg, &partie, &pz, 1, 0, 0, SLOT_BAS);
        EXPECT_EQUAL(pose_refusee_zone, 0, "Meeple/Pose : seconde pose refusee sur meme zone connectee", &res);

        partie.joueurs[1].meeples_restants = 0;
        pose_refusee_reserve = meeple_poser(&reg, &partie, &pz, 1, 0, 0, SLOT_CENTRE);
        EXPECT_EQUAL(pose_refusee_reserve, 0, "Meeple/Pose : pose refusee si le joueur n'a plus de meeple", &res);
    }

    {
        Plateau plateau;
        PlateauZones pz;
        ZonePool pool;
        Partie partie;
        MeepleRegistre reg;
        Tuile tout_pre = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Zone* racine;

        plateau_reset(&plateau);
        plateau_zones_reset(&pz);
        zone_pool_init(&pool);
        partie_init(&partie, 2);
        meeple_registre_init(&reg);

        poser_tuile_avec_zones(&plateau, &pz, &pool, &tout_pre, 0, 0);
        EXPECT_EQUAL(meeple_poser(&reg, &partie, &pz, 0, 0, 0, SLOT_HAUT), 1, "Meeple/Restitution : pose initiale acceptee", &res);

        racine = zone_trouver_racine(
            pz.zones[plateau_log_vers_idx(0)][plateau_log_vers_idx(0)].slots[SLOT_HAUT]
        );

        meeple_restituer_zone(&reg, &partie, racine);
        EXPECT_EQUAL(reg.meeples[0].actif, 0, "Meeple/Restitution : MeeplePos desactive apres restitution", &res);
        EXPECT_EQUAL(reg.nb_actifs, 0, "Meeple/Restitution : nb_actifs decremente", &res);
        EXPECT_EQUAL(partie.joueurs[0].meeples_restants, NB_MEEPLES_INITIAL, "Meeple/Restitution : joueur recupere son meeple", &res);
        EXPECT_EQUAL(racine->meeples[0], 0, "Meeple/Restitution : compteur de meeples remis a 0", &res);
    }

    {
        Plateau plateau;
        PlateauZones pz;
        ZonePool pool;
        Partie partie;
        MeepleRegistre reg;
        Tuile tout_pre_1 = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile tout_pre_2 = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        int pose_apres_fusion;

        plateau_reset(&plateau);
        plateau_zones_reset(&pz);
        zone_pool_init(&pool);
        partie_init(&partie, 2);
        meeple_registre_init(&reg);

        poser_tuile_avec_zones(&plateau, &pz, &pool, &tout_pre_1, 0, 0);
        EXPECT_EQUAL(meeple_poser(&reg, &partie, &pz, 0, 0, 0, SLOT_DROITE), 1, "Meeple/Fusion : premiere revendication acceptee", &res);

        plateau_placer_tuile(&plateau, &tout_pre_2, 1, 0);
        zone_poser_tuile(&plateau, &pz, &pool, &tout_pre_2, 1, 0, NULL, NULL);

        pose_apres_fusion = meeple_poser(&reg, &partie, &pz, 1, 1, 0, SLOT_GAUCHE);
        EXPECT_EQUAL(pose_apres_fusion, 0, "Meeple/Fusion : pose refusee apres fusion sur zone deja revendiquee", &res);
    }

    return res;
}
