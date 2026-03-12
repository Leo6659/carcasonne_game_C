#ifndef VERIF
#define VERIF
int voisin_NULL(tuile*** current, int x, int y){
    return (current[x+1][y] == NULL &&
            current[x][y+1] == NULL &&
            current[x][y-1] == NULL &&
            current[x-1][y] == NULL) ;
} // return 1 si tous les voisins sont NULL


int verif_haut(tuile*** current, int x, int y){
    return ((current[x][y]->H == 'B' && current[x][y+1]->B == 'V')|| (current[x][y]->H == 'V' && current[x][y+1]->B == 'B')|| // car ville <-> blason
            (current[x][y]->H == current[x][y+1]->B || current[x][y+1] == NULL)) ;
}

int verif_bas(tuile*** current, int x, int y){
    return ((current[x][y]->B == 'B' && current[x][y-1]->H == 'V')|| (current[x][y]->B == 'V' && current[x][y-1]->H == 'B')||
            (current[x][y]->B == current[x][y-1]->H || current[x][y-1] == NULL)) ;
}

int verif_gauche(tuile*** current, int x, int y){
    return ((current[x][y]->G == 'B' && current[x-1][y]->D == 'V')|| (current[x][y]->G == 'V' && current[x-1][y]->D == 'B')||
            (current[x][y]->G == current[x-1][y]->D || current[x-1][y] == NULL)) ;
}

int verif_droite(tuile*** current, int x, int y){
    return ((current[x][y]->D == 'B' && current[x+1][y]->G == 'V')|| (current[x][y]->D == 'V' && current[x+1][y]->G == 'B')||
            (current[x][y]->D == current[x+1][y]->G || current[x+1][y] == NULL)) ;
}

int adjacent_correspondant(tuile*** current, int x, int y){
    return (verif_haut(current, x, y)&&
            verif_bas(current, x,y) &&
            verif_gauche(current, x, y)&&
            verif_droite(current, x, y)) ;
} // return 1 si les voisins collent à la tuile qu'on veut placer et/ou sont vides

#endif