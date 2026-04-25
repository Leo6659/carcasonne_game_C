#include <stdio.h>

#include "model/joueur.h"

static int partie_id_joueur_valide(const Partie* p, int id_joueur) {
    return p != NULL && id_joueur >= 0 && id_joueur < p->nb_joueurs;
}

void joueur_init(Joueur* j, int id, const char* nom, TypeJoueur type) {
    if (j == NULL) {
        return;
    }

    j->id = id;
    j->type = type;
    j->score = 0;
    j->meeples_restants = NB_MEEPLES_INITIAL;

    if (nom == NULL) {
        j->nom[0] = '\0';
        return;
    }

    snprintf(j->nom, sizeof(j->nom), "%s", nom);
}

void partie_init(Partie* p, int nb_joueurs) {
    if (p == NULL) {
        return;
    }

    if (nb_joueurs < 2) {
        nb_joueurs = 2;
    } else if (nb_joueurs > NB_JOUEURS_MAX) {
        nb_joueurs = NB_JOUEURS_MAX;
    }

    p->nb_joueurs = nb_joueurs;
    p->joueur_actif = 0;

    for (int i = 0; i < p->nb_joueurs; i++) {
        char nom[32];

        snprintf(nom, sizeof(nom), "Joueur %d", i + 1);
        joueur_init(&p->joueurs[i], i, nom, JOUEUR_HUMAIN);
    }
}

Joueur* partie_joueur_actif(Partie* p) {
    if (p == NULL || p->nb_joueurs <= 0 || p->joueur_actif < 0 || p->joueur_actif >= p->nb_joueurs) {
        return NULL;
    }

    return &p->joueurs[p->joueur_actif];
}

void partie_joueur_suivant(Partie* p) {
    if (p == NULL || p->nb_joueurs <= 0) {
        return;
    }

    p->joueur_actif = (p->joueur_actif + 1) % p->nb_joueurs;
}

void joueur_ajouter_points(Partie* p, int id_joueur, int points) {
    if (!partie_id_joueur_valide(p, id_joueur)) {
        return;
    }

    p->joueurs[id_joueur].score += points;
}

void joueur_restituer_meeples(Partie* p, int id_joueur, int quantite) {
    if (!partie_id_joueur_valide(p, id_joueur) || quantite <= 0) {
        return;
    }

    p->joueurs[id_joueur].meeples_restants += quantite;
    if (p->joueurs[id_joueur].meeples_restants > NB_MEEPLES_INITIAL) {
        p->joueurs[id_joueur].meeples_restants = NB_MEEPLES_INITIAL;
    }
}

int joueur_a_meeple_disponible(const Joueur* j) {
    if (j == NULL) {
        return 0;
    }

    return j->meeples_restants > 0;
}

void partie_afficher_debug(const Partie* p) {
    if (p == NULL) {
        printf("[Partie NULL]\n");
        return;
    }

    printf("[Partie nb_joueurs=%d joueur_actif=%d]\n", p->nb_joueurs, p->joueur_actif);

    for (int i = 0; i < p->nb_joueurs; i++) {
        const Joueur* j = &p->joueurs[i];

        printf("  Joueur %d: nom=%s type=%s score=%d meeples=%d\n",
               j->id,
               j->nom,
               j->type == JOUEUR_BOT ? "BOT" : "HUMAIN",
               j->score,
               j->meeples_restants);
    }
}
