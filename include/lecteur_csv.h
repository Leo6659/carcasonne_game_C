#ifndef LECTEUR_CSV
#define LECTEUR_CSV
// R = route, V = ville, v = village, P = pré, B = blason, A = abbaye
char lettre(char* c){
    if (!strcmp(c,"village")) return 'v' ;
    if (!strcmp(c,"ville")) return 'V' ;
    if (!strcmp(c,"pre")) return 'P' ;
    if (!strcmp(c,"route")) return 'R' ;
    if (!strcmp(c,"blason")) return 'B' ;
    if (!strcmp(c,"abbaye")) return 'A' ;
}

void parseur_csv(char* name, tuile* t){ // va remplir une liste 1D de tuiles
    char tmp[9] ;
    FILE* fic = fopen(name, "r") ;
    for (int i = 0 ; i < 72 ; i++) {
        // Gestion du haut
            fscanf(fic,"%8[^,\n]%*[, \n]", tmp) ;
            t[i].H = lettre(tmp) ;
        // Gestion du bas
            fscanf(fic,"%8[^,\n]%*[, \n]", tmp) ;
            t[i].B = lettre(tmp) ;
        // Gestion de la gauche
            fscanf(fic,"%8[^,\n]%*[, \n]", tmp) ;
            t[i].G = lettre(tmp) ;
        // gestion de la droite
            fscanf(fic,"%8[^,\n]%*[, \n]", tmp) ;
            t[i].D = lettre(tmp) ;
        // Gestion du milieu
            fscanf(fic,"%8[^,\n]%*[, \n]", tmp) ;
            t[i].M = lettre(tmp) ;
    }
    fclose(fic) ;
}

#endif // LECTEUR_CSV
