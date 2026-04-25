#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include <stdio.h>

typedef struct {
    int reussis;
    int totaux;
} TestResult;

#ifdef VERBOSE
#define EXPECT_EQUAL(expr, attendu, nom, res)                                  \
    do {                                                                       \
        int _obtenu = (int)(expr);                                             \
        int _attendu = (int)(attendu);                                         \
        (res)->totaux++;                                                       \
        if (_obtenu == _attendu) {                                             \
            (res)->reussis++;                                                  \
            printf("  [ \033[1;32mOK\033[0m ] %s\n", (nom));                   \
        } else {                                                               \
            printf("  [\033[1;31mFAIL\033[0m] %s (Attendu: %d, Obtenu: %d)\n", \
                   (nom), _attendu, _obtenu);                                  \
        }                                                                      \
    } while (0)
#else
#define EXPECT_EQUAL(expr, attendu, nom, res) \
    do {                                      \
        int _obtenu = (int)(expr);            \
        int _attendu = (int)(attendu);        \
        (void)(nom);                          \
        (res)->totaux++;                      \
        if (_obtenu == _attendu) {            \
            (res)->reussis++;                 \
        }                                     \
    } while (0)
#endif

static inline void afficher_bilan_suite(const char* nom_suite, TestResult res) {
    if (res.totaux == 0) {
        printf("  %s : 0/0\n", nom_suite);
        return;
    }

    if (res.reussis == res.totaux) {
        printf("  \033[1;32m%s : %d/%d\033[0m\n", nom_suite, res.reussis, res.totaux);
    } else {
        printf("  \033[1;31m%s : %d/%d\033[0m\n", nom_suite, res.reussis, res.totaux);
    }
}

static inline TestResult combiner_resultats(TestResult a, TestResult b) {
    TestResult r;
    r.reussis = a.reussis + b.reussis;
    r.totaux = a.totaux + b.totaux;
    return r;
}

#endif // TEST_UTILS_H
