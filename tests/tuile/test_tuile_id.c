#include <stdio.h>

#include "tests/test_utils.h"

#include "model/game_structures.h"
#include "model/tuile_parseur.h"

// Fonction non exposée dans un header : test unitaire direct
int attribuer_id_a_tuile(Tuile tuile);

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

TestResult run_suite_tuile_id(void) {
    TestResult res = {0, 0};

    Tuile tout_blason = tuile_make5(TERRAIN_BLASON, TERRAIN_BLASON, TERRAIN_BLASON, TERRAIN_BLASON, TERRAIN_BLASON);
    EXPECT_EQUAL(attribuer_id_a_tuile(tout_blason), 3, "ID : tout BLASON => 3", &res);

    Tuile abbaye_route = tuile_make5(TERRAIN_ABBAYE, TERRAIN_ROUTE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    EXPECT_EQUAL(attribuer_id_a_tuile(abbaye_route), 1, "ID : abbaye haut + route bas => 1", &res);

    Tuile abbaye_pre = tuile_make5(TERRAIN_ABBAYE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    EXPECT_EQUAL(attribuer_id_a_tuile(abbaye_pre), 2, "ID : abbaye haut + pre partout => 2", &res);

    Tuile ville_pre = tuile_make5(TERRAIN_VILLE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    EXPECT_EQUAL(attribuer_id_a_tuile(ville_pre), 5, "ID : ville haut + pre ailleurs => 5", &res);

    Tuile tout_pre = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    EXPECT_EQUAL(attribuer_id_a_tuile(tout_pre), 22, "ID : pre partout => 22", &res);

    // Non-ambiguïté après rotation via parser_charger_tuiles_csv (intégration partielle)
    // On crée un CSV de 72 tuiles : la première est une tuile ID 10 tournée (non reconnue),
    // les 71 suivantes sont des tuiles tout-PRE (ID 22).
    const char* tmp_csv = "data/__tmp_test_tuiles.csv";
    FILE* f = fopen(tmp_csv, "w");
    EXPECT_EQUAL(f != NULL, 1, "ID : creation CSV temporaire", &res);
    if (f != NULL) {
        // Ordre de lecture du parser: droite, haut, gauche, bas, centre
        // Tuile ID 10 correcte: haut=VILLE, gauche=PRE, droite=ROUTE, bas=ROUTE, centre=ROUTE
        // On la tourne d'1 quart horaire: haut=PRE, gauche=ROUTE, bas=ROUTE, droite=VILLE, centre=ROUTE
        fprintf(f, "ville,pre,route,route,route\n"); // droite=VILLE, haut=PRE, gauche=ROUTE, bas=ROUTE, centre=ROUTE
        for (int i = 1; i < NB_TUILES_TOTAL; i++) {
            fprintf(f, "pre,pre,pre,pre,pre\n");
        }
        fclose(f);

        Tuile pile[NB_TUILES_TOTAL];
        parser_charger_tuiles_csv(tmp_csv, pile);
        EXPECT_EQUAL(pile[0].id, 10, "ID : parser trouve ID apres rotation (tuile 0 => 10)", &res);
        remove(tmp_csv);
    }

    return res;
}

