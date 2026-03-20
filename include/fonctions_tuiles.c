#include <stdlib.h>
#include "fonctions_tuiles.h"

void melanger_tuiles(Tuile* t) {
    // Le srand() a été retiré d'ici pour être mis dans le main()
    for (int i = 70; i > 0; i--) {
        int j = rand() % (i + 1);
        Tuile tmp = t[i]; 
        t[i] = t[j];
        t[j] = tmp;
    }
}

void pivot(Tuile* t) {
    char tmp = t->B;
    t->B = t->D;
    t->D = t->H;
    t->H = t->G;
    t->G = tmp;
}