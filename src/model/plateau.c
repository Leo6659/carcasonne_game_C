#include <stdlib.h>
#include <string.h>

#include "model/game_structures.h"
#include "model/plateau.h"

Plateau* init_plateau() {
    Plateau* plateau_jeu = (Plateau*)malloc(sizeof(Plateau));
    if (plateau_jeu == NULL) return NULL;

    memset(plateau_jeu->grille, 0, sizeof(plateau_jeu->grille));
    return plateau_jeu;
}

void desallouer_plateau(Plateau** plateau_jeu) {
    if (plateau_jeu == NULL || *plateau_jeu == NULL) return;

    free(*plateau_jeu);
    *plateau_jeu = NULL;
}

int plateau_log_vers_idx(int coord_logique) {
    return coord_logique + PLATEAU_OFFSET;
}

int plateau_coordonnees_valides(int x, int y) {
    int i = plateau_log_vers_idx(y);
    int j = plateau_log_vers_idx(x);

    return (i >= 0 && i < TAILLE_GRILLE && j >= 0 && j < TAILLE_GRILLE);
}

int plateau_case_est_libre(const Plateau* p, int x, int y) {
    if (p == NULL || !plateau_coordonnees_valides(x, y)) return 0;
    return p->grille[plateau_log_vers_idx(y)][plateau_log_vers_idx(x)] == NULL;
}

int plateau_placer_tuile(Plateau* p, Tuile* t, int x, int y) {
    int idx_y;
    int idx_x;

    if (p == NULL || t == NULL) return 0;
    if (!plateau_coordonnees_valides(x, y)) return 0;
    if (!plateau_case_est_libre(p, x, y)) return 0;

    idx_y = plateau_log_vers_idx(y);
    idx_x = plateau_log_vers_idx(x);
    p->grille[idx_y][idx_x] = t;
    return 1;
}

Tuile* plateau_get_tuile(const Plateau* p, int x, int y) {
    if (p == NULL || !plateau_coordonnees_valides(x, y)) return NULL;
    return p->grille[plateau_log_vers_idx(y)][plateau_log_vers_idx(x)];
}

void plateau_get_voisins(const Plateau* p, int x, int y, Tuile* voisins[4]) {
    if (voisins == NULL) return;

    voisins[0] = plateau_get_tuile(p, x, y + 1);
    voisins[1] = plateau_get_tuile(p, x, y - 1);
    voisins[2] = plateau_get_tuile(p, x - 1, y);
    voisins[3] = plateau_get_tuile(p, x + 1, y);
}

void plateau_get_voisins_8(const Plateau* p, int x, int y, Tuile* voisins[8]) {
    if (voisins == NULL) return;

    voisins[0] = plateau_get_tuile(p, x, y + 1);
    voisins[1] = plateau_get_tuile(p, x, y - 1);
    voisins[2] = plateau_get_tuile(p, x - 1, y);
    voisins[3] = plateau_get_tuile(p, x + 1, y);
    voisins[4] = plateau_get_tuile(p, x - 1, y + 1);
    voisins[5] = plateau_get_tuile(p, x + 1, y + 1);
    voisins[6] = plateau_get_tuile(p, x - 1, y - 1);
    voisins[7] = plateau_get_tuile(p, x + 1, y - 1);
}

int plateau_nb_tuiles_posees(const Plateau* p) {
    int nb_tuiles = 0;

    if (p == NULL) return 0;

    for (int i = 0; i < TAILLE_GRILLE; i++) {
        for (int j = 0; j < TAILLE_GRILLE; j++) {
            if (p->grille[i][j] != NULL) {
                nb_tuiles++;
            }
        }
    }

    return nb_tuiles;
}

int plateau_get_cases_jouables(const Plateau* p, Coord2D* cases, int capacite_max) {
    int count = 0;

    if (p == NULL || cases == NULL || capacite_max <= 0) return 0;

    for (int i = 0; i < TAILLE_GRILLE; i++) {
        for (int j = 0; j < TAILLE_GRILLE; j++) {
            int voisin_i[4] = {i + 1, i - 1, i, i};
            int voisin_j[4] = {j, j, j - 1, j + 1};

            if (p->grille[i][j] == NULL) continue;

            for (int k = 0; k < 4; k++) {
                int deja_present = 0;
                int x_logique;
                int y_logique;

                if (voisin_i[k] < 0 || voisin_i[k] >= TAILLE_GRILLE ||
                    voisin_j[k] < 0 || voisin_j[k] >= TAILLE_GRILLE) {
                    continue;
                }

                if (p->grille[voisin_i[k]][voisin_j[k]] != NULL) continue;

                x_logique = voisin_j[k] - PLATEAU_OFFSET;
                y_logique = voisin_i[k] - PLATEAU_OFFSET;

                for (int n = 0; n < count; n++) {
                    if (cases[n].x == x_logique && cases[n].y == y_logique) {
                        deja_present = 1;
                        break;
                    }
                }

                if (deja_present) continue;
                if (count >= capacite_max) return count;

                cases[count].x = x_logique;
                cases[count].y = y_logique;
                count++;
            }
        }
    }

    return count;
}
