#ifndef STRUCT_BOUTON
#define STRUCT_BOUTON

typedef struct frame {
    float h ; // height
    Rectangle rec ;
    Rectangle b ; // bounds(collision)
} frame ;

typedef struct bouton {
    Sound fx ;
    Texture2D tex ;
    frame f ;
    int state ;
    bool action ;
} button ;

#endif