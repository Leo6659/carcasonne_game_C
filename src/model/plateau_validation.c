#include <stddef.h>

#include "model/game_structures.h"
#include "model/tuile_validation.h"
#include "model/plateau.h"
#include "model/plateau_validation.h"

int plateau_placement_autorise(const Plateau* p, const Tuile* t,
                               int x, int y, int est_premiere_tuile) {
    Tuile* voisins[4];
    int a_un_voisin = 0;

    if (t == NULL) return 0;
    if (est_premiere_tuile) return 1;
    if (!plateau_case_est_libre(p, x, y)) return 0;

    plateau_get_voisins(p, x, y, voisins);

    for (int i = 0; i < 4; i++) {
        if (voisins[i] != NULL) {
            a_un_voisin = 1;
            break;
        }
    }

    if (!a_un_voisin) return 0;

    if (voisins[0] != NULL &&
        !terrains_sont_compatibles(t->haut, voisins[0]->bas)) return 0;

    if (voisins[1] != NULL &&
        !terrains_sont_compatibles(t->bas, voisins[1]->haut)) return 0;

    if (voisins[2] != NULL &&
        !terrains_sont_compatibles(t->gauche, voisins[2]->droite)) return 0;

    if (voisins[3] != NULL &&
        !terrains_sont_compatibles(t->droite, voisins[3]->gauche)) return 0;

    return 1;
}
