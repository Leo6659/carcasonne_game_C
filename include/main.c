#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game_structures.h"
#include "tuile_parseur.h"        // Nouveaux noms
#include "tuile_operations.h"
#include "tuile_validation.h"

// Fonction utilitaire UNIQUEMENT pour l'affichage console
char terrain_vers_char(TypeTerrain t) {
    switch(t) {
        case TERRAIN_VILLAGE: return 'v';
        case TERRAIN_VILLE: return 'V';
        case TERRAIN_PRE: return 'P';
        case TERRAIN_ROUTE: return 'R';
        case TERRAIN_BLASON: return 'B';
        case TERRAIN_ABBAYE: return 'A';
        default: return '?';
    }
}

int main() {
    srand(time(NULL)); // Initialisation de l'aléatoire UNE SEULE FOIS ici

    Tuile* T = (Tuile*)malloc(NB_TUILES_TOTAL * sizeof(Tuile));
    if (T == NULL) return 1; // Sécurité allocation

    // Nouveau nom de fonction et champs
    parser_charger_tuiles_csv("tuiles_base_simplifiees.csv", T);
    
    for (int i = 0; i < NB_TUILES_TOTAL; i++) {
        printf("%2d H %c, B %c, G %c, D %c, C %c\n", i, 
               terrain_vers_char(T[i].haut), 
               terrain_vers_char(T[i].bas), 
               terrain_vers_char(T[i].gauche), 
               terrain_vers_char(T[i].droite), 
               terrain_vers_char(T[i].centre));
    }
    
    tuile_melanger_tableau(T); // Nouveau nom
    printf("\n===========================================\n");
    printf("            APRES MELANGE\n");
    printf("===========================================\n");
    
    for (int i = 0; i < 5; i++) { // J'en affiche que 5 pour pas spammer la console
        printf("%2d H %c, B %c, G %c, D %c, C %c\n", i, 
               terrain_vers_char(T[i].haut), 
               terrain_vers_char(T[i].bas), 
               terrain_vers_char(T[i].gauche), 
               terrain_vers_char(T[i].droite), 
               terrain_vers_char(T[i].centre));
    }
    
    printf("\n===========================================\n");
    printf("   TEST DE ROTATION SUR LA TUILE 2\n");
    printf("===========================================\n");
    printf("   %c\n%c  %c  %c\n   %c\n", 
           terrain_vers_char(T[2].haut), 
           terrain_vers_char(T[2].gauche), 
           terrain_vers_char(T[2].centre), 
           terrain_vers_char(T[2].droite), 
           terrain_vers_char(T[2].bas));
    
    tuile_pivoter_horaire(&T[2]); // Nouveau nom
    printf("\n--- APRES PIVOT ---\n");
    printf("   %c\n%c  %c  %c\n   %c\n", 
           terrain_vers_char(T[2].haut), 
           terrain_vers_char(T[2].gauche), 
           terrain_vers_char(T[2].centre), 
           terrain_vers_char(T[2].droite), 
           terrain_vers_char(T[2].bas));

    free(T); // Libérer la mémoire à la fin
    return 0;
}