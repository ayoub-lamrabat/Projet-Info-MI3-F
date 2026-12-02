AVL* creerAVL(int e){
	AVL* new=malloc(sizeof(AVL));
	if(new==NULL){
		exit(1);}
	new->valeur=e;
	new->fg=NULL;
	new->fd=NULL;
	new->eq=0;
	return new;
}

AVL* rotationGauche(AVL* a){
  
    AVL* pivot = a->fd; 
    int eq_a = a->eq, eq_p = pivot->eq;

    a->fd = pivot->fg; 
    pivot->fg = a;    
    a->eq = eq_a - max(eq_p, 0) - 1;
    pivot->eq = min3(eq_a - 2, eq_a + eq_p - 2, eq_p - 1);

    return pivot; 
}

AVL* rotationDroite(AVL* a){
  
    AVL* pivot = a->fg; 
    int eq_a = a->eq, eq_p = pivot->eq;

    a->fg = pivot->fd; 
    pivot->fd = a;    
    a->eq = eq_a - min(eq_p, 0) + 1;
    pivot->eq = max3(eq_a + 2, eq_a + eq_p + 2, eq_p + 1);

    return pivot; 
}

AVL* doubleRotationGauche(AVL* a){
  
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

AVL* doubleRotationDroite(AVL* a){
    
  a->fg = rotationGauche(a->fg);
  return rotationDroite(a);
}

AVL* equilibrerAVL(AVL* a){
  
    if (a->eq >= 2){ 
        if (a->fd->eq >= 0){
            return rotationGauche(a); 
        }
        else{
            return doubleRotationGauche(a);
        }
    }
    else if (a->eq <= -2){ 
        if (a->fg->eq <= 0){
            return rotationDroite(a); 
        }
        else{
            return doubleRotationDroite(a); 
        }
    }
    return a; 
}

AVL* insertionAVL(AVL* a, int e, int *h)
{
    if (a == NULL){    
        *h = 1; 
        return creerAVL(e);
    }
    else if (e < a->value){ 
        a->fg = insertionAVL(a->fg, e, h);
        *h = -*h; // Inverse l'impact de la hauteur
    }
    else if (e > a->value) { 
        a->fd = insertionAVL(a->fd, e, h);
    }
    else{ 
        *h = 0;
        return a;
    }
    if (*h != 0) {
        a->eq += *h;
        a = equilibrerAVL(a);
        if (a->eq == 0){
            *h = 0;
          }
        else{
            *h = 1;
        }
    }
    return a;
}


