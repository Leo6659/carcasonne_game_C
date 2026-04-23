#include <string.h>

#include "tests/test_utils.h"

#include "model/game_structures.h"
#include "model/tuile_validation.h"
#include "model/plateau.h"
#include "model/plateau_validation.h"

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

static void plateau_reset(Plateau* p) {
    memset(p->grille, 0, sizeof(p->grille));
}

static int cases_contiennent(const Coord2D* cases, int nb_cases, int x, int y) {
    for (int i = 0; i < nb_cases; i++) {
        if (cases[i].x == x && cases[i].y == y) return 1;
    }
    return 0;
}

TestResult run_suite_plateau(void) {
    TestResult res = {0, 0};
    Plateau p;
    Tuile* voisins[4];
    Tuile* voisins8[8];
    Coord2D cases[4 * NB_TUILES_TOTAL];

    plateau_reset(&p);

    EXPECT_EQUAL(plateau_log_vers_idx(0), PLATEAU_OFFSET, "Plateau : idx(0) == offset", &res);
    EXPECT_EQUAL(plateau_log_vers_idx(1), 72, "Plateau : idx(1) == 72", &res);
    EXPECT_EQUAL(plateau_log_vers_idx(-1), 70, "Plateau : idx(-1) == 70", &res);
    EXPECT_EQUAL(plateau_coordonnees_valides(0, 0), 1, "Plateau : coordonnees (0,0) valides", &res);
    EXPECT_EQUAL(plateau_coordonnees_valides(71, 71), 1, "Plateau : coordonnees (71,71) valides", &res);
    EXPECT_EQUAL(plateau_coordonnees_valides(72, 0), 0, "Plateau : coordonnees (72,0) invalides", &res);
    EXPECT_EQUAL(plateau_coordonnees_valides(0, -72), 0, "Plateau : coordonnees (0,-72) invalides", &res);

    {
        Tuile centre = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile autre = tuile_make(TERRAIN_ROUTE, TERRAIN_ROUTE, TERRAIN_ROUTE, TERRAIN_ROUTE);

        plateau_reset(&p);
        EXPECT_EQUAL(plateau_case_est_libre(&p, 0, 0), 1, "Plateau : case (0,0) libre sur plateau vide", &res);
        EXPECT_EQUAL(plateau_placer_tuile(&p, &centre, 0, 0), 1, "Plateau : placer tuile en (0,0)", &res);
        EXPECT_EQUAL(plateau_case_est_libre(&p, 0, 0), 0, "Plateau : case (0,0) occupee apres placement", &res);
        EXPECT_EQUAL(plateau_placer_tuile(&p, &autre, 0, 0), 0, "Plateau : second placement sur meme case refuse", &res);

        plateau_reset(&p);
        EXPECT_EQUAL(plateau_get_tuile(&p, 0, 0) == NULL, 1, "Plateau : get_tuile sur case vide retourne NULL", &res);
        EXPECT_EQUAL(plateau_placer_tuile(&p, &centre, 0, 0), 1, "Plateau : placement pour test get_tuile", &res);
        EXPECT_EQUAL(plateau_get_tuile(&p, 0, 0) == &centre, 1, "Plateau : get_tuile retourne le bon pointeur", &res);
    }

    {
        Tuile haut = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile bas = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile gauche = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile droite = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile haut_gauche = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile haut_droite = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile bas_gauche = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile bas_droite = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);

        plateau_reset(&p);
        plateau_get_voisins(&p, 0, 0, voisins);
        EXPECT_EQUAL(voisins[0] == NULL, 1, "Plateau : voisin haut NULL sur plateau vide", &res);
        EXPECT_EQUAL(voisins[1] == NULL, 1, "Plateau : voisin bas NULL sur plateau vide", &res);
        EXPECT_EQUAL(voisins[2] == NULL, 1, "Plateau : voisin gauche NULL sur plateau vide", &res);
        EXPECT_EQUAL(voisins[3] == NULL, 1, "Plateau : voisin droite NULL sur plateau vide", &res);

        EXPECT_EQUAL(plateau_placer_tuile(&p, &haut, 0, 1), 1, "Plateau : placement voisin haut en (0,1)", &res);
        plateau_get_voisins(&p, 0, 0, voisins);
        EXPECT_EQUAL(voisins[0] != NULL, 1, "Plateau : voisin haut detecte", &res);
        EXPECT_EQUAL(voisins[1] == NULL, 1, "Plateau : voisin bas reste NULL", &res);
        EXPECT_EQUAL(voisins[2] == NULL, 1, "Plateau : voisin gauche reste NULL", &res);
        EXPECT_EQUAL(voisins[3] == NULL, 1, "Plateau : voisin droite reste NULL", &res);

        plateau_reset(&p);
        plateau_get_voisins_8(&p, 0, 0, voisins8);
        EXPECT_EQUAL(voisins8[0] == NULL, 1, "Plateau : voisin8 haut NULL sur plateau vide", &res);
        EXPECT_EQUAL(voisins8[1] == NULL, 1, "Plateau : voisin8 bas NULL sur plateau vide", &res);
        EXPECT_EQUAL(voisins8[2] == NULL, 1, "Plateau : voisin8 gauche NULL sur plateau vide", &res);
        EXPECT_EQUAL(voisins8[3] == NULL, 1, "Plateau : voisin8 droite NULL sur plateau vide", &res);
        EXPECT_EQUAL(voisins8[4] == NULL, 1, "Plateau : voisin8 haut-gauche NULL sur plateau vide", &res);
        EXPECT_EQUAL(voisins8[5] == NULL, 1, "Plateau : voisin8 haut-droite NULL sur plateau vide", &res);
        EXPECT_EQUAL(voisins8[6] == NULL, 1, "Plateau : voisin8 bas-gauche NULL sur plateau vide", &res);
        EXPECT_EQUAL(voisins8[7] == NULL, 1, "Plateau : voisin8 bas-droite NULL sur plateau vide", &res);

        EXPECT_EQUAL(plateau_placer_tuile(&p, &haut, 0, 1), 1, "Plateau : placement voisin8 haut en (0,1)", &res);
        EXPECT_EQUAL(plateau_placer_tuile(&p, &bas, 0, -1), 1, "Plateau : placement voisin8 bas en (0,-1)", &res);
        EXPECT_EQUAL(plateau_placer_tuile(&p, &gauche, -1, 0), 1, "Plateau : placement voisin8 gauche en (-1,0)", &res);
        EXPECT_EQUAL(plateau_placer_tuile(&p, &droite, 1, 0), 1, "Plateau : placement voisin8 droite en (1,0)", &res);
        EXPECT_EQUAL(plateau_placer_tuile(&p, &haut_gauche, -1, 1), 1, "Plateau : placement voisin8 haut-gauche en (-1,1)", &res);
        EXPECT_EQUAL(plateau_placer_tuile(&p, &haut_droite, 1, 1), 1, "Plateau : placement voisin8 haut-droite en (1,1)", &res);
        EXPECT_EQUAL(plateau_placer_tuile(&p, &bas_gauche, -1, -1), 1, "Plateau : placement voisin8 bas-gauche en (-1,-1)", &res);
        EXPECT_EQUAL(plateau_placer_tuile(&p, &bas_droite, 1, -1), 1, "Plateau : placement voisin8 bas-droite en (1,-1)", &res);

        plateau_get_voisins_8(&p, 0, 0, voisins8);
        EXPECT_EQUAL(voisins8[0] != NULL, 1, "Plateau : voisin8 haut detecte", &res);
        EXPECT_EQUAL(voisins8[1] != NULL, 1, "Plateau : voisin8 bas detecte", &res);
        EXPECT_EQUAL(voisins8[2] != NULL, 1, "Plateau : voisin8 gauche detecte", &res);
        EXPECT_EQUAL(voisins8[3] != NULL, 1, "Plateau : voisin8 droite detecte", &res);
        EXPECT_EQUAL(voisins8[4] != NULL, 1, "Plateau : voisin8 haut-gauche detecte", &res);
        EXPECT_EQUAL(voisins8[5] != NULL, 1, "Plateau : voisin8 haut-droite detecte", &res);
        EXPECT_EQUAL(voisins8[6] != NULL, 1, "Plateau : voisin8 bas-gauche detecte", &res);
        EXPECT_EQUAL(voisins8[7] != NULL, 1, "Plateau : voisin8 bas-droite detecte", &res);
    }

    {
        Tuile t1 = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile t2 = tuile_make(TERRAIN_ROUTE, TERRAIN_ROUTE, TERRAIN_ROUTE, TERRAIN_ROUTE);
        Tuile t3 = tuile_make(TERRAIN_VILLE, TERRAIN_VILLE, TERRAIN_VILLE, TERRAIN_VILLE);

        plateau_reset(&p);
        EXPECT_EQUAL(plateau_nb_tuiles_posees(&p), 0, "Plateau : 0 tuile posee sur plateau vide", &res);

        EXPECT_EQUAL(plateau_placer_tuile(&p, &t1, 0, 0), 1, "Plateau : placement comptage en (0,0)", &res);
        EXPECT_EQUAL(plateau_placer_tuile(&p, &t2, 1, 0), 1, "Plateau : placement comptage en (1,0)", &res);
        EXPECT_EQUAL(plateau_placer_tuile(&p, &t3, 0, 1), 1, "Plateau : placement comptage en (0,1)", &res);
        EXPECT_EQUAL(plateau_nb_tuiles_posees(&p), 3, "Plateau : 3 tuiles posees apres 3 placements", &res);
    }

    {
        Tuile centre = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile droite = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        int nb_cases;

        plateau_reset(&p);
        nb_cases = plateau_get_cases_jouables(&p, cases, 4 * NB_TUILES_TOTAL);
        EXPECT_EQUAL(nb_cases, 0, "Plateau : 0 case jouable sur plateau vide", &res);

        EXPECT_EQUAL(plateau_placer_tuile(&p, &centre, 0, 0), 1, "Plateau : placement centre pour cases jouables", &res);
        nb_cases = plateau_get_cases_jouables(&p, cases, 4 * NB_TUILES_TOTAL);
        EXPECT_EQUAL(nb_cases, 4, "Plateau : 4 cases jouables apres 1 tuile", &res);
        EXPECT_EQUAL(cases_contiennent(cases, nb_cases, 0, 1), 1, "Plateau : case jouable (0,1) presente", &res);
        EXPECT_EQUAL(cases_contiennent(cases, nb_cases, 0, -1), 1, "Plateau : case jouable (0,-1) presente", &res);
        EXPECT_EQUAL(cases_contiennent(cases, nb_cases, -1, 0), 1, "Plateau : case jouable (-1,0) presente", &res);
        EXPECT_EQUAL(cases_contiennent(cases, nb_cases, 1, 0), 1, "Plateau : case jouable (1,0) presente", &res);

        EXPECT_EQUAL(plateau_placer_tuile(&p, &droite, 1, 0), 1, "Plateau : placement seconde tuile en (1,0)", &res);
        nb_cases = plateau_get_cases_jouables(&p, cases, 4 * NB_TUILES_TOTAL);
        EXPECT_EQUAL(nb_cases, 6, "Plateau : 6 cases jouables apres 2 tuiles cote a cote", &res);
    }

    {
        Tuile premiere = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile isolee = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile compat = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile incompat = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
        Tuile voisin = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);

        plateau_reset(&p);
        EXPECT_EQUAL(plateau_placement_autorise(&p, &premiere, 0, 0, 1), 1, "Plateau validation : premiere tuile autorisee", &res);

        plateau_reset(&p);
        EXPECT_EQUAL(plateau_placement_autorise(&p, &isolee, 0, 0, 0), 0, "Plateau validation : tuile isolee refusee", &res);

        plateau_reset(&p);
        EXPECT_EQUAL(plateau_placer_tuile(&p, &voisin, 0, 1), 1, "Plateau validation : placement voisin compatible", &res);
        EXPECT_EQUAL(plateau_placement_autorise(&p, &compat, 0, 0, 0), 1, "Plateau validation : voisin compatible autorise", &res);

        plateau_reset(&p);
        voisin.bas = TERRAIN_ROUTE;
        EXPECT_EQUAL(plateau_placer_tuile(&p, &voisin, 0, 1), 1, "Plateau validation : placement voisin incompatible", &res);
        EXPECT_EQUAL(plateau_placement_autorise(&p, &incompat, 0, 0, 0), 0, "Plateau validation : voisin incompatible refuse", &res);
    }

    return res;
}
