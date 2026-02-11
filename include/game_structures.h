#ifndef GAME_STRUCTURES
#define GAME_STRUCTURES

typedef struct tuile {
    char H ;
    char B ;
    char G ;
    char D ;
    char M ;
} tuile ;

typedef struct coor {
    int x ;
    int y ;
} coor ;

typedef struct meeple {
    coor c ;
    char ET ; // Endroit Tuile, càd s'il est en haut, bas, gauche, droite, milieu
    int player ; // joueur auquel appartient le meeple
} meeple ;

//faire le struct du plateau

#endif // GAME_STRUCTURES
