#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include <stdio.h>

typedef struct {
    int reussis;
    int totaux;
} TestResult;

// EXPECT_EQUAL(expr, attendu, nom, res)
// - res doit être un pointeur vers TestResult (ex: &res)
#define EXPECT_EQUAL(expr, attendu, nom, res)                              \
    do {                                                                   \
        (res)->totaux++;                                                   \
        int _obtenu = (int)(expr);                                         \
        int _attendu = (int)(attendu);                                     \
        if (_obtenu == _attendu) {                                         \
            (res)->reussis++;                                              \
            printf("[ \033[1;32mOK\033[0m ] %-40s\n", (nom));              \
        } else {                                                           \
            printf("[\033[1;31mFAIL\033[0m] %-40s (Attendu: %d, Obtenu: %d)\n", \
                   (nom), _attendu, _obtenu);                              \
        }                                                                  \
    } while (0)

static inline void afficher_bilan_suite(const char* nom_suite, TestResult res) {
    if (res.totaux == 0) {
        printf("  %s : 0/0 tests passes\n", nom_suite);
        return;
    }

    if (res.reussis == res.totaux) {
        printf("  \033[1;32m%s : %d/%d tests passes\033[0m\n", nom_suite, res.reussis, res.totaux);
    } else {
        printf("  \033[1;31m%s : %d/%d tests passes\033[0m\n", nom_suite, res.reussis, res.totaux);
    }
}

static inline TestResult combiner_resultats(TestResult a, TestResult b) {
    TestResult r;
    r.reussis = a.reussis + b.reussis;
    r.totaux = a.totaux + b.totaux;
    return r;
}

#endif // TEST_UTILS_H
