#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include <stdint.h>
#include "avl.h"

typedef struct victime{
    uint8_t age;
    uint8_t type;
    uint8_t genre;
    uint8_t gravite;
    struct victime *suivant;
} Victime;

typedef struct vehicule{
    char id[4];
    int8_t trajet;
    Victime *victimes;
    struct vehicule *suivant;
} Vehicule;

Victime * creerVictime(uint8_t age, uint8_t type, uint8_t genre, uint8_t gravite);
Vehicule * creerVehicule(const char *id, int8_t trajet);

Vehicule * rechercherVehicule(Arbre *a, const char *id);

void ajouterVictime(Vehicule *v, Victime *vic);

Arbre * chargerAccidents(const char *chemin);

void afficherAccident(Arbre *a);

void menuRecherche(Arbre *racine);

void libererAccidents(Arbre *a);

void modeCrashData(const char *chemin);

#endif
