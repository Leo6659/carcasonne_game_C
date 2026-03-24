#include <stdio.h>
#include <string.h>
#include "lecteur_csv.h"

char lettre(char* c) {
    if (!strcmp(c, "village")) return 'v';
    if (!strcmp(c, "ville")) return 'V';
    if (!strcmp(c, "pre")) return 'P';
    if (!strcmp(c, "route")) return 'R';
    if (!strcmp(c, "blason")) return 'B';
    if (!strcmp(c, "abbaye")) return 'A';
    return '?'; // Sécurité si mot inconnu
}

void parseur_csv(char* name, Tuile* t) {
    char tmp[9];
    FILE* fic = fopen(name, "r");
    if (fic == NULL) return; // Sécurité si fichier introuvable 👉 dans ce cas, plutôt mettre exit(1) non ?

    for (int i = 0; i < 72; i++) {
        t[i].id = i; // Initialisation de l'identifiant
        
        fscanf(fic, "%8[^,\n]%*[, \n]", tmp);
        t[i].H = lettre(tmp);
        
        fscanf(fic, "%8[^,\n]%*[, \n]", tmp);
        t[i].B = lettre(tmp);
        
        fscanf(fic, "%8[^,\n]%*[, \n]", tmp);
        t[i].G = lettre(tmp);
        
        fscanf(fic, "%8[^,\n]%*[, \n]", tmp);
        t[i].D = lettre(tmp);
        
        fscanf(fic, "%8[^,\n]%*[, \n]", tmp);
        t[i].M = lettre(tmp);
    }
    fclose(fic);
}