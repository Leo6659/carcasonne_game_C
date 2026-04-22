#ifndef GAME_STRUCTURES_H
#define GAME_STRUCTURES_H

// Constantes globales du jeu
#define TAILLE_GRILLE 143
#define NB_TUILES_TOTAL 72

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

// Structure d'une tuile utilisant l'enum
typedef struct Tuile {
    int id ;
    TypeTerrain haut ;
    TypeTerrain bas ;
    TypeTerrain gauche ;
    TypeTerrain droite ;
    TypeTerrain centre ;
} Tuile;


typedef struct Coordonnees {
    int x ;
    int y ;
} Coordonnees;

typedef struct Meeple {
    Tuile* localisation ; 
    char position_interne ; // 'H', 'B', 'G', 'D', 'C'
    int id_joueur ;
} Meeple ;

typedef struct Zone {
    TypeTerrain type;
    int taille;
    int bords_ouverts;
    int blasons;
    int meeples[5];
} Zone;

// Les pointeurs de grille sont observateurs (non-owning).
// La durée de vie des Tuile* est gérée par la Pioche.
// Les pointeurs sont non-owning. Les Tuile* appartiennent a la Pioche.
typedef struct Plateau {
    Tuile* grille[TAILLE_GRILLE][TAILLE_GRILLE];
} Plateau ;

#endif // GAME_STRUCTURES_H
