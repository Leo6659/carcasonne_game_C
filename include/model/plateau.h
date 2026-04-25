#ifndef MODEL_PLATEAU_H
#define MODEL_PLATEAU_H

#include "model/game_structures.h"

#define PLATEAU_OFFSET (TAILLE_GRILLE / 2)

typedef struct {
    int x;
    int y;
} Coord2D;

Plateau* init_plateau(void);
void desallouer_plateau(Plateau** plateau_jeu);
int plateau_log_vers_idx(int coord_logique);
int plateau_coordonnees_valides(int x, int y);
int plateau_case_est_libre(const Plateau* p, int x, int y);
int plateau_placer_tuile(Plateau* p, Tuile* t, int x, int y);
Tuile* plateau_get_tuile(const Plateau* p, int x, int y);
void plateau_get_voisins(const Plateau* p, int x, int y, Tuile* voisins[4]);
void plateau_get_voisins_8(const Plateau* p, int x, int y, Tuile* voisins[8]);
int plateau_nb_tuiles_posees(const Plateau* p);
int plateau_get_cases_jouables(const Plateau* p, Coord2D* cases, int capacite_max);

#endif // MODEL_PLATEAU_H
