#include <stdio.h>
#include <stdlib.h>

typedef struct avl_struct
{
    int valeur;             
    int eq;                
    struct avl_struct *fg;
    struct avl_struct *fd; 
} AVL;
