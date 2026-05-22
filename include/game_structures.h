#include "raylib.h"
#ifndef GAME_STRUCTURES_H
#define GAME_STRUCTURES_H

// Constantes globales du jeu
#define TAILLE_GRILLE 143
#define NB_TUILES_TOTAL 72
#define TAILLE_IMAGE_TUILE 110

// Macros pour savoir si on est en mode manette ou clavier
#define CLAVIER 0
#define MANETTE 1

// Couleurs custom
#define TRANSPARENT (Color){255, 255, 255, 150}
#define RED_TRANSPARENT (Color){200, 80, 80, 130}
#define LIGHTGREEN (Color){34, 139, 34, 255}

#define MAX_ABBAYES 20

// Énumération explicite des types de terrain
typedef enum {
    TERRAIN_INCONNU = 0,
    TERRAIN_PRE,
    TERRAIN_ROUTE,
    TERRAIN_VILLE,
    TERRAIN_VILLAGE,
    TERRAIN_BLASON,
    TERRAIN_ABBAYE
} TypeTerrain ;

typedef enum {
    HAUT = 0,
    BAS = 1,
    GAUCHE = 2,
    DROITE = 3,
    CENTRE = 4
} Direction ;

typedef struct Zone {
    TypeTerrain type ;
    int taille ;
    int bords_ouverts ;
    int blasons ;
    int meeples[5] ;
    struct Zone* parent ;
    bool score_donne ;
} Zone ;

typedef struct Tuile {
    int id;
    int rota;
    TypeTerrain cotes[5] ;
    Zone* zone_cote[5] ;
} Tuile ;

typedef struct Joueur {
    int id ;
    char nom[18] ;
    int score ;
    int meeples_restants ;
} Joueur ;


typedef struct Meeple {
    Vector2 localisation ;
    char position_interne ; // 'H', 'B', 'G', 'D', 'C'
    int id_joueur ;
    Zone* zone ;
} Meeple ;

typedef struct Plateau {
    Tuile*** grille ;
} Plateau ;

#define MAX_ABBAYES 20

//ca represent une abbaye POSEE
typedef struct {
    int x;
    int y;
    Zone* zone_abbaye;
} AbbayeActive;

// liste abbyes qui snt posées
typedef struct {
    AbbayeActive tableau[MAX_ABBAYES];
    int nombre;
} ListeAbbayes;
#endif // GAME_STRUCTURES_H