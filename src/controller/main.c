#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "model/game_structures.h"
#include "model/tuile_parseur.h"
#include "model/tuile_operations.h"
#include "model/tuile_validation.h"
#include "model/plateau.h"
#include "model/plateau_validation.h"
#include "model/pioche.h"
#include "view/base.h"
#include "view/menu.h"
#include "view/acceuil.h"
#include "view/ecran_selection.h"
#include "view/text.h"
#include "view/ecran_jeu.h"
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

    Image t_verso = LoadImage("data/images/tuiles/Back.png") ;
    Texture2D verso = LoadTextureFromImage(t_verso) ;
    float t[4] = {0,0,0,0} ;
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

    Pioche* pioche = init_pioche("data/tuiles_base_simplifiees.csv");
    Plateau* plateau = init_plateau();
    Tuile* tuile_depart = NULL;

    if (pioche != NULL && plateau != NULL) {
        tuile_depart = piocher_tuile(pioche);
        if (tuile_depart != NULL &&
            plateau_placement_autorise(plateau, tuile_depart, 0, 0, 1)) {
            plateau_placer_tuile(plateau, tuile_depart, 0, 0);
        }
    }

    /*Tuile** Plateau = (Tuile**)malloc(TAILLE_GRILLE*sizeof(Tuile*)) ; // alloc plateau
    for (int i = 0; i<TAILLE_GRILLE; i++)
        Plateau[i] = (Tuile*)malloc(TAILLE_GRILLE*sizeof(Tuile)) ;*/


    while(!WindowShouldClose()){
        souris = GetMousePosition() ;
        int key = GetCharPressed() ; //Gère la saisie au clavier de tout le code

//Controller
        switch (screen) {
            case homeMenu:
                UpdateMusicStream(HomeScreen.OST) ;
                pause = PlayPauseMusic(HomeScreen.OST, pause) ;
                screen = (ecran)CheckAcceuil(&HomeScreen) ;
                break ;
            
            case playOptions:
                UpdateMusicStream(SelectScreen.OST) ;
                pause = PlayPauseMusic(SelectScreen.OST, pause) ;
                screen = (ecran)Entrer_Joueurs(&SelectScreen, joueurs, &error, key, souris) ;
                break;
            
            case game:
                
                break ;

            default:
                break;
        }

//View
        BeginDrawing() ;
        
        switch (screen){
            case homeMenu :
                DessinerEcranAcceuil(&HomeScreen, souris) ;
                break ;
            
            case playOptions :
                GererJoueurs(&SelectScreen,souris,frame_num,key) ;
                EntrerJoueurs_Draw(&SelectScreen,joueurs, error, frame_num, souris) ;
                break ;

            case game :
                ClearBackground(BROWN) ;
                // Reset au clic sur une touche (temporaire)
                if (GetKeyPressed()){
                    etape_melange = 0 ;
                    t[0] = t[1] = t[2] = t[3] = 0 ;
                }

                bool etape_finie = false ;
                AnimationMelange(verso,&etape_melange, largeur, hauteur, t, &etape_finie) ;

            break ;
    

            default:
                break ;
    }

        DrawFPS(10, 10) ;
        EndDrawing() ;

        frame_num = (frame_num+1)%60 ;
    }

    UnloadMusicStream(HomeScreen.OST) ;
    UnloadMusicStream(SelectScreen.OST) ;
    desallouer_plateau(&plateau);
    detruire_pioche(&pioche);
    Close() ;
}
