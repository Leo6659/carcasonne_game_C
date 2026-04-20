#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "model/game_structures.h"
#include "model/tuile_parseur.h"
#include "model/tuile_operations.h"
#include "model/tuile_validation.h"
#include "pioche.h"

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

static Tuile tuile_make5(TypeTerrain h, TypeTerrain b, TypeTerrain g, TypeTerrain d, TypeTerrain c) {
    Tuile t = tuile_make(h, b, g, d);
    t.centre = c;
    return t;
}

// Fonction non exposée dans un header : utilisée ici pour les tests unitaires d'ID
int attribuer_id_a_tuile(Tuile tuile);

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

// SOUS-SUITE DE TESTS : PIOCHE
void executer_tests_pioche() {
    printf("\n=== EXECUTION DE LA SUITE : MODULE PIOCHE ===\n");

    Pioche* p = init_pioche("data/tuiles_base_simplifiees.csv");
    EXPECT_EQUAL(p != NULL, 1, "Pioche : init_pioche retourne non-NULL");

    if (p == NULL) return;

    EXPECT_EQUAL(pioche_nb_restantes(p), NB_TUILES_TOTAL, "Pioche : nb restantes = 72 apres init");
    EXPECT_EQUAL(pioche_est_vide(p), 0, "Pioche : pas vide apres init");

    // On pioche 72 tuiles et on vérifie que les bords ne sont pas INCONNU
    for (int i = 0; i < NB_TUILES_TOTAL; i++) {
        Tuile* t = piocher_tuile(p);
        EXPECT_EQUAL(t != NULL, 1, "Pioche : piocher_tuile retourne non-NULL (tant qu'il reste)");
        if (t == NULL) continue;

        EXPECT_EQUAL(t->haut != TERRAIN_INCONNU, 1, "Pioche : haut != INCONNU");
        EXPECT_EQUAL(t->bas != TERRAIN_INCONNU, 1, "Pioche : bas != INCONNU");
        EXPECT_EQUAL(t->gauche != TERRAIN_INCONNU, 1, "Pioche : gauche != INCONNU");
        EXPECT_EQUAL(t->droite != TERRAIN_INCONNU, 1, "Pioche : droite != INCONNU");
    }

    EXPECT_EQUAL(pioche_est_vide(p), 1, "Pioche : vide apres 72 pioches");
    EXPECT_EQUAL(piocher_tuile(p) == NULL, 1, "Pioche : piocher sur vide retourne NULL");

    detruire_pioche(&p);
    EXPECT_EQUAL(p == NULL, 1, "Pioche : detruire_pioche met le pointeur a NULL");
}

// SOUS-SUITE DE TESTS : ROTATION
void executer_tests_rotation() {
    printf("\n=== EXECUTION DE LA SUITE : MODULE ROTATION ===\n");

    Tuile t0 = tuile_make5(TERRAIN_VILLE, TERRAIN_PRE, TERRAIN_ROUTE, TERRAIN_BLASON, TERRAIN_PRE);
    Tuile t = t0;
    for (int i = 0; i < 4; i++) tuile_pivoter_horaire(&t);
    EXPECT_EQUAL(t.haut, t0.haut, "Rotation : 4 pivots => haut identique");
    EXPECT_EQUAL(t.bas, t0.bas, "Rotation : 4 pivots => bas identique");
    EXPECT_EQUAL(t.gauche, t0.gauche, "Rotation : 4 pivots => gauche identique");
    EXPECT_EQUAL(t.droite, t0.droite, "Rotation : 4 pivots => droite identique");
    EXPECT_EQUAL(t.centre, t0.centre, "Rotation : 4 pivots => centre identique");

    Tuile tout_pre = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    Tuile tout_pre_rot = tout_pre;
    tuile_pivoter_horaire(&tout_pre_rot);
    EXPECT_EQUAL(tout_pre_rot.haut, tout_pre.haut, "Rotation : tout PRE inchangé (haut)");
    EXPECT_EQUAL(tout_pre_rot.bas, tout_pre.bas, "Rotation : tout PRE inchangé (bas)");
    EXPECT_EQUAL(tout_pre_rot.gauche, tout_pre.gauche, "Rotation : tout PRE inchangé (gauche)");
    EXPECT_EQUAL(tout_pre_rot.droite, tout_pre.droite, "Rotation : tout PRE inchangé (droite)");
    EXPECT_EQUAL(tout_pre_rot.centre, tout_pre.centre, "Rotation : tout PRE inchangé (centre)");

    // TODO: Quand tuile_pivoter_antihoraire sera implémentée, ajouter :
    // tuile_pivoter_horaire(&t);
    // tuile_pivoter_antihoraire(&t);
    // EXPECT_EQUAL(..., ..., "Rotation : horaire puis antihoraire => tuile initiale");
}

// SOUS-SUITE DE TESTS : ID TUILE
void executer_tests_id_tuile() {
    printf("\n=== EXECUTION DE LA SUITE : MODULE ID TUILE ===\n");

    Tuile tout_blason = tuile_make5(TERRAIN_BLASON, TERRAIN_BLASON, TERRAIN_BLASON, TERRAIN_BLASON, TERRAIN_BLASON);
    EXPECT_EQUAL(attribuer_id_a_tuile(tout_blason), 3, "ID : tout BLASON => 3");

    Tuile abbaye_route = tuile_make5(TERRAIN_ABBAYE, TERRAIN_ROUTE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    EXPECT_EQUAL(attribuer_id_a_tuile(abbaye_route), 1, "ID : abbaye haut + route bas => 1");

    Tuile abbaye_pre = tuile_make5(TERRAIN_ABBAYE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    EXPECT_EQUAL(attribuer_id_a_tuile(abbaye_pre), 2, "ID : abbaye haut + pre partout => 2");

    Tuile ville_pre = tuile_make5(TERRAIN_VILLE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    EXPECT_EQUAL(attribuer_id_a_tuile(ville_pre), 5, "ID : ville haut + pre ailleurs => 5");

    Tuile tout_pre = tuile_make5(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    EXPECT_EQUAL(attribuer_id_a_tuile(tout_pre), 22, "ID : pre partout => 22");

    // Intégration partielle : une tuile reconnue seulement après rotation via parser_charger_tuiles_csv
    // On crée un CSV de 72 tuiles : la première est une tuile ID 10 tournée (non reconnue),
    // les 71 suivantes sont des tuiles tout-PRE (ID 22).
    const char* tmp_csv = "data/__tmp_test_tuiles.csv";
    FILE* f = fopen(tmp_csv, "w");
    EXPECT_EQUAL(f != NULL, 1, "ID : creation CSV temporaire");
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
        EXPECT_EQUAL(pile[0].id, 10, "ID : parser trouve ID apres rotation (tuile 0 => 10)");
        remove(tmp_csv);
    }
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
    EXPECT_EQUAL(validation_placement_autorise(grille, &centre, cx, cy, 0), 0, "Placement : tuile isolee => interdit");

    // 5) placement autorisé : une voisine compatible => OK
    grille_reset(grille);
    centre = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    haut_ok = tuile_make(TERRAIN_ROUTE, TERRAIN_PRE, TERRAIN_ROUTE, TERRAIN_ROUTE);
    grille[cx][cy + 1] = &haut_ok;
    EXPECT_EQUAL(validation_placement_autorise(grille, &centre, cx, cy, 0), 1, "Placement : 1 voisine compatible => OK");

    // 6) placement autorisé : une voisine incompatible => FAIL
    haut_ok.bas = TERRAIN_ROUTE;
    EXPECT_EQUAL(validation_placement_autorise(grille, &centre, cx, cy, 0), 0, "Placement : 1 voisine incompatible => FAIL");

    // 7) placement autorisé : plusieurs voisines dont une incompatible => FAIL
    haut_ok.bas = TERRAIN_PRE; // re-rend le haut OK
    Tuile droite_ok = tuile_make(TERRAIN_ROUTE, TERRAIN_ROUTE, TERRAIN_PRE, TERRAIN_ROUTE);
    grille[cx + 1][cy] = &droite_ok;
    EXPECT_EQUAL(validation_placement_autorise(grille, &centre, cx, cy, 0), 1, "Placement : 2 voisines compatibles => OK");

    droite_ok.gauche = TERRAIN_ROUTE; // centre.droite=PRE vs droite.gauche=ROUTE => incompatible
    EXPECT_EQUAL(validation_placement_autorise(grille, &centre, cx, cy, 0), 0, "Placement : une incompatibilite => FAIL");

    // 8) exception Ville/Blason
    grille_reset(grille);
    centre = tuile_make(TERRAIN_BLASON, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    Tuile voisin_ville = tuile_make(TERRAIN_PRE, TERRAIN_VILLE, TERRAIN_PRE, TERRAIN_PRE);
    grille[cx][cy + 1] = &voisin_ville; // centre.haut=BLASON vs voisin.bas=VILLE => OK via exception
    EXPECT_EQUAL(validation_placement_autorise(grille, &centre, cx, cy, 0), 1, "Placement : Blason/Ville => OK");

    // 9) cas limite : coin de grille, pas de voisins => isolee (donc placement interdit)
    grille_reset(grille);
    Tuile coin = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    EXPECT_EQUAL(validation_tuile_est_isolee(grille, 0, 0), 1, "Isolee : coin sans voisins => isolee");
    EXPECT_EQUAL(validation_placement_autorise(grille, &coin, 0, 0, 0), 0, "Placement : coin isole => interdit");

    // 10) case déjà occupée : placement interdit
    grille_reset(grille);
    Tuile occupee = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    Tuile a_poser = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    grille[cx][cy] = &occupee;
    EXPECT_EQUAL(validation_placement_autorise(grille, &a_poser, cx, cy, 0), 0, "Placement : case deja occupee => interdit");

    // 11) compatibilités supplémentaires
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_INCONNU, TERRAIN_PRE), 0, "Compatibilite : INCONNU vs PRE = FAIL");
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_BLASON, TERRAIN_BLASON), 1, "Compatibilite : BLASON vs BLASON = OK");
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_ROUTE, TERRAIN_VILLE), 0, "Compatibilite : ROUTE vs VILLE = FAIL");
    EXPECT_EQUAL(terrains_sont_compatibles(TERRAIN_VILLE, TERRAIN_PRE), 0, "Compatibilite : VILLE vs PRE = FAIL");

    // 12) première tuile : autorisée sur grille vide
    grille_reset(grille);
    Tuile premiere = tuile_make(TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE, TERRAIN_PRE);
    EXPECT_EQUAL(validation_placement_autorise(grille, &premiere, cx, cy, 1), 1, "Placement : premiere tuile (est_premiere_tuile=1) => OK");
}

int main() {
    printf("\n=============================================\n");
    printf("   DEMARRAGE DES TESTS AUTOMATISES CARCASSONNE  \n");
    printf("=============================================\n");

    // Appeler ici toutes les suites de tests
    executer_tests_tuiles();
    executer_tests_validation();
    executer_tests_pioche();
    executer_tests_rotation();
    executer_tests_id_tuile();
    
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