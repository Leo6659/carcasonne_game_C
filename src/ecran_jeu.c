#include "ecran_jeu.h"
#include "game_structures.h"
#include "tuile_operations.h"
#include <stdlib.h>
#include <stdio.h>

Texture2D* InitImagesTuiles(){
    Texture2D* tilepack = (Texture2D*)malloc(24*sizeof(Texture2D)) ;
    char nom_fichier[26] ; // Taille de "data/images/tuiles/23.png", chaîne la plus longue possible + "\0"
    for (int i = 0; i<24; i++){
        sprintf(nom_fichier,"data/images/tuiles/%d.png", i+1) ;
        Image tmp = LoadImage(nom_fichier) ;
        tilepack[i] = LoadTextureFromImage(tmp) ;
        UnloadImage(tmp) ;
    }
    return tilepack ;
}

void CloseImagesTuiles(Texture2D* tilepack, int n){
    for (int i = 0; i<n; i++)
        UnloadTexture(tilepack[i]) ;
    free(tilepack) ;
}

bool Slide(Texture2D img,float zoom, int x_dep, int x_arrivee,int y_dep, int y_arrivee,float* t, float vitesse){
    
    if (*t < 1.0f) *t += vitesse ;
    if (*t > 1.0f) *t = 1.0f ;

    int x = x_dep + (int)((x_arrivee - x_dep) * (*t)) ;
    int y = y_dep + (int)((y_arrivee - y_dep) * (*t)) ;

    DrawTextureEx(img, (Vector2){x,y} , 0, zoom , WHITE) ;

    if (*t >= 1.0f)
        return true ;
    return false ;
}

void AnimationMelange(Texture2D image, int* etape_melange, int largeur_ecran, int hauteur_ecran, float* etat_etape, bool* etape_finie){
    if (*etape_melange == 1){
        *etape_finie = Slide(image,1,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2+50,hauteur_ecran/2,etat_etape+1,0.3f);
        if (*etape_finie)
            (*etape_melange)++ ;
    }
    else if (*etape_melange == 2){
        *etape_finie = Slide(image,1,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2,hauteur_ecran/2+50,etat_etape+2,0.3f);
        if (*etape_finie)
            (*etape_melange)++ ;
    }

    DrawTexture(image,largeur_ecran/2,hauteur_ecran/2,WHITE) ;
    DrawTexture(image,largeur_ecran/2,hauteur_ecran/2-15,WHITE) ;

    if (*etape_melange == 0){
        *etape_finie = Slide(image,1,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2,hauteur_ecran/2+50,etat_etape,0.3f) ;
        if (*etape_finie)
            (*etape_melange)++ ;
    }
    else if (*etape_melange == 3){
        *etape_finie = Slide(image,1,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2+50,hauteur_ecran/2,etat_etape+3,0.3f) ;
        if (*etape_finie)
            (*etape_melange)++ ;
    }
}

Vector2 BoardToScreen(int x, int y){
    return (Vector2){
        (x - TAILLE_GRILLE / 2) * TAILLE_IMAGE_TUILE + TAILLE_IMAGE_TUILE/2.0f,
        (y - TAILLE_GRILLE / 2) * TAILLE_IMAGE_TUILE + TAILLE_IMAGE_TUILE/2.0f
    } ;
}

Vector2 ScreenToBoard(Vector2 endroit){
    int x = (int)((endroit.x / TAILLE_IMAGE_TUILE) + TAILLE_GRILLE / 2) ;
    int y = (int)((endroit.y / TAILLE_IMAGE_TUILE) + TAILLE_GRILLE / 2) ;
    return (Vector2){x,y} ;
}

int DrawPhase1(int etape,int* etape_melange, float*t, int largeur_ecran, int hauteur_ecran, bool* first_time,Tuile* tile,Texture2D* pack, Texture2D verso){
    if (etape == 0){
        *etape_melange = 0 ;
        t[0] = t[1] = t[2] = t[3] = 0 ;
        etape = 1 ;
    }
    bool etape_finie = false ;
    AnimationMelange(verso,etape_melange, largeur_ecran, hauteur_ecran, t, &etape_finie) ;
    if (*etape_melange >= 4 && etape == 1){
        etape = 2 ;
        t[0] = 0 ;
    }
    if (etape == 2){
        if(Slide(verso,1,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2,hauteur_ecran+200,t,0.05f)){
            etape = 3 ;
            t[1] = 0 ;
        }
    }
    if (etape == 3){
        Slide(pack[tile->id - 1],3,largeur_ecran/2,largeur_ecran/2,hauteur_ecran+200,hauteur_ecran/2,t+1,0.05f) ;
        *first_time = true ;
    }
    return etape ;
}

void AfficherTuilesPosees(Plateau* board, Texture2D* texture_pack){
    for (int y = 0; y < TAILLE_GRILLE; y++){
        for (int x = 0; x < TAILLE_GRILLE; x++){
                if (board->grille[y][x] != NULL){
                    Vector2 pos = BoardToScreen(x, y) ;
                    AfficherTuileTournee(texture_pack[board->grille[y][x]->id -1],pos,board->grille[y][x]->rota,WHITE) ;
            }
        }
    }
}

void PoserTuile(Tuile* tuile, Plateau* tableau, Vector2 position){
    Vector2 position_tab = ScreenToBoard(position) ;
    tableau->grille[(int)position_tab.y][(int)position_tab.x] = tuile ;
}

void AfficherTuileTournee(Texture2D tex, Vector2 destination, int rota, Color couleur){
    Rectangle source = { 0, 0, tex.width, tex.height };
    Rectangle dest = {destination.x,destination.y,TAILLE_IMAGE_TUILE,TAILLE_IMAGE_TUILE} ;
    Vector2 origin = {TAILLE_IMAGE_TUILE / 2,TAILLE_IMAGE_TUILE / 2} ;

    DrawTexturePro(tex, source, dest, origin, rota, couleur);
}