#ifndef VERIF
#define VERIF
int VoisinNULL(tuile*** current, int x, int y){
    return (current[x+1][y] != NULL ||
            current[x][y+1] != NULL ||
            current[x][y-1] != NULL ||
            current[x-1][y] != NULL) ;
}
#endif