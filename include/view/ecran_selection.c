#include "ecran_selection.h"
#include "text.h"

ecran_select CreerEcranSelect(int largeur, int hauteur){
    //Background
        Image bg = LoadImage("./view/images/ecran_selection.png") ; // met l'image d'arrière plan
        Texture2D arriere_plan = LoadTextureFromImage(bg) ;
    //OST
        Music ost = LoadMusicStream("./view/ost/carca.ogg") ;//temporaire
    //Sfx de taper au clavier
        //Pas pour l'instant
    //Sfx Confirm
        //Pas pour l'instant

    int nb_joueurs = 0 ;

    ecran_select thisScreen ;
    thisScreen.background = arriere_plan ;
    thisScreen.OST = ost ;
    thisScreen.nb_pl = nb_joueurs ;

    return thisScreen ;
}

void GererJoueurs(ecran_select* screen, Vector2 souris, int frame){
    int h = GetScreenHeight() ;
    int w = GetScreenWidth() ;
    static int sur_texte = 0 ; //static permet de ne pas être reset à chaque appel

    DrawTexture(screen->background,0,0,WHITE) ;
    if (screen->nb_pl < 1){
        DrawText("Saisissez le Nombre de Joueurs",w/2-500, h/2-320,60,BLACK) ;
        DrawRectangle(w/2 - 156, h/2 - 46, 312, 92, RED) ;
        DrawRectangle(w/2 - 150, h/2 - 40, 300, 80, GRAY);
        
        if (CheckCollisionPointRec(souris, (Rectangle){w/2 - 150, h/2 - 40, 300, 80})){
            SetMouseCursor(MOUSE_CURSOR_IBEAM) ;
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                sur_texte = 1 ;
            if (sur_texte){
                DrawBlinking_((Rectangle){w/2 - 150, h/2 - 30, 300, 80}, "8", frame) ;
                int caractere_presse = GetCharPressed() ;
                if (caractere_presse) // GetCharPressed() retourne 0 si aucun caractère n'est tapé
                screen->pl_selected[0] = (char)caractere_presse ;
            }

            //avec manette : haut pour augmenter, bas pour baisser
            // o ou x pour selectionner
        }

        else {
            SetMouseCursor(MOUSE_CURSOR_DEFAULT) ;
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                sur_texte = 0 ;
        }

        if (screen->pl_selected[0] > '1' && screen->pl_selected[0] < '6')
            DrawText(screen->pl_selected, w/2 - 120, h/2 - 20,30,RED) ;
        else
            DrawText("Veuillez saisir un nombre entre 2 et 5.",w/2 - 156, h/2+50,18,RED) ;
        DrawText("joueurs",w/2-80,h/2-20,30,RED) ;

        //Une fois le nombre de joueurs séléctionnés
            if (IsKeyPressed(KEY_ENTER)&&screen->pl_selected[0] > '1' && screen->pl_selected[0] < '6')
                screen->nb_pl = screen->pl_selected[0] - '0' ;
    }

    else if (screen->nb_pl <= 5){
        DrawText("En cours...",600,600,30,RED) ;
    }
}