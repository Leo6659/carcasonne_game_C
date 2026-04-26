#include "ecran_selection.h"
#include "text.h"
#include <string.h>
#include "manette.h"

ecran_select CreerEcranSelect(int largeur, int hauteur){
    //Background
        Image bg = LoadImage("data/images/ecran_selection.png") ; // met l'image d'arrière plan
        Texture2D arriere_plan = LoadTextureFromImage(bg) ;
    //OST
<<<<<<< HEAD
<<<<<<< HEAD
        Music ost = LoadMusicStream("data/ost/carca.ogg") ;//temporaire
=======
<<<<<<< HEAD
        Music ost = LoadMusicStream("./view/ost/carca.ogg") ;//temporaire
=======
        Music ost = LoadMusicStream("data/ost/carca.ogg") ;//temporaire
>>>>>>> c2e394c (Placeholder du Makefile + projet fonctionnel)
>>>>>>> c9da03c (Placeholder du Makefile + projet fonctionnel)
=======
        Music ost = LoadMusicStream("data/ost/carca.ogg") ;//temporaire
>>>>>>> 9ffc833 (correction de bugs)
        PlayMusicStream(ost) ;
    //Sfx de taper au clavier
        //Pas pour l'instant
    //Sfx Confirm
        //Pas pour l'instant

    int nb_joueurs = 0 ;

    ecran_select thisScreen ;
    thisScreen.background = arriere_plan ;
    thisScreen.OST = ost ;
    thisScreen.nb_pl = nb_joueurs ;
    //Place les Zones de Texte pour les dessiner plus tard
        thisScreen.textAreas[0] = (Rectangle){largeur/25,hauteur/50,largeur/4, hauteur/20} ;
        thisScreen.textAreas[1] = (Rectangle){largeur/25,hauteur/25 + 2*hauteur/10,largeur/4, hauteur/20} ;
        thisScreen.textAreas[2] = (Rectangle){largeur/25,hauteur/25 + 4*hauteur/10,largeur/4, hauteur/20} ;
        thisScreen.textAreas[3] = (Rectangle){largeur/25,hauteur/25 + 6*hauteur/10,largeur/4, hauteur/20} ;
        thisScreen.textAreas[4] = (Rectangle){largeur/25,hauteur/25 + 8*hauteur/10,largeur/4, hauteur/20} ;
        
    return thisScreen ;
}

void GererJoueurs(ecran_select* screen, Vector2 souris, int frame, int caractere_presse){
    int h = GetScreenHeight() ;
    int w = GetScreenWidth() ;
    static int sur_texte ; //static permet de ne pas être reset à chaque appel

    ClearBackground(WHITE) ;
    DrawTexture(screen->background,0,0,WHITE) ;

    if (screen->nb_pl < 1){
        DrawText("Saisissez le Nombre de Joueurs",w/2-500, h/2-320,60,BLACK) ;
        DrawRectangle(w/2 - 156, h/2 - 46, 312, 92, RED) ;
        DrawRectangle(w/2 - 150, h/2 - 40, 300, 80, GRAY) ;
        
        if (CheckCollisionPointRec(souris, (Rectangle){w/2 - 150, h/2 - 40, 300, 80})){
            SetMouseCursor(MOUSE_CURSOR_IBEAM) ;
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                sur_texte = 1 ;
            if (sur_texte){
                DrawBlinking_((Rectangle){w/2 - 150, h/2 - 30, 300, 80}, "8", frame,RED) ;
                if (caractere_presse){ // GetCharPressed() retourne 0 si aucun caractère n'est tapé
                    screen->pl_selected[0] = (char)caractere_presse ;
                    screen->pl_selected[1] = '\0' ;
                }
            }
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
        for (int i = 0; i<screen->nb_pl; i++){
            DrawRectangleRec(screen->textAreas[i],GRAY) ;
            if (CheckCollisionPointRec(souris,screen->textAreas[i])){
                SetMouseCursor(MOUSE_CURSOR_IBEAM) ;
            }
        }
    }
}

<<<<<<< HEAD
int Entrer_Joueurs(ecran_select thisScreen, char** joueurs, int* erreur, char key, Vector2 souris){
    for (int i = 0; i<thisScreen.nb_pl; i++){
        if(CheckCollisionPointRec(souris,thisScreen.textAreas[i])){
=======
int GererJoueursManette(ecran_select* screen, int tmp){
    if (screen->nb_pl < 2){
        if (IsGamepadButtonPressed(0,BAS))
            tmp = (tmp+1) % 4 + 2 ;
        else if (IsGamepadButtonPressed(0,HAUT))
            tmp = (tmp-1) % 4 + 2 ;
        screen->pl_selected[0] = '0' + tmp ;
        screen->pl_selected[1] = '\0' ;
        if (IsGamepadButtonPressed(0,CROIX)||IsGamepadButtonPressed(0,ROND))
            screen->nb_pl = tmp ;
    }
    return tmp ;
}

int EntrerJoueurs(ecran_select* thisScreen, char** joueurs, int* erreur, char key, Vector2 souris){
    for (int i = 0; i<thisScreen->nb_pl; i++){
        if(CheckCollisionPointRec(souris,thisScreen->textAreas[i])){
>>>>>>> bc3e31a (Enorme commit :)
            size_t len = strlen(joueurs[i]) ;
            if (IsKeyPressed(KEY_BACKSPACE)){ // gestion de l'effacement
                if (len > 0){
                    joueurs[i][len - 1] = '\0' ;
                    *erreur = 0 ;
                }
                else *erreur = 1 ;
            }

            else if (key >= 32 && key <= 125) {
                if (len < 17){
                    joueurs[i][len] = (char)key ;
                    joueurs[i][len + 1] = '\0' ;
                    *erreur = 0 ;
                }
                else *erreur = 1 ;
            }
        }
        
<<<<<<< HEAD
=======
        if (IsKeyDown(KEY_LEFT_CONTROL)||IsKeyDown(KEY_RIGHT_CONTROL)){ // Ctrl+Entree pour changer le nombre de joueurs
            if (IsKeyPressed(KEY_BACKSPACE)){
                thisScreen->nb_pl = 0 ;
                return 1 ; // Va à l'écran de séléction de nombre de joueurs
            }
        }

>>>>>>> bc3e31a (Enorme commit :)
        if (IsKeyPressed(KEY_ENTER)){
                return 2 ; // Va à l'écran de jeu
        }
    }
    return 1 ; // Retoune l'écran actuel
}

<<<<<<< HEAD
<<<<<<< HEAD
int EntrerJoueursManette(ecran_select* this_screen, int combo){
    if (IsGamepadButtonPressed(0,START) && this_screen->nb_pl >= 2 && combo != 10)
=======
int EntrerJoueursManette(){
    if (IsGamepadButtonPressed(0,START))
>>>>>>> bc3e31a (Enorme commit :)
=======
int EntrerJoueursManette(ecran_select* this_screen, int combo){
    if (IsGamepadButtonPressed(0,START) && this_screen->nb_pl >= 2 && combo != 10)
>>>>>>> 7ec1a62 (avancement du projet)
        return 2 ;
    return 1 ;
}

void EntrerJoueurs_Draw(ecran_select* SelectScreen,char** joueurs, int error, int frame_num, Vector2 souris){
    for (int i = 0; i<SelectScreen->nb_pl; i++){
        DrawText(joueurs[i], SelectScreen->textAreas[i].x+8, SelectScreen->textAreas[i].y+12,40,WHITE) ;
        if(CheckCollisionPointRec(souris,SelectScreen->textAreas[i])){
            if (strlen(joueurs[i])<17) DrawBlinking_(SelectScreen->textAreas[i],joueurs[i],frame_num,WHITE) ;
            if (error == 1) DrawText("saisissez un pseudo entre 1 et 17 caractères", SelectScreen->textAreas[i].x,SelectScreen->textAreas[i].y + 70,20,RED) ;
        }
    }
}