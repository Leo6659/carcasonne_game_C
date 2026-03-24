#include <stddef.h>
#include "verif_tuiles.h"

int voisin_NULL(Tuile* current[143][143], int x, int y) {
    return (current[x+1][y] == NULL &&
            current[x][y+1] == NULL &&
            current[x][y-1] == NULL &&
            current[x-1][y] == NULL);
}

int verif_haut(Tuile* current[143][143], int x, int y) {
    if (y + 1 >= 143 || current[x][y+1] == NULL) return 1;
    char mon_haut = current[x][y]->H;
    char son_bas = current[x][y+1]->B;
    if ((mon_haut == 'B' && son_bas == 'V') || (mon_haut == 'V' && son_bas == 'B')) return 1;
    return mon_haut == son_bas;
}

int verif_bas(Tuile* current[143][143], int x, int y) {
    if (y - 1 < 0 || current[x][y-1] == NULL) return 1;
    char mon_bas = current[x][y]->B;
    char son_haut = current[x][y-1]->H;
    if ((mon_bas == 'B' && son_haut == 'V') || (mon_bas == 'V' && son_haut == 'B')) return 1;
    return mon_bas == son_haut;
}

int verif_gauche(Tuile* current[143][143], int x, int y) {
    if (x - 1 < 0 || current[x-1][y] == NULL) return 1;
    char ma_gauche = current[x][y]->G;
    char sa_droite = current[x-1][y]->D;
    if ((ma_gauche == 'B' && sa_droite == 'V') || (ma_gauche == 'V' && sa_droite == 'B')) return 1;
    return ma_gauche == sa_droite;
}

int verif_droite(Tuile* current[143][143], int x, int y) {
    if (x + 1 >= 143 || current[x+1][y] == NULL) return 1;
    char ma_droite = current[x][y]->D;
    char sa_gauche = current[x+1][y]->G;
    if ((ma_droite == 'B' && sa_gauche == 'V') || (ma_droite == 'V' && sa_gauche == 'B')) return 1;
    return ma_droite == sa_gauche;
}

int adjacent_correspondant(Tuile* current[143][143], int x, int y) {
    return (verif_haut(current, x, y) &&
            verif_bas(current, x, y) &&
            verif_gauche(current, x, y) &&
            verif_droite(current, x, y));
} // pour moi ca ne marche pas car là si seulement un des voisins est NULL on ne peut pas placer la tuile
// enlève le ||current[][] == NULL de ton garde-fou qui return 1, et met dans adjecent_correspondant && !voisin_NULL, c'est à ça qu'elle sert.