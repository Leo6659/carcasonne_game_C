#include <stdlib.h>

#include "model/pioche.h"
#include "model/tuile_parseur.h"
#include "model/tuile_operations.h"

Pioche* init_pioche(const char* chemin_csv) {
    Pioche* p = (Pioche*)malloc(sizeof(Pioche));
    if (p == NULL) return NULL;

    parser_charger_tuiles_csv(chemin_csv, p->tuiles);
    tuile_melanger_tableau(p->tuiles);
    p->index_sommet = 0;
    return p;
}

Tuile* piocher_tuile(Pioche* p) {
    if (pioche_est_vide(p)) return NULL;
    return &p->tuiles[p->index_sommet++];
}

int pioche_est_vide(const Pioche* p) {
    return (p == NULL) || (p->index_sommet >= NB_TUILES_TOTAL);
}

int pioche_nb_restantes(const Pioche* p) {
    if (p == NULL) return 0;
    return NB_TUILES_TOTAL - p->index_sommet;
}

void detruire_pioche(Pioche** p) {
    if (p == NULL || *p == NULL) return;
    free(*p);
    *p = NULL;
}
