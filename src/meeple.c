#include "meeple.h"
#include <stdlib.h>

Meeple InitMeeple(Vector2 localisation , char position_interne, int id_joueur, Zone* zone) {
    Meeple m = {0} ;
    m.localisation = localisation ;
    m.position_interne = position_interne ;
    m.id_joueur = id_joueur ;
    m.zone = zone ;
    return m ;
}

Meeple** InitTabloMeeple(){
    Meeple** Mip = (Meeple**)malloc(5*sizeof(Meeple*)) ;
    for (int i = 0; i<5; i++)
        Mip[i] = (Meeple*)malloc(7*sizeof(Meeple)) ;

    for (int i = 0; i<5; i++){
        for (int j = 0; j<7; j++){
            Mip[i][j].position_interne = 'Z' ;
            Mip[i][j].zone = NULL ;
            Mip[i][j].id_joueur = i ;
        }
    }
    return Mip ;
}

void FreeMeeples(Meeple** tab){
    for (int i = 0; i<5; i++){
        free(tab[i]) ;
    }
    free(tab) ;
}