#include <stdio.h>

#include "tests/test_utils.h"

#include "model/game_structures.h"
#include "model/tuile_operations.h"

static Tuile tuile_make5(TypeTerrain h, TypeTerrain b, TypeTerrain g, TypeTerrain d, TypeTerrain c) {
    Tuile t;
    t.id = 0;
    t.haut = h;
    t.bas = b;
    t.gauche = g;
    t.droite = d;
    t.centre = c;
    return t;
}

TestResult run_suite_tuile_rotation(void) {
    TestResult res = {0, 0};

    // Test : 1 pivot (les 4 champs)
    Tuile t;
    t.id = 0;
    t.haut = TERRAIN_VILLE;
    t.bas = TERRAIN_PRE;
    t.gauche = TERRAIN_ROUTE;
    t.droite = TERRAIN_ROUTE;
    t.centre = TERRAIN_INCONNU;

    tuile_pivoter_horaire(&t);
    EXPECT_EQUAL(t.haut, TERRAIN_ROUTE, "Pivot : Le haut doit devenir la gauche", &res);
    EXPECT_EQUAL(t.droite, TERRAIN_VILLE, "Pivot : La droite doit devenir le haut", &res);
    EXPECT_EQUAL(t.bas, TERRAIN_ROUTE, "Pivot : Le bas doit devenir la droite", &res);
    EXPECT_EQUAL(t.gauche, TERRAIN_PRE, "Pivot : La gauche doit devenir le bas", &res);

    // Test : 4 pivots = identité (tuile asymétrique)
    Tuile t0 = tuile_make5(TERRAIN_VILLE, TERRAIN_PRE, TERRAIN_ROUTE, TERRAIN_BLASON, TERRAIN_PRE);
    Tuile t4 = t0;
    for (int i = 0; i < 4; i++) tuile_pivoter_horaire(&t4);
    EXPECT_EQUAL(t4.haut, t0.haut, "Rotation : 4 pivots => haut identique", &res);
    EXPECT_EQUAL(t4.bas, t0.bas, "Rotation : 4 pivots => bas identique", &res);
    EXPECT_EQUAL(t4.gauche, t0.gauche, "Rotation : 4 pivots => gauche identique", &res);
    EXPECT_EQUAL(t4.droite, t0.droite, "Rotation : 4 pivots => droite identique", &res);
    EXPECT_EQUAL(t4.centre, t0.centre, "Rotation : 4 pivots => centre identique", &res);

    // Test : tuile symétrique inchangée
    Tuile tout_pre = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    Tuile tout_pre_rot = tout_pre;
    tuile_pivoter_horaire(&tout_pre_rot);
    EXPECT_EQUAL(tout_pre_rot.haut, tout_pre.haut, "Rotation : tout PRE inchangé (haut)", &res);
    EXPECT_EQUAL(tout_pre_rot.bas, tout_pre.bas, "Rotation : tout PRE inchangé (bas)", &res);
    EXPECT_EQUAL(tout_pre_rot.gauche, tout_pre.gauche, "Rotation : tout PRE inchangé (gauche)", &res);
    EXPECT_EQUAL(tout_pre_rot.droite, tout_pre.droite, "Rotation : tout PRE inchangé (droite)", &res);
    EXPECT_EQUAL(tout_pre_rot.centre, tout_pre.centre, "Rotation : tout PRE inchangé (centre)", &res);

    // TODO: Quand tuile_pivoter_antihoraire sera implémentée, ajouter :
    // Tuile tmp = t0;
    // tuile_pivoter_horaire(&tmp);
    // tuile_pivoter_antihoraire(&tmp);
    // EXPECT_EQUAL(tmp.haut, t0.haut, "Rotation : horaire puis antihoraire => tuile initiale", &res);

    return res;
}

