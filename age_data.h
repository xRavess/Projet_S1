#ifndef AGE_DATA_H
#define AGE_DATA_H

#define LARGEUR_BARRE 30   // nombre de '#' de la plus grande barre


// UNE personne (une ligne lue dans le CSV)
typedef struct {
    int annee_incident;
    int annee_naissance;
    int role;   // 1: conducteur, 2: passager, 3: piéton
    int genre;  // 1: masculin, 2: féminin, 3: autre
} Victime_a;


// Listiques cumulées pour UN âge précis
typedef struct {
    int age;
    int compteurs[3][3];   // compteurs[genre - 1][role - 1]
} StatsAge;


// Le chaînon de la liste chaînée triée par âge
typedef struct ChainonAge {
    StatsAge stats;
    struct ChainonAge* suivant;
} ChainonAge;


// Chargement et construction de la liste
int calculerAge(Victime_a* v);
int victimeValide(Victime_a* v);
ChainonAge* insererOuMettreAJourAge(ChainonAge* tete, Victime_a* v);
ChainonAge* chargerFichierCSV(char* nomFichier, int* nbValides, int* nbIgnorees);
void libererListeAge(ChainonAge* tete);

// Calculs
int obtenirStatistiquesFiltrees(StatsAge stats, int filtreGenre, int filtreRole);
int compterTranche(ChainonAge* tete, int ageDebut, int ageFin, int filtreGenre, int filtreRole);
int ageMaximum(ChainonAge* tete);

// Affichages
void afficherBarre(int valeur, int max, int aDroite);
void afficherAge(int ageDebut, int tranche);
void afficherPyramide(ChainonAge* tete, int filtreRole, int tranche);
void afficherRepartitionRoles(ChainonAge* tete, int filtreGenre, int tranche);
void afficherDistribution(ChainonAge* tete, int filtreGenre, int filtreRole, int tranche);

// Menu
int lireChoix(int min, int max);
void menuAgeData(ChainonAge* tete);
void lancerModeAge(char* nomFichier);

#endif
