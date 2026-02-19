#ifndef FONCTUILE
#define FONCTUILE

void melanger_tuiles(tuile*t) {
    srand(time(NULL)) ;
    for (int i = 70 ; i > 0 ; i--) {
        // Génère j, position aléatoire entre 0 et i
        int j = rand() % (i + 1) ;
        // Échange t[i] et t[j]
        tuile tmp = t[i] ; 
        t[i] = t[j] ;
        t[j] = tmp ;// -> résultat : t[i] est attribuée aléatoirement
    }
}

void pivot(tuile*t){
    char tmp = t->B ;
    t->B = t->D ;
    t->D = t->H ;
    t->H = t->G ;
    t->G = tmp ;
    // je pense toggle un indice pour le côté graphique pour juste tourner la tuile
}
#endif

