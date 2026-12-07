#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"

int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("Erreur : nombre d'arguments invalide\n");
        return 1;
    }

    Statistiques_Annee tab[NB_ANNEES];
    initialiserAnnees(tab);

    int capacite = 100000;
    int nb_accidents_enregistres = 0;

    Accident *accidents = malloc(capacite * sizeof(Accident));

    if (accidents == NULL) {
        printf("Erreur allocation mémoire\n");
        return 1;
    }

    lireCSV(argv[2], tab, &accidents, &capacite, &nb_accidents_enregistres);

    trierAccidents(accidents, nb_accidents_enregistres);

    compterAccidents(tab, accidents, nb_accidents_enregistres);

    free(accidents);

    menuAnnee(tab);

    return 0;
}
