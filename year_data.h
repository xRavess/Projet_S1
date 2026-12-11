#ifndef YEAR_DATA_H
#define YEAR_DATA_H
#define NB_ANNEES 20

typedef struct Statistiques_Annee {
    int annee;
    int nb_accidents;
    int nb_indemnes;
    int nb_morts;
    int nb_blesses_graves;
    int nb_blesses_legers;
} Statistiques_Annee;

typedef struct Victime_Year{
    int annee;
    int id_collision;
    int id_vehicule;
    int emplacement;
    int type_utilisateur;
    int gravite;
    int genre;
    int annee_naissance;
    int motif_trajet;
}Victime_Year;

typedef struct Accident {
    int annee;
    int id_collision; 
}Accident;

void initialiserAnnees(Statistiques_Annee tab[NB_ANNEES]);

void compterGravite(Statistiques_Annee tab[NB_ANNEES], int annee, int gravite);

void afficherStatistiques(int annee, Statistiques_Annee tab[NB_ANNEES]);

void menuAnnee(Statistiques_Annee tab[NB_ANNEES]);

void traiterVictime(Statistiques_Annee tab[NB_ANNEES], Victime_Year v);

void accident(Accident **accidents, int *capacite, int *nb_accidents_enregistres, int annee, int id_collision);

int comparerAccidents(const void *a, const void *b);

void trierAccidents(Accident *accidents, int nb_accidents_enregistres);

void compterAccidents(Statistiques_Annee tab[NB_ANNEES], Accident *accidents, int nb_accidents_enregistres);

void lireCSV(const char *nom_fichier, Statistiques_Annee tab[NB_ANNEES], Accident **accidents, int *capacite, int *nb_accidents_enregistres);

void modeYearData(const char *chemin);

#endif
