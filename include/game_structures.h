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

// Énumération explicite des types de terrain
typedef enum {
    TERRAIN_INCONNU = 0,
    TERRAIN_PRE,
    TERRAIN_ROUTE,
    TERRAIN_VILLE,
    TERRAIN_VILLAGE,
    TERRAIN_BLASON,
    TERRAIN_ABBAYE
} TypeTerrain;

typedef enum {
    HAUT = 0,
    BAS = 1,
    GAUCHE = 2,
    DROITE = 3,
    CENTRE = 4
} Direction;

typedef struct Zone {
    TypeTerrain type ;
    int taille ;
    int bords_ouverts ;
    int blasons ;
    int meeples[5] ;
    struct Zone* parent ;
} Zone ;

typedef struct Tuile {
    int id;
    int rota;
    TypeTerrain cotes[5]; // ca va simplifier la vie pour les itérations de boucle si probléme pendant le merge c'est surement qu'a la place de tuile -> haut il faudra mettre tuile->cotes[haut] par exemple j'espere ca va pas foutre le zbeul
    Zone* zone_cote[5];
} Tuile ;
typedef struct Joueur {
    int id ;
    char nom[18] ;
    int score ;
    int meeples_restants ;
} Joueur ;


typedef struct Meeple {
    Tuile* localisation ;
    char position_interne ; // 'H', 'B', 'G', 'D', 'C'
    int id_joueur ;
} Meeple ;

typedef struct Plateau {
    Tuile*** grille ;
} Plateau ;

#endif // GAME_STRUCTURES_H