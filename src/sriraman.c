#include "sriraman.h"
#include "manette.h"
#include <stdlib.h>

bool KonamiCode(int* combo){
    if (IsGamepadButtonPressed(0, HAUT) && *combo < 2) // HAUT HAUT
        (*combo)++ ;
    else if (IsGamepadButtonPressed(0,BAS) && *combo >= 2 && *combo < 4) // BAS BAS
        (*combo)++ ;
    else if (IsGamepadButtonPressed(0,GAUCHE) && (*combo == 4 || *combo == 6)) // GAUCHE DROITE GAUCHE DROITE
        (*combo)++ ;
    else if (IsGamepadButtonPressed(0,DROITE) && (*combo == 5 || *combo == 7))
        (*combo) ++ ;
    else if (IsGamepadButtonPressed(0,CROIX) && *combo == 8) // B
        (*combo)++ ;
    else if (IsGamepadButtonPressed(0,ROND) && *combo == 9) // A
        (*combo)++ ;
    else if (IsGamepadButtonPressed(0,START) && *combo == 10) // START
        (*combo)++ ;
    else if ((IsGamepadButtonPressed(0,START)||IsKeyPressed(KEY_ENTER)) && *combo == 11){
        (*combo) = 0 ;
        return false ;
    }
    else if (*combo == 11)
        return true ;
    return false ;
}

void EcranSecret(int selection){
    DrawRectangle(0,0,GetScreenWidth(),GetScreenHeight(),WHITE) ;
    char citations[11][60] = {"\"Dessin vaut mieux que long discours\"", "\"L'union fait la force comme l'union fait la soupe!\"",
        "\"Sois pas radin, Alloue plus d'espace stp\"", "\"Ne soyez pas arbre binaire\"", "\"Petit mange costaud\"", "\"Hakuna Matata\"",
        "\"Quitter la boucle, quitter l'autoroute !\"", "\"Quitter la fonction\"", "\"Il ne faut pas chercher les sous dans les pots vides\"",
        "\"Ne soyez pas feuille\"", "\"Bon couscous\""} ;

    DrawText(citations[selection],500,300,30,BLACK) ;
    DrawText("SRIDHARAN Sriraman",670,360,12,DARKGRAY) ;
    DrawText("Appuyez sur START ou Entrée pour commencer le jeu", 800,1000,30,BLACK) ;
}