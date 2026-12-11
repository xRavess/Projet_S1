#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include <stdint.h>
#include "avl.h"

typedef struct victime_c{
    uint8_t age;
    uint8_t type;
    uint8_t genre;
    uint8_t gravite;
    struct victime_c *suivant;
} victime_c;

typedef struct vehicule{
    char id[4];
    int8_t trajet;
    victime_c *victimes;
    struct vehicule *suivant;
} Vehicule;

victime_c * creerVictime(uint8_t age, uint8_t type, uint8_t genre, uint8_t gravite);
Vehicule * creerVehicule(const char *id, int8_t trajet);

Vehicule * rechercherVehicule(Arbre *a, const char *id);

void ajouterVictime(Vehicule *v, victime_c *vic);

Arbre * chargerAccidents(const char *chemin);

void afficherAccident(Arbre *a);

void menuRecherche(Arbre *racine);

void libererAccidents(Arbre *a);

void modeCrashData(const char *chemin);

#endif
