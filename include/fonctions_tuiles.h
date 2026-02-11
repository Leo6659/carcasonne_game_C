#ifndef FONCTUILE
#define FONCTUILE

void melanger_tuiles(tuile*t) {
    srand(time(NULL)) .
    for (int i = 70 ; i > 0 ; i--) {
        // Génère j, position aléatoire entre 0 et i
        int j = rand() % (i + 1) ;
        // Échange t[i] et t[j]
        tuile tmp = t[i] ; 
        t[i] = t[j] ;
        t[j] = temp ;// -> résultat : t[i] est attribuée aléatoirement
    }
}

void pivot(tuile*t){
    char tmp = tuile->H ;
    tuile->H = tuile->D ;
    tuile->D = tuile->B ;
    tuile->B = tuile->G ;
    tuile->G = tmp ;
}
#endif

