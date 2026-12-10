#include <stdio.h>
#include <stdlib.h>
#include "avl.h"

#define max(a,b) ((a)>(b) ? (a):(b))
#define min(a,b) ((a)<(b) ? (a):(b))

Arbre * creerAVL(uint64_t cle){
    Arbre *nouveau = malloc(sizeof(Arbre));
    if(nouveau == NULL){
        fprintf(stderr, "Erreur : allocation memoire impossible\n");
        exit(1);
    }

    nouveau->cle = cle;
    nouveau->fg = NULL;
    nouveau->fd = NULL;
    nouveau->vehicules = NULL;
    nouveau->eq = 0;

    return nouveau;
}

/* ---------- Rotations (fonctions internes au module) ---------- */

static Arbre * rotationGauche(Arbre *a){
    Arbre *pivot = a->fd;
    int eq_a = a->eq, eq_p = pivot->eq;

    a->fd = pivot->fg;
    pivot->fg = a;
    a->eq = eq_a - max(eq_p, 0) - 1;
    pivot->eq = min(min(eq_a - 2, eq_a + eq_p - 2), eq_p - 1);
    return pivot;
}

static Arbre * rotationDroite(Arbre *a){
    Arbre *pivot = a->fg;
    int eq_a = a->eq, eq_p = pivot->eq;

    a->fg = pivot->fd;
    pivot->fd = a;
    a->eq = eq_a - min(eq_p, 0) + 1;
    pivot->eq = max(max(eq_a + 2, eq_a + eq_p + 2), eq_p + 1);
    return pivot;
}

static Arbre * doubleRotationGauche(Arbre *a){
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

static Arbre * doubleRotationDroite(Arbre *a){
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}

static Arbre * equilibrerAVL(Arbre *a){
    if(a->eq >= 2){
        if(a->fd->eq >= 0) return rotationGauche(a);
        return doubleRotationGauche(a);
    }
    if(a->eq <= -2){
        if(a->fg->eq <= 0) return rotationDroite(a);
        return doubleRotationDroite(a);
    }
    return a;
}

/* ---------- Insertion et recherche ---------- */

Arbre * insererAVL(Arbre *a, uint64_t cle, int *h, Arbre **noeud){
    if(a == NULL){
        *h = 1;
        a = creerAVL(cle);
        *noeud = a;
        return a;
    }
    if(cle == a->cle){
        *h = 0;
        *noeud = a;
        return a;
    }
    if(cle < a->cle){
        a->fg = insererAVL(a->fg, cle, h, noeud);
        *h = -*h;
    } else {
        a->fd = insererAVL(a->fd, cle, h, noeud);
    }
    if(*h != 0){
        a->eq += *h;
        a = equilibrerAVL(a);
        *h = (a->eq == 0) ? 0 : 1;
    }
    return a;
}

Arbre * rechercherAVL(Arbre *a, uint64_t cle){
    while(a != NULL && a->cle != cle){
        a = (cle < a->cle) ? a->fg : a->fd;
    }
    return a;
}

void afficherInfixe(Arbre *a){
    if(a == NULL) return;
    afficherInfixe(a->fg);
    printf("%llu (eq=%d)\n", (unsigned long long)a->cle, a->eq);
    afficherInfixe(a->fd);
}
