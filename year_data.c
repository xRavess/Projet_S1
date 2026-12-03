#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"


void initialiserAnnees(Statistiques_Annee tab[NB_ANNEES]) {
    for (int i = 0; i < NB_ANNEES; i++) {
        tab[i].annee = 2005 + i;
        tab[i].nb_accidents = 0;
        tab[i].nb_indemnes = 0;
        tab[i].nb_morts = 0;
        tab[i].nb_blesses_graves = 0;
        tab[i].nb_blesses_legers = 0;
    }
}


void compterGravite(Statistiques_Annee tab[NB_ANNEES], int annee, int gravite) {
    int i = annee - 2005;

    if (i < 0 || i >= NB_ANNEES) {
        printf("Erreur : année invalide\n");
        exit(1);
    }

    if (gravite == 1) {
        tab[i].nb_indemnes++;
    } else if (gravite == 2) {
        tab[i].nb_morts++;
    } else if (gravite == 3) {
        tab[i].nb_blesses_graves++;
    } else if (gravite == 4) {
        tab[i].nb_blesses_legers++;
    } else {
        printf("Erreur : gravité invalide\n");
        exit(2);
    }
}

void afficherStatistiques(int annee, Statistiques_Annee tab[NB_ANNEES] ){
    int i = annee - 2005;

    if (i < 0 || i >= NB_ANNEES) {
        printf("Erreur : année invalide\n");
        return;
    }

    printf("Nombre d'accidents : %d\n", tab[i].nb_accidents);
    printf("Nombre d'indemnes : %d\n", tab[i].nb_indemnes);
    printf("Nombre de morts : %d\n", tab[i].nb_morts);
    printf("Nombre de blesses graves : %d\n", tab[i].nb_blesses_graves);
    printf("Nombre de blesses legers : %d\n", tab[i].nb_blesses_legers);

}

void menuAnnee(Statistiques_Annee tab[NB_ANNEES]) {
    int annee;

    do {
        printf("Saisir une année entre 2005 et 2024\n");
        printf("Saisir 0 pour quitter\n");

        if (scanf("%d", &annee) != 1) {
            printf("Erreur de saisie\n");
            return;
        }

        if (annee >= 2005 && annee <= 2024) {
            afficherStatistiques(annee, tab);
        }
        else if (annee != 0) {
            printf("Année invalide\n");
        }

    } while (annee != 0);
}

void traiterVictime(Statistiques_Annee tab[NB_ANNEES], Victime v) {
    int annee = v.annee;
    int gravite = v.gravite;

    compterGravite(tab, annee, gravite);
}

void accident(Statistiques_Annee tab[NB_ANNEES], int annee, int id_collision) {
    int capacite = 100;
    int nb_accidents_enregistres = 0;
    Accident *accidents = malloc(capacite * sizeof(Accident));

    if (accidents == NULL) {
        printf("Erreur: allocation mémoire impossible\n");
        exit(3);
    }

    accidents[nb_accidents_enregistres].annee = annee;
    accidents[nb_accidents_enregistres].id_collision = id_collision;
    
    nb_accidents_enregistres++;

    if(nb_accidents_enregistres >= capacite){
        capacite = capacite * 2;
        Accident * tmp = realloc(accidents, capacite * sizeof(Accident));
    }

    if( tmp == NULL){
        printf("Erreur : réallocation mémoire impossible\n");
        free(accidents);
        exit(4);
    }

    accidents = tmp;
    accidents[nb_accidents_enregistres].annee = annee;
    accidents[nb_accidents_enregistres].id_collision = id_collision;
    
    nb_accidents_enregistres++;
  
}

void accident(Accident **accidents, int *capacite, int *nb_accidents_enregistres, int annee, int id_collision) {
    if (*nb_accidents_enregistres >= *capacite) {
       *capacite = *capacite * 2;

        Accident *tmp = realloc(*accidents, *capacite * sizeof(Accident));

        if (tmp == NULL) {
            printf("Erreur : réallocation mémoire impossible\n");
            free(*accidents);
            exit(4);
        }

        *accidents = tmp;
    }

    (*accidents)[*nb_accidents_enregistres].annee = annee;
    (*accidents)[*nb_accidents_enregistres].id_collision = id_collision;
    (*nb_accidents_enregistres)++;
}

int comparerAccidents(const void *a, const void *b) {
    const Accident *a1 = a;
    const Accident *a2 = b;

    if (a1->annee < a2->annee) {
        return -1;
    }

    if (a1->annee > a2->annee) {
        return 1;
    }

    if (a1->id_collision < a2->id_collision) {
        return -1;
    }

    if (a1->id_collision > a2->id_collision) {
        return 1;
    }

    return 0;
}

void trierAccidents(Accident *accidents, int nb_accidents_enregistres) { 

    for (int i = 0; i < nb_accidents_enregistres - 1; i++) {

        int min = i;

        for (int j = i + 1; j < nb_accidents_enregistres; j++) {

            if (accidents[j].annee < accidents[min].annee ||
                (accidents[j].annee == accidents[min].annee &&
                 accidents[j].id_collision < accidents[min].id_collision)) {

                min = j;
            }
        }

        Accident tmp = accidents[i];
        accidents[i] = accidents[min];
        accidents[min] = tmp;
    }
}

void compterAccidents(Statistiques_Annee tab[NB_ANNEES], Accident *accidents, int nb_accidents_enregistres) {
    for (int i = 0; i < nb_accidents_enregistres; i++) {
      if (i == 0 ||
            accidents[i].annee != accidents[i-1].annee ||
            accidents[i].id_collision != accidents[i-1].id_collision) {

            int indice = accidents[i].annee - 2005;

            tab[indice].nb_accidents++;
        }
    }
}
