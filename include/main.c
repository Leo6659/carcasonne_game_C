#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game_structures.h"
#include "lecteur_csv.h"
#include "fonctions_tuiles.h"
#include "verif_tuiles.h"

int main() {
    srand(time(NULL)); // Initialisation de l'aléatoire UNE SEULE FOIS ici

    Tuile* T = (Tuile*)malloc(72 * sizeof(Tuile));
    if (T == NULL) return 1; // Sécurité allocation

    parseur_csv("tuiles_base_simplifiees.csv", T);
    
    for (int i = 0; i < 72; i++) {
        printf("%d H %c, B %c, G %c, D %c, M %c\n", i, T[i].H, T[i].B, T[i].G, T[i].D, T[i].M);
    }
    
    melanger_tuiles(T);
    printf("===========================\n");
    
    for (int i = 0; i < 72; i++) {
        printf("%d H %c, B %c, G %c, D %c, M %c\n", i, T[i].H, T[i].B, T[i].G, T[i].D, T[i].M);
    }
    
    printf("===========================\n");
    printf("   %c\n%c  %c  %c\n   %c\n", T[2].H, T[2].G, T[2].M, T[2].D, T[2].B);
    
    pivot(&T[2]);
    printf("\n===========================\n");
    printf("   %c\n%c  %c  %c\n   %c\n", T[2].H, T[2].G, T[2].M, T[2].D, T[2].B);

    free(T); // Ne jamais oublier de libérer la mémoire à la fin !
    return 0;
}