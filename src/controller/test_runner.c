#include <stdio.h>

#include "tests/test_utils.h"

int main() {
    // Runner minimal : les suites sont maintenant dans tests/tuile/*
    printf("\n=============================================\n");
    printf("   DEMARRAGE DES TESTS AUTOMATISES CARCASSONNE  \n");
    printf("=============================================\n");

    // Ces fonctions sont fournies par les fichiers dans tests/tuile/
    TestResult run_suite_tuile_compatibilite(void);
    TestResult run_suite_tuile_rotation(void);
    TestResult run_suite_tuile_id(void);
    TestResult run_suite_tuile_validation(void);
    TestResult run_suite_tuile_pioche(void);

    TestResult total = (TestResult){0, 0};

    printf("\n=== EXECUTION DES SUITES : TUILES ===\n");
    TestResult r;

    r = run_suite_tuile_rotation();
    afficher_bilan_suite("tuile_rotation", r);
    total = combiner_resultats(total, r);

    r = run_suite_tuile_compatibilite();
    afficher_bilan_suite("tuile_compatibilite", r);
    total = combiner_resultats(total, r);

    r = run_suite_tuile_id();
    afficher_bilan_suite("tuile_id", r);
    total = combiner_resultats(total, r);

    r = run_suite_tuile_validation();
    afficher_bilan_suite("tuile_validation", r);
    total = combiner_resultats(total, r);

    r = run_suite_tuile_pioche();
    afficher_bilan_suite("tuile_pioche", r);
    total = combiner_resultats(total, r);

    printf("\n=============================================\n");
    if (total.reussis == total.totaux) {
        printf("\033[1;32mTOUS LES TESTS SONT PASSES (%d/%d)\033[0m\n", total.reussis, total.totaux);
    } else {
        printf("\033[1;31mECHECS DETECTES (%d/%d tests reussis)\033[0m\n", total.reussis, total.totaux);
    }
    printf("=============================================\n\n");

    return (total.reussis == total.totaux) ? 0 : 1;
}