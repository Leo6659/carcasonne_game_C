#include "tests/test_utils.h"
#include "tests/tuile/test_tuile_compatibilite.h"
#include "tests/tuile/test_tuile_rotation.h"
#include "tests/tuile/test_tuile_id.h"
#include "tests/tuile/test_tuile_validation.h"
#include "tests/tuile/test_tuile_pioche.h"
#include "tests/plateau/test_plateau.h"
#include "tests/meeple/test_meeple.h"
#include "tests/zones/test_zones.h"

int main(void) {
    TestResult total = (TestResult){0, 0};
    TestResult resultat_suite;

    printf("=============================================\n");
    printf("   CARCASSONNE - TESTS AUTOMATISES\n");
    printf("=============================================\n");

    printf("\n--- MODULE : TUILE ---\n");

    resultat_suite = run_suite_tuile_compatibilite();
    afficher_bilan_suite("tuile_compatibilite", resultat_suite);
    total = combiner_resultats(total, resultat_suite);

    resultat_suite = run_suite_tuile_rotation();
    afficher_bilan_suite("tuile_rotation", resultat_suite);
    total = combiner_resultats(total, resultat_suite);

    resultat_suite = run_suite_tuile_id();
    afficher_bilan_suite("tuile_id", resultat_suite);
    total = combiner_resultats(total, resultat_suite);

    resultat_suite = run_suite_tuile_validation();
    afficher_bilan_suite("tuile_validation", resultat_suite);
    total = combiner_resultats(total, resultat_suite);

    resultat_suite = run_suite_tuile_pioche();
    afficher_bilan_suite("tuile_pioche", resultat_suite);
    total = combiner_resultats(total, resultat_suite);

    printf("\n--- MODULE : PLATEAU ---\n");

    resultat_suite = run_suite_plateau();
    afficher_bilan_suite("plateau", resultat_suite);
    total = combiner_resultats(total, resultat_suite);

    printf("\n--- MODULE : MEEPLE ---\n");

    resultat_suite = run_suite_meeple();
    afficher_bilan_suite("meeple", resultat_suite);
    total = combiner_resultats(total, resultat_suite);

    printf("\n--- MODULE : ZONES ---\n");

    resultat_suite = run_suite_zones();
    afficher_bilan_suite("zones", resultat_suite);
    total = combiner_resultats(total, resultat_suite);

    printf("=============================================\n");
    if (total.reussis == total.totaux) {
        printf("\033[1;32mTOTAL : %d/%d tests passes\033[0m\n", total.reussis, total.totaux);
    } else {
        printf("\033[1;31mTOTAL : %d/%d tests passes\033[0m\n", total.reussis, total.totaux);
    }
    printf("=============================================\n");

    return (total.reussis == total.totaux) ? 0 : 1;
}
