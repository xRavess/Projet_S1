#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"


// Initialiser le tableau des 20 années
void initialiserAnnees(Statistiques_Annee tab[NB_ANNEES]) {

    for (int i = 0; i < NB_ANNEES; i++) { // On parcourt les 20 cases

        tab[i].annee = 2005 + i;       // On associe une année à chaque case
        tab[i].nb_accidents = 0;      // Aucun accident au départ
        tab[i].nb_indemnes = 0;       // Aucun indemne au départ
        tab[i].nb_morts = 0;          // Aucun mort au départ
        tab[i].nb_blesses_graves = 0; // Aucun blessé grave au départ
        tab[i].nb_blesses_legers = 0; // Aucun blessé léger au départ
    }
}


// Compter les victimes selon leur gravité
void compterGravite(Statistiques_Annee tab[NB_ANNEES], int annee, int gravite) {

    int i = annee - 2005; // On transforme l'année en indice du tableau

    if (i < 0 || i >= NB_ANNEES) { // On vérifie que la case existe
        printf("Erreur : année invalide\n");
        exit(1);
    }

    if (gravite == 1) {
        tab[i].nb_indemnes++; // On ajoute un indemne
    }
    else if (gravite == 2) {
        tab[i].nb_morts++; // On ajoute un mort
    }
    else if (gravite == 3) {
        tab[i].nb_blesses_graves++; // On ajoute un blessé grave
    }
    else if (gravite == 4) {
        tab[i].nb_blesses_legers++; // On ajoute un blessé léger
    }
    else {
        return; // On ignore les valeurs de gravité non reconnues
    }
}


// Afficher les statistiques d'une année
void afficherStatistiques(int annee, Statistiques_Annee tab[NB_ANNEES]) {

    int i = annee - 2005; // On retrouve la case correspondant à l'année

    if (i < 0 || i >= NB_ANNEES) { // On vérifie que l'année est valide
        printf("Erreur : année invalide\n");
        return;
    }

    printf("\n----------------------------------------\n");
    printf("       STATISTIQUES DE L'ANNEE %d\n", annee);
    printf("\n----------------------------------------\n");

    printf("Nombre d'accidents       : %d\n", tab[i].nb_accidents);
    printf("Nombre d'indemnes        : %d\n", tab[i].nb_indemnes);
    printf("Nombre de morts          : %d\n", tab[i].nb_morts);
    printf("Nombre de blesses graves : %d\n", tab[i].nb_blesses_graves);
    printf("Nombre de blesses legers : %d\n", tab[i].nb_blesses_legers);

    printf("\n----------------------------------------\n");
}


// Créer le menu de YEAR_DATA
void menuAnnee(Statistiques_Annee tab[NB_ANNEES]) {

    int annee;

    printf("\n---------------------------------------\n");
    printf("          CRASH TECH - YEAR_DATA\n");
    printf("\n----------------------------------------\n");

    printf("\nSaisir une annee entre 2005 et 2024.\n");
    printf("Saisir 0 pour quitter.\n");

    do {
        printf("\nVotre choix : ");

        if (scanf("%d", &annee) != 1) {
            printf("Erreur de saisie\n");
            return;
        }

        if (annee >= 2005 && annee <= 2024) {
            afficherStatistiques(annee, tab);
        }
        else if (annee != 0) {
            printf("Annee invalide, veuillez reessayer.\n");
        }

    } while (annee != 0);

    printf("\nFin du programme\n");
}


// Traiter les informations d'une victime
void traiterVictime(Statistiques_Annee tab[NB_ANNEES], Victime_Year v) {

    int annee = v.annee;     // On récupère l'année de l'accident
    int gravite = v.gravite; // On récupère la gravité de la victime

    compterGravite(tab, annee, gravite); // On compte la victime
}


// Enregistrer les accidents dans un tableau dynamique
void accident(Accident **accidents, int *capacite, int *nb_accidents_enregistres, int annee, int id_collision) {

    if (*nb_accidents_enregistres >= *capacite) { // Si le tableau est plein

        *capacite = *capacite * 2; // On double sa capacité

        Accident *tmp = realloc(*accidents, *capacite * sizeof(Accident));

        if (tmp == NULL) {

            printf("Erreur : réallocation mémoire impossible\n");

            free(*accidents);
            exit(4);
        }

        *accidents = tmp; // On récupère l'adresse du tableau agrandi
    }

    // On ajoute l'année dans la prochaine case disponible
    (*accidents)[*nb_accidents_enregistres].annee = annee;

    // On ajoute l'identifiant dans cette même case
    (*accidents)[*nb_accidents_enregistres].id_collision = id_collision;

    (*nb_accidents_enregistres)++; // On augmente le nombre de cases occupées
}


// Comparer deux accidents
int comparerAccidents(const void *a, const void *b) {

    const Accident *a1 = a; // On récupère le premier accident
    const Accident *a2 = b; // On récupère le deuxième accident

    if (a1->annee < a2->annee) {
        return -1;
    }

    if (a1->annee > a2->annee) {
        return 1;
    }

    // Si les années sont identiques, on compare les identifiants

    if (a1->id_collision < a2->id_collision) {
        return -1;
    }

    if (a1->id_collision > a2->id_collision) {
        return 1;
    }

    return 0; // Même année et même identifiant
}


// Trier les accidents par année puis par identifiant
// Ce tri permet de regrouper les doublons afin de compter chaque accident une seule fois
void trierAccidents(Accident *accidents, int nb_accidents_enregistres) {

    qsort(accidents, nb_accidents_enregistres,
          sizeof(Accident), comparerAccidents);
}


// Compter les accidents sans doublons
void compterAccidents(Statistiques_Annee tab[NB_ANNEES], Accident *accidents, int nb_accidents_enregistres) {

    for (int i = 0; i < nb_accidents_enregistres; i++) { // On parcourt le tableau des accidents après l'avoir trié

        // On compte l'accident si :
        // C'est le premier accident du tableau
        // OU son année est différente de celle du précédent
        // OU son identifiant est différent de celui du précédent

        if (i == 0 || accidents[i].annee != accidents[i-1].annee || accidents[i].id_collision != accidents[i-1].id_collision) {
            
            int indice = accidents[i].annee - 2005; // On retrouve la bonne case

            if (indice >= 0 && indice < NB_ANNEES) { // On vérifie les bornes

                tab[indice].nb_accidents++;
            }
        }
    }
}


// Lire et traiter les données du fichier CSV
void lireCSV(const char *nom_fichier,
             Statistiques_Annee tab[NB_ANNEES],
             Accident **accidents,
             int *capacite,
             int *nb_accidents_enregistres) {

    FILE *fichier = fopen(nom_fichier, "r");

    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier\n");
        exit(1);
    }

    char ligne[256];

    // On passe la première ligne contenant les noms des colonnes
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        fclose(fichier);
        return;
    }

    Victime_Year v;

    // On récupère les neuf informations de chaque victime
    while (fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d",
                  &v.annee,
                  &v.id_collision,
                  &v.id_vehicule,
                  &v.emplacement,
                  &v.type_utilisateur,
                  &v.gravite,
                  &v.genre,
                  &v.annee_naissance,
                  &v.motif_trajet) == 9) {

        traiterVictime(tab, v); // On compte la victime selon sa gravité

        // On enregistre l'accident dans le tableau dynamique
        accident(accidents, capacite, nb_accidents_enregistres,
                 v.annee, v.id_collision);
    }

    fclose(fichier);
}


// Lancer le mode YEAR_DATA
void modeYearData(const char *chemin) {

    Statistiques_Annee tab[NB_ANNEES];

    initialiserAnnees(tab);

    int capacite = 100000;
    int nb_accidents_enregistres = 0;

    Accident *accidents = malloc(capacite * sizeof(Accident));

    if (accidents == NULL) {
        printf("Erreur : allocation mémoire impossible\n");
        exit(1);
    }

    lireCSV(chemin, tab, &accidents, &capacite,
            &nb_accidents_enregistres);

    trierAccidents(accidents, nb_accidents_enregistres);

    compterAccidents(tab, accidents, nb_accidents_enregistres);

    free(accidents);

    menuAnnee(tab);
}

