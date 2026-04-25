#ifndef JOUEUR_H
#define JOUEUR_H

#define NB_MEEPLES_INITIAL 7
#define NB_JOUEURS_MAX 5

typedef enum {
    JOUEUR_HUMAIN,
    JOUEUR_BOT
} TypeJoueur;

typedef struct Joueur {
    int        id;
    char       nom[32];
    TypeJoueur type;
    int        score;
    int        meeples_restants;
} Joueur;

typedef struct Partie {
    Joueur joueurs[NB_JOUEURS_MAX];
    int    nb_joueurs;
    int    joueur_actif;
} Partie;

void joueur_init(Joueur* j, int id, const char* nom, TypeJoueur type);
void partie_init(Partie* p, int nb_joueurs);
Joueur* partie_joueur_actif(Partie* p);
void partie_joueur_suivant(Partie* p);
void joueur_ajouter_points(Partie* p, int id_joueur, int points);
void joueur_restituer_meeples(Partie* p, int id_joueur, int quantite);
int joueur_a_meeple_disponible(const Joueur* j);
void partie_afficher_debug(const Partie* p);

#endif // JOUEUR_H
