#ifndef GAME_STRUCTURES_H
#define GAME_STRUCTURES_H

typedef struct Tuile {
    int id; // Identifiant pour l'image (tuile_X.png)
    char H;
    char B;
    char G;
    char D;
    char M;
} Tuile;

typedef struct Coor {
    int x;
    int y;
} Coor;

typedef struct Meeple {
    Tuile* loc;   // Pointe vers la tuile
    char ET;      // S'il est en H, B, G, D, M de la tuile
    int player;   // Joueur auquel appartient le meeple
} Meeple;

typedef struct Zone {
    char type;          // 'V'=ville, 'R'=route, 'P'=pre
    int taille;         // Nb segments/tuiles
    int bords_ouverts;  // 0 = termine
    int blasons;
    int meeples[5];     // Par joueur
} Zone;

#endif // GAME_STRUCTURES_H