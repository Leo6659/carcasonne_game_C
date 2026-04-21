#include <stdio.h>

#include "tests/test_utils.h"

#include "model/game_structures.h"
#include "model/tuile_validation.h"

TestResult run_suite_tuile_compatibilite(void) {
    TestResult res = {0, 0};

    // Tests historiques
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_PRE, TERRAIN_PRE), 1, "Compatibilite : PRE/PRE = OK", &res);
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_ROUTE, TERRAIN_PRE), 0, "Compatibilite : ROUTE/PRE = FAIL", &res);
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_VILLE, TERRAIN_BLASON), 1, "Compatibilite : VILLE/BLASON = OK", &res);
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_BLASON, TERRAIN_VILLE), 1, "Compatibilite : BLASON/VILLE = OK", &res);

    // Compléments demandés
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_INCONNU, TERRAIN_PRE), 0, "Compatibilite : INCONNU/PRE = FAIL", &res);
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_BLASON, TERRAIN_BLASON), 1, "Compatibilite : BLASON/BLASON = OK", &res);
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_ROUTE, TERRAIN_VILLE), 0, "Compatibilite : ROUTE/VILLE = FAIL", &res);
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_VILLE, TERRAIN_PRE), 0, "Compatibilite : VILLE/PRE = FAIL", &res);

    // Autres cas simples
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_ROUTE, TERRAIN_ROUTE), 1, "Compatibilite : ROUTE/ROUTE = OK", &res);
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_PRE, TERRAIN_ROUTE), 0, "Compatibilite : PRE/ROUTE = FAIL", &res);

    return res;
}

