#include <string.h>

#include "tests/test_utils.h"

#include "model/game_structures.h"
#include "model/tuile_validation.h"

static void grille_reset(Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE]) {
    memset(grille, 0, sizeof(Tuile*) * TAILLE_GRILLE * TAILLE_GRILLE);
}

static Tuile tuile_make(TypeTerrain h, TypeTerrain b, TypeTerrain g, TypeTerrain d) {
    Tuile t;
    t.id = 0;
    t.haut = h;
    t.bas = b;
    t.gauche = g;
    t.droite = d;
    t.centre = TERRAIN_INCONNU;
    return t;
}

TestResult run_suite_tuile_validation(void) {
    TestResult res = {0, 0};

    static Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE];
    grille_reset(grille);

    // On place nos tuiles au centre pour éviter les bords, sauf dans les tests dédiés.
    const int cx = 10;
    const int cy = 10;

    Tuile centre = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    grille[cx][cy] = &centre;

    // 1) isolation
    EXPECT_EQUAL(validation_tuile_est_isolee(grille, cx, cy), 1, "Isolee : aucune tuile adjacente => isolee", &res);

    Tuile haut_ok = tuile_make(TERRAIN_PRE, TERRAIN_ROUTE, TERRAIN_ROUTE, TERRAIN_ROUTE);
    grille[cx][cy + 1] = &haut_ok;
    EXPECT_EQUAL(validation_tuile_est_isolee(grille, cx, cy), 0, "Isolee : 1 voisine => non isolee", &res);

    // 2) bords individuels (avec voisine au-dessus)
    // centre.haut (= PRE) doit matcher haut_ok.bas (= ROUTE) => incompatible
    EXPECT_EQUAL(validation_bord_haut(grille, cx, cy), 0, "Bord haut : terrain incompatible => FAIL", &res);

    haut_ok.bas = TERRAIN_PRE;
    EXPECT_EQUAL(validation_bord_haut(grille, cx, cy), 1, "Bord haut : terrain compatible => OK", &res);

    // 3) bords individuels : case vide => OK
    EXPECT_EQUAL(validation_bord_bas(grille, cx, cy), 1, "Bord bas : pas de voisine => OK", &res);
    EXPECT_EQUAL(validation_bord_gauche(grille, cx, cy), 1, "Bord gauche : pas de voisine => OK", &res);
    EXPECT_EQUAL(validation_bord_droite(grille, cx, cy), 1, "Bord droite : pas de voisine => OK", &res);

    // 4) placement autorisé : isolée => interdit
    grille_reset(grille);
    EXPECT_EQUAL(validation_placement_autorise(grille, &centre, cx, cy, 0), 0, "Placement : tuile isolee => interdit", &res);

    // 5) placement autorisé : une voisine compatible => OK
    grille_reset(grille);
    centre = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    haut_ok = tuile_make(TERRAIN_ROUTE, TERRAIN_PRE, TERRAIN_ROUTE, TERRAIN_ROUTE);
    grille[cx][cy + 1] = &haut_ok;
    EXPECT_EQUAL(validation_placement_autorise(grille, &centre, cx, cy, 0), 1, "Placement : 1 voisine compatible => OK", &res);

    // 6) placement autorisé : une voisine incompatible => FAIL
    haut_ok.bas = TERRAIN_ROUTE;
    EXPECT_EQUAL(validation_placement_autorise(grille, &centre, cx, cy, 0), 0, "Placement : 1 voisine incompatible => FAIL", &res);

    // 7) placement autorisé : plusieurs voisines dont une incompatible => FAIL
    haut_ok.bas = TERRAIN_PRE; // re-rend le haut OK
    Tuile droite_ok = tuile_make(TERRAIN_ROUTE, TERRAIN_ROUTE, TERRAIN_PRE, TERRAIN_ROUTE);
    grille[cx + 1][cy] = &droite_ok;
    EXPECT_EQUAL(validation_placement_autorise(grille, &centre, cx, cy, 0), 1, "Placement : 2 voisines compatibles => OK", &res);

    droite_ok.gauche = TERRAIN_ROUTE; // centre.droite=PRE vs droite.gauche=ROUTE => incompatible
    EXPECT_EQUAL(validation_placement_autorise(grille, &centre, cx, cy, 0), 0, "Placement : une incompatibilite => FAIL", &res);

    // 8) exception Ville/Blason
    grille_reset(grille);
    centre = tuile_make(TERRAIN_BLASON, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    Tuile voisin_ville = tuile_make(TERRAIN_PRE, TERRAIN_VILLE, TERRAIN_PRE, TERRAIN_PRE);
    grille[cx][cy + 1] = &voisin_ville; // centre.haut=BLASON vs voisin.bas=VILLE => OK via exception
    EXPECT_EQUAL(validation_placement_autorise(grille, &centre, cx, cy, 0), 1, "Placement : Blason/Ville => OK", &res);

    // 9) cas limite : coin de grille, pas de voisins => isolee (donc placement interdit)
    grille_reset(grille);
    Tuile coin = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    EXPECT_EQUAL(validation_tuile_est_isolee(grille, 0, 0), 1, "Isolee : coin sans voisins => isolee", &res);
    EXPECT_EQUAL(validation_placement_autorise(grille, &coin, 0, 0, 0), 0, "Placement : coin isole => interdit", &res);

    // 10) case déjà occupée : placement interdit
    grille_reset(grille);
    Tuile occupee = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    Tuile a_poser = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    grille[cx][cy] = &occupee;
    EXPECT_EQUAL(validation_placement_autorise(grille, &a_poser, cx, cy, 0), 0, "Placement : case deja occupee => interdit", &res);

    // 11) première tuile : autorisée sur grille vide
    grille_reset(grille);
    Tuile premiere = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    EXPECT_EQUAL(validation_placement_autorise(grille, &premiere, cx, cy, 1), 1, "Placement : premiere tuile (est_premiere_tuile=1) => OK", &res);

    return res;
}

