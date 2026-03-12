#ifndef GAME_STRUCTURES
#define GAME_STRUCTURES

typedef struct tuile {
    char H ;
    char B ;
    char G ;
    char D ;
    char M ;
    // je pense mettre un int indice pour le côté graphique, la tuile 1 correspondrait à tuile 1.png
} tuile ;

typedef struct coor {
    int x ;
    int y ;
} coor ;

typedef struct meeple {
    tuile* loc ; // localisation, pointe vers la tuile
    char ET ; // s'il est en H,B,G,D,M de la tuile
    int player ; // joueur auquel appartient le meeple
} meeple ;

typedef struct zone {
    char type ; // ’V’=ville, ’R’=route, ’P’=pre
    int taille ; // Nb segments/tuiles
    int bords_ouverts ; // 0 = termine, fermeture de zone et gain de points
    int blasons ;
    int meeples[5] ; // Par joueur
} Zone ;


#endif // GAME_STRUCTURES
