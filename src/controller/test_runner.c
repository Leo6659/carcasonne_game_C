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

// SOUS-SUITE DE TESTS : VALIDATION DE PLACEMENT
void executer_tests_validation() {
    printf("\n=== EXECUTION DE LA SUITE : MODULE VALIDATION ===\n");

    static Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE];
    grille_reset(grille);

    // On place nos tuiles au centre pour éviter les bords, sauf dans les tests dédiés.
    const int cx = 10;
    const int cy = 10;

    Tuile centre = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    grille[cx][cy] = &centre;

    // 1) isolation
    EXPECT_EQUAL(validation_tuile_est_isolee(grille, cx, cy), 1, "Isolee : aucune tuile adjacente => isolee");

    Tuile haut_ok = tuile_make(TERRAIN_PRE, TERRAIN_ROUTE, TERRAIN_ROUTE, TERRAIN_ROUTE);
    grille[cx][cy + 1] = &haut_ok;
    EXPECT_EQUAL(validation_tuile_est_isolee(grille, cx, cy), 0, "Isolee : 1 voisine => non isolee");

    // 2) bords individuels (avec voisine au-dessus)
    // centre.haut (= PRE) doit matcher haut_ok.bas (= ROUTE) => incompatible
    EXPECT_EQUAL(validation_bord_haut(grille, cx, cy), 0, "Bord haut : terrain incompatible => FAIL");

    haut_ok.bas = TERRAIN_PRE;
    EXPECT_EQUAL(validation_bord_haut(grille, cx, cy), 1, "Bord haut : terrain compatible => OK");

    // 3) bords individuels : case vide => OK
    EXPECT_EQUAL(validation_bord_bas(grille, cx, cy), 1, "Bord bas : pas de voisine => OK");
    EXPECT_EQUAL(validation_bord_gauche(grille, cx, cy), 1, "Bord gauche : pas de voisine => OK");
    EXPECT_EQUAL(validation_bord_droite(grille, cx, cy), 1, "Bord droite : pas de voisine => OK");

    // 4) placement autorisé : isolée => interdit
    grille_reset(grille);
    grille[cx][cy] = &centre;
    EXPECT_EQUAL(validation_placement_autorise(grille, cx, cy), 0, "Placement : tuile isolee => interdit");

    // 5) placement autorisé : une voisine compatible => OK
    grille_reset(grille);
    centre = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    grille[cx][cy] = &centre;
    haut_ok = tuile_make(TERRAIN_ROUTE, TERRAIN_PRE, TERRAIN_ROUTE, TERRAIN_ROUTE);
    grille[cx][cy + 1] = &haut_ok;
    EXPECT_EQUAL(validation_placement_autorise(grille, cx, cy), 1, "Placement : 1 voisine compatible => OK");

    // 6) placement autorisé : une voisine incompatible => FAIL
    haut_ok.bas = TERRAIN_ROUTE;
    EXPECT_EQUAL(validation_placement_autorise(grille, cx, cy), 0, "Placement : 1 voisine incompatible => FAIL");

    // 7) placement autorisé : plusieurs voisines dont une incompatible => FAIL
    haut_ok.bas = TERRAIN_PRE; // re-rend le haut OK
    Tuile droite_ok = tuile_make(TERRAIN_ROUTE, TERRAIN_ROUTE, TERRAIN_PRE, TERRAIN_ROUTE);
    grille[cx + 1][cy] = &droite_ok;
    EXPECT_EQUAL(validation_placement_autorise(grille, cx, cy), 1, "Placement : 2 voisines compatibles => OK");

    droite_ok.gauche = TERRAIN_ROUTE; // centre.droite=PRE vs droite.gauche=ROUTE => incompatible
    EXPECT_EQUAL(validation_placement_autorise(grille, cx, cy), 0, "Placement : une incompatibilite => FAIL");

    // 8) exception Ville/Blason
    grille_reset(grille);
    centre = tuile_make(TERRAIN_BLASON, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    grille[cx][cy] = &centre;
    Tuile voisin_ville = tuile_make(TERRAIN_PRE, TERRAIN_VILLE, TERRAIN_PRE, TERRAIN_PRE);
    grille[cx][cy + 1] = &voisin_ville; // centre.haut=BLASON vs voisin.bas=VILLE => OK via exception
    EXPECT_EQUAL(validation_placement_autorise(grille, cx, cy), 1, "Placement : Blason/Ville => OK");

    // 9) cas limite : coin de grille, pas de voisins => isolee (donc placement interdit)
    grille_reset(grille);
    Tuile coin = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    grille[0][0] = &coin;
    EXPECT_EQUAL(validation_tuile_est_isolee(grille, 0, 0), 1, "Isolee : coin sans voisins => isolee");
    EXPECT_EQUAL(validation_placement_autorise(grille, 0, 0), 0, "Placement : coin isole => interdit");
}

int main() {
    printf("\n=============================================\n");
    printf("   DEMARRAGE DES TESTS AUTOMATISES CARCASSONNE  \n");
    printf("=============================================\n");

    // Appeler ici toutes les suites de tests
    executer_tests_tuiles();
    executer_tests_validation();
    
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