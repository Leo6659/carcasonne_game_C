#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "model/game_structures.h"
#include "model/tuile_operations.h"
#include "model/tuile_validation.h"

int tests_reussis = 0;
int tests_totaux = 0;

// Macro pour simuler le comportement d'une vraie librairie de tests
// Parce que le préprocesseur C va littéralement "copier-coller" ce bloc de code à chaque fois que vous écrirez EXPECT_EQUAL dans votre fichier.
#define EXPECT_EQUAL(expr, resultat_attendu, nom_test) \
    tests_totaux++; \
    if ((expr) == (resultat_attendu)) { \
        printf("[ \033[1;32mOK\033[0m ] %-40s\n", nom_test); \
        tests_reussis++; \
    } else { \
        printf("[\033[1;31mFAIL\033[0m] %-40s (Attendu: %d, Obtenu: %d)\n", nom_test, resultat_attendu, expr); \
    }

// SOUS-SUITE DE TESTS : LES TUILES
void executer_tests_tuiles() {
    printf("\n=== EXECUTION DE LA SUITE : MODULE TUILES ===\n");

    // Test 1 : Pivot
    Tuile t;
    t.haut = TERRAIN_VILLE; t.bas = TERRAIN_PRE; t.gauche = TERRAIN_ROUTE; t.droite = TERRAIN_ROUTE;
    tuile_pivoter_horaire(&t) ;
    
    EXPECT_EQUAL(t.haut, TERRAIN_ROUTE, "Pivot : Le haut doit devenir la gauche");
    EXPECT_EQUAL(t.droite, TERRAIN_VILLE, "Pivot : La droite doit devenir le haut");
    EXPECT_EQUAL(t.bas, TERRAIN_ROUTE, "Pivot : Le bas doit devenir la droite");
    EXPECT_EQUAL(t.gauche, TERRAIN_PRE, "Pivot : La gauche doit devenir le bas");

    // Test 2 : Compatibilité des terrains (La règle Blason/Ville)
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_PRE, TERRAIN_PRE), 1, "Compatibilite : Pre et Pre = OK");
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_ROUTE, TERRAIN_PRE), 0, "Compatibilite : Route et Pre = FAIL");
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_VILLE, TERRAIN_BLASON), 1, "Compatibilite : Ville et Blason = OK");
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_BLASON, TERRAIN_VILLE), 1, "Compatibilite : Blason et Ville = OK");
}

int main() {
    printf("\n=============================================\n");
    printf("   DEMARRAGE DES TESTS AUTOMATISES CARCASSONNE  \n");
    printf("=============================================\n");

    // Appeler ici toutes les suites de tests
    executer_tests_tuiles();
    
    // Bilan final
    printf("\n=============================================\n");
    if (tests_reussis == tests_totaux) {
        printf("\033[1;32mTOUS LES TESTS SONT PASSES (%d/%d)\033[0m\n", tests_reussis, tests_totaux);
    } else {
        printf("\033[1;31mECHECS DETECTES (%d/%d tests reussis)\033[0m\n", tests_reussis, tests_totaux);
    }
    printf("=============================================\n\n");

    return (tests_reussis == tests_totaux) ? 0 : 1;
}