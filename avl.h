#ifndef AVL_H
#define AVL_H

#include <stdint.h>


struct vehicule;


typedef struct arbre{
    uint64_t cle;/* annee * 100000000 + collision_id */
    struct arbre *fg;
    struct arbre *fd;
    struct vehicule *vehicules;
    int8_t eq;
} Arbre;


Arbre * creerAVL(uint64_t cle);

Arbre * insererAVL(Arbre *a, uint64_t cle, int *h, Arbre **noeud);

Arbre * rechercherAVL(Arbre *a, uint64_t cle);

void afficherInfixe(Arbre *a);

#endif
