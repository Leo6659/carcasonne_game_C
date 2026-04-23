#include "tests/test_utils.h"

#include "model/game_structures.h"
#include "model/pioche.h"

TestResult run_suite_tuile_pioche(void) {
    TestResult res = {0, 0};

    Pioche* p = init_pioche("data/tuiles_base_simplifiees.csv");
    EXPECT_EQUAL(p != NULL, 1, "Pioche : init_pioche retourne non-NULL", &res);

    if (p == NULL) return res;

    EXPECT_EQUAL(pioche_nb_restantes(p), NB_TUILES_TOTAL, "Pioche : nb restantes = 72 apres init", &res);
    EXPECT_EQUAL(pioche_est_vide(p), 0, "Pioche : pas vide apres init", &res);

    // On pioche 72 tuiles et on vérifie que les bords ne sont pas INCONNU
    for (int i = 0; i < NB_TUILES_TOTAL; i++) {
        Tuile* t = piocher_tuile(p);
        EXPECT_EQUAL(t != NULL, 1, "Pioche : piocher_tuile retourne non-NULL (tant qu'il reste)", &res);
        if (t == NULL) continue;

        EXPECT_EQUAL(t->haut != TERRAIN_INCONNU, 1, "Pioche : haut != INCONNU", &res);
        EXPECT_EQUAL(t->bas != TERRAIN_INCONNU, 1, "Pioche : bas != INCONNU", &res);
        EXPECT_EQUAL(t->gauche != TERRAIN_INCONNU, 1, "Pioche : gauche != INCONNU", &res);
        EXPECT_EQUAL(t->droite != TERRAIN_INCONNU, 1, "Pioche : droite != INCONNU", &res);
    }

    EXPECT_EQUAL(pioche_est_vide(p), 1, "Pioche : vide apres 72 pioches", &res);
    EXPECT_EQUAL(piocher_tuile(p) == NULL, 1, "Pioche : piocher sur vide retourne NULL", &res);

    detruire_pioche(&p);
    EXPECT_EQUAL(p == NULL, 1, "Pioche : detruire_pioche met le pointeur a NULL", &res);

    return res;
}

