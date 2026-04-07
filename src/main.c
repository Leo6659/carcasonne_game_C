#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game_structures.h"
#include "tuile_parseur.h"
#include "tuile_operations.h"
#include "tuile_validation.h"
<<<<<<< HEAD
#include "./view/base.h"
#include "./view/menu.h"
#include "./view/acceuil.h"
#include "./view/ecran_selection.h"
#include "./view/text.h"
#include "./view/ecran_jeu.h"
=======
#include "base.h"
#include "menu.h"
#include "acceuil.h"
#include "ecran_selection.h"
#include "text.h"
#include "ecran_jeu.h"
>>>>>>> c2e394c (Placeholder du Makefile + projet fonctionnel)
#include "raylib.h"

typedef enum {homeMenu = 0, playOptions, game} ecran ;

int main(){
    SetConfigFlags(FLAG_VSYNC_HINT) ; // Rend l'ost moins laggy

    init_app("Carcassonne", 0, 0, 60) ; // démarre en plein écran
    SetMouseCursor(MOUSE_CURSOR_ARROW) ;
    int frame_num ;

    int hauteur = GetScreenHeight() ;
    int largeur = GetScreenWidth() ;

    ecran_acceuil HomeScreen = CreerEcranAcceuil(largeur, hauteur) ;
    ecran_select SelectScreen = CreerEcranSelect(largeur, hauteur) ;

<<<<<<< HEAD
    Image t_verso = LoadImage("Back.png") ;
=======
    Image t_verso = LoadImage("data/images/tuiles/Back.png") ;
>>>>>>> c2e394c (Placeholder du Makefile + projet fonctionnel)
    Texture2D verso = LoadTextureFromImage(t_verso) ;
    float t[5] = {0,0,0,0,0} ;
    int etape_melange = 0 ;

    char* joueurs[5];
    for (int i = 0; i < 5; i++) {
        joueurs[i] = malloc(18) ;
        sprintf(joueurs[i], "joueur %d", i+1) ;
    }

    int error = 0 ;

    bool pause = false ;

    ecran screen = homeMenu ;

    Vector2 souris ;

    Tuile* pioche = (Tuile*)malloc(NB_TUILES_TOTAL*sizeof(Tuile)) ; // initialisation pioche
<<<<<<< HEAD
    parser_charger_tuiles_csv("tuiles_base_simplifiees.csv",pioche) ;
=======
    parser_charger_tuiles_csv("data/tuiles_base_simplifiees.csv",pioche) ;
>>>>>>> c2e394c (Placeholder du Makefile + projet fonctionnel)

    Tuile** Plateau = (Tuile**)malloc(TAILLE_GRILLE*sizeof(Tuile*)) ; // alloc plateau
    for (int i = 0; i<TAILLE_GRILLE; i++)
        Plateau[i] = (Tuile*)malloc(TAILLE_GRILLE*sizeof(Tuile)) ;


    while(!WindowShouldClose()){
        souris = GetMousePosition() ;
        int key = GetCharPressed() ; //Gère la saisie au clavier de tout le code

//Controller
        switch (screen) {
            case homeMenu:
                UpdateMusicStream(HomeScreen.OST) ;
                pause = PlayPauseMusic(HomeScreen.OST, pause) ;
                screen = (ecran)CheckAcceuil(&HomeScreen) ;
                break;
            
            case playOptions:
                UpdateMusicStream(SelectScreen.OST) ;
                pause = PlayPauseMusic(SelectScreen.OST, pause) ;
                screen = (ecran)Entrer_Joueurs(&SelectScreen, joueurs, &error, key, souris) ;
                break;
            
            case game:

            default:
                break;
        }

//View
        BeginDrawing() ;
        
        switch (screen){
            case homeMenu:
                DessinerEcranAcceuil(&HomeScreen, souris) ;
                break;
            
            case playOptions:
                GererJoueurs(&SelectScreen,souris,frame_num,key) ;
                EntrerJoueurs_Draw(&SelectScreen,joueurs, error, frame_num, souris) ;
                break;

            case game :
                ClearBackground(BROWN) ;
                bool etape_finie = false ;
                if (etape_melange == 1){
                    etape_finie = Slide(verso,largeur/2,largeur/2,hauteur/2+50,hauteur/2,t+1,0.3) ;
                    if (etape_finie)
                        etape_melange ++ ;
                }
                else if (etape_melange == 2){
                    etape_finie = Slide(verso,largeur/2,largeur/2,hauteur/2,hauteur/2+50,t+2,0.3) ;
                    if (etape_finie)
                        etape_melange ++ ;
                }
                DrawTexture(verso,largeur/2,hauteur/2,WHITE) ;
                DrawTexture(verso,largeur/2,hauteur/2-15,WHITE) ;
                if (etape_melange == 0){
                    etape_finie = Slide(verso,largeur/2,largeur/2,hauteur/2,hauteur/2+50,t,0.3) ;
                    if (etape_finie)
                        etape_melange ++ ;
                }
                else if (etape_melange == 3){
                    etape_finie = Slide(verso,largeur/2,largeur/2,hauteur/2+50,hauteur/2,t+3,0.3) ;
                    if (etape_finie)
                        etape_melange ++ ;
                }
<<<<<<< HEAD
                if (GetKeyPressed()){etape_melange = 0; t[0] = t[1] = t[2] = t[3] = 0 ;}
=======
                if (GetKeyPressed()){
                    etape_melange = 0; t[0] = t[1] = t[2] = t[3] = 0 ;
                }
>>>>>>> c2e394c (Placeholder du Makefile + projet fonctionnel)

            default:
                break;
        }

        DrawFPS(10, 10) ;
        EndDrawing() ;

        frame_num = (frame_num+1)%60 ;
    }

    UnloadMusicStream(HomeScreen.OST) ;
    UnloadMusicStream(SelectScreen.OST) ;
    Close() ;
}