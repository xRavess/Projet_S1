#include <stdio.h>
#include <stdlib.h>
#include "age_data.h"


/*  1. LECTURE DU FICHIER ET CONSTRUCTION DE LA LISTE CHAINEE */

int calculerAge(Victime* v) {
    return v->annee_incident - v->annee_naissance;
}


int victimeValide(Victime* v) { // Vérifie qu'une victime est exploitable : renvoie 1 si oui, 0 sinon
    if (v->role < 1 || v->role > 3) {
        return 0;
    }
    if (v->annee_naissance <= 0 || v->annee_naissance > v->annee_incident) {
        return 0;
    }
    if (calculerAge(v) > 120) {
        return 0;
    }
    return 1;
}


// Insère un nouvel âge en gardant l'ordre croissant / met à jour les compteurs existants
ChainonAge* insererOuMettreAJourAge(ChainonAge* tete, Victime* v) {
    int age = calculerAge(v);

    int g = v->genre;     // Le sujet dit "autre si non relevé" : tout genre différent de 1 ou 2 devient 3
    if (g != 1 && g != 2) {
        g = 3;
    }
    int r = v->role;   // déjà vérifié par victimeValide (1, 2 ou 3)

    // Parcourir la liste pour voir si cet âge existe déjà
    ChainonAge* temp = tete;
    while (temp != NULL) {
        if (temp->stats.age == age) {
            // L'âge existe : on incrémente la case croisée (-1 car le tableau commence à 0)
            temp->stats.compteurs[g - 1][r - 1]++;
            return tete;
        }
        temp = temp->suivant;
    }

    // L'âge n'existe pas : on crée un nouveau chaînon
    ChainonAge* nv = (ChainonAge*)malloc(sizeof(ChainonAge));
    if (nv == NULL) {
        printf("Erreur : memoire insuffisante.\n");
        exit(1);
    }

    nv->stats.age = age;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            nv->stats.compteurs[i][j] = 0;
        }
    }
    nv->stats.compteurs[g - 1][r - 1] = 1;
    nv->suivant = NULL;

    // Insertion au début
    if (tete == NULL || age < tete->stats.age) {
        nv->suivant = tete;
        return nv;
    }

    // Insertion au milieu ou à la fin
    ChainonAge* courant = tete;
    while (courant->suivant != NULL && courant->suivant->stats.age < age) {
        courant = courant->suivant;
    }
    nv->suivant = courant->suivant;
    courant->suivant = nv;

    return tete;
}


// Charge le fichier CSV et remplit la liste chaînée des âges
// nbValides et nbIgnorees sont des pointeurs pour "renvoyer" les deux compteurs au menu
ChainonAge* chargerFichierCSV(char* nomFichier, int* nbValides, int* nbIgnorees) {
    ChainonAge* tete = NULL;
    char ligne[1000];
    *nbValides = 0;
    *nbIgnorees = 0;

    FILE* fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", nomFichier);
        exit(1);
    }

    // La première ligne contient les titres des colonnes : on la saute
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        printf("Erreur : le fichier %s est vide.\n", nomFichier);
        exit(1);
    }

    // Lire le fichier ligne par ligne jusqu'à la fin
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {

        // Une ligne vide (souvent la dernière du fichier) n'est pas une erreur
        if (ligne[0] == '\n' || ligne[0] == '\r') {
            continue;
        }

        Victime v;
        int collision_id, vehicule_id, location, severity, purpose;
        // Variables temporaires pour les colonnes dont AGE_DATA n'a pas besoin

        // Colonnes : year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose
        int elementsLus = sscanf(ligne, "%d;%d;%d;%d;%d;%d;%d;%d;%d",
                                 &v.annee_incident,
                                 &collision_id,
                                 &vehicule_id,
                                 &location,
                                 &v.role,
                                 &severity,
                                 &v.genre,
                                 &v.annee_naissance,
                                 &purpose);

        // On garde la ligne seulement si les 9 colonnes sont lues ET cohérentes
        if (elementsLus == 9 && victimeValide(&v)) {
            tete = insererOuMettreAJourAge(tete, &v);
            (*nbValides)++;
        } else {
            (*nbIgnorees)++;
        }
    }

    fclose(fichier);

    if (*nbValides == 0) {
        printf("Erreur : aucune donnee exploitable dans %s.\n", nomFichier);
        exit(1);
    }
    return tete;
}


// Libère toute la mémoire de la liste chaînée des âges
void libererListeAge(ChainonAge* tete) {
    ChainonAge* courant = tete;
    while (courant != NULL) {
        ChainonAge* suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
}


/* =====================================================================
   2. CALCULS (FILTRES ET TRANCHES D'AGE)
   ===================================================================== */

/* Nombre de victimes d'un âge selon les filtres choisis :
  - filtreGenre : 0 (tous), 1 (homme), 2 (femme), 3 (autre)
  - filtreRole  : 0 (tous), 1 (conducteur), 2 (passager), 3 (piéton) */
int obtenirStatistiquesFiltrees(StatsAge stats, int filtreGenre, int filtreRole) {
    int total = 0;

    // Cas 1 : genre précis ET rôle précis (ex : femmes piétonnes)
    if (filtreGenre != 0 && filtreRole != 0) {
        return stats.compteurs[filtreGenre - 1][filtreRole - 1];
    }

    // Cas 2 : genre précis, tous les rôles
    if (filtreGenre != 0 && filtreRole == 0) {
        for (int r = 0; r < 3; r++) {
            total += stats.compteurs[filtreGenre - 1][r];
        }
        return total;
    }

    // Cas 3 : rôle précis, tous les genres
    if (filtreGenre == 0 && filtreRole != 0) {
        for (int g = 0; g < 3; g++) {
            total += stats.compteurs[g][filtreRole - 1];
        }
        return total;
    }

    // Cas 4 : aucun filtre
    for (int g = 0; g < 3; g++) {
        for (int r = 0; r < 3; r++) {
            total += stats.compteurs[g][r];
        }
    }
    return total;
}


// Nombre de victimes dont l'âge est entre ageDebut et ageFin (inclus), avec les filtres
// Si ageDebut == ageFin, on obtient le nombre pour un seul âge
int compterTranche(ChainonAge* tete, int ageDebut, int ageFin, int filtreGenre, int filtreRole) {
    int total = 0;
    ChainonAge* temp = tete;
    while (temp != NULL) {
        if (temp->stats.age >= ageDebut && temp->stats.age <= ageFin) {
            total += obtenirStatistiquesFiltrees(temp->stats, filtreGenre, filtreRole);
        }
        temp = temp->suivant;
    }
    return total;
}


// La liste est triée : le plus grand âge est dans le dernier chaînon
int ageMaximum(ChainonAge* tete) {
    ChainonAge* temp = tete;
    while (temp->suivant != NULL) {
        temp = temp->suivant;
    }
    return temp->stats.age;
}


/* =====================================================================
   3. AFFICHAGES
   ===================================================================== */

// Dessine une barre de '#' proportionnelle à valeur / max, toujours sur LARGEUR_BARRE caractères
// aDroite = 1 : la barre est collée à droite (côté hommes de la pyramide)
void afficherBarre(int valeur, int max, int aDroite) {
    int nb = valeur * LARGEUR_BARRE / max;
    if (valeur > 0 && nb == 0) {
        nb = 1;   // une valeur non nulle a toujours au moins un '#'
    }

    if (aDroite == 1) {
        for (int i = nb; i < LARGEUR_BARRE; i++) printf(" ");
    }
    for (int i = 0; i < nb; i++) printf("#");
    if (aDroite == 0) {
        for (int i = nb; i < LARGEUR_BARRE; i++) printf(" ");
    }
}


// Affiche "25" ou "20-29" sur 7 caractères selon la taille des tranches
void afficherAge(int ageDebut, int tranche) {
    if (tranche == 1) {
        printf("%7d", ageDebut);
    } else {
        printf("%3d-%3d", ageDebut, ageDebut + tranche - 1);
    }
}


// Pyramide des âges : hommes à gauche, femmes à droite, les plus jeunes en bas
void afficherPyramide(ChainonAge* tete, int filtreRole, int tranche) {
    int ageMax = ageMaximum(tete);
    // On arrondit au multiple de la tranche pour avoir des tranches "propres" (20-29 et pas 23-32)
    int debutMin = (tete->stats.age / tranche) * tranche;
    int debutMax = (ageMax / tranche) * tranche;

    // ÉTAPE A : totaux et plus grande valeur (pour l'échelle des barres)
    int totalHommes = compterTranche(tete, 0, ageMax, 1, filtreRole);
    int totalFemmes = compterTranche(tete, 0, ageMax, 2, filtreRole);
    int totalAutres = compterTranche(tete, 0, ageMax, 3, filtreRole);
    int total = totalHommes + totalFemmes + totalAutres;

    if (total == 0) {
        printf("\nAucune donnee ne correspond aux filtres selectionnes.\n");
        return;
    }

    int max = 0;
    for (int debut = debutMin; debut <= debutMax; debut += tranche) {
        int h = compterTranche(tete, debut, debut + tranche - 1, 1, filtreRole);
        int f = compterTranche(tete, debut, debut + tranche - 1, 2, filtreRole);
        if (h > max) max = h;
        if (f > max) max = f;
    }

    // ÉTAPE B : affichage, du plus vieux (en haut) au plus jeune (en bas)
    printf("\n================================================================================\n");
    printf("     PYRAMIDE DES AGES PAR GENRE");
    if (filtreRole == 1) printf(" - CONDUCTEURS");
    if (filtreRole == 2) printf(" - PASSAGERS");
    if (filtreRole == 3) printf(" - PIETONS");
    printf("\n     Total des victimes prises en compte : %d\n", total);
    printf("================================================================================\n");
    printf("                               HOMMES |   AGE   | FEMMES\n");

    for (int debut = debutMax; debut >= debutMin; debut -= tranche) {
        int h = compterTranche(tete, debut, debut + tranche - 1, 1, filtreRole);
        int f = compterTranche(tete, debut, debut + tranche - 1, 2, filtreRole);

        if (h + f > 0) {
            printf("%5.1f%% ", (float)h / total * 100);
            afficherBarre(h, max, 1);
            printf(" | ");
            afficherAge(debut, tranche);
            printf(" | ");
            afficherBarre(f, max, 0);
            printf(" %5.1f%%\n", (float)f / total * 100);
        }
    }

    printf("================================================================================\n");
    printf("Hommes : %d (%.1f%%)  Femmes : %d (%.1f%%)  Autres / non releve : %d (%.1f%%)\n",
           totalHommes, (float)totalHommes / total * 100,
           totalFemmes, (float)totalFemmes / total * 100,
           totalAutres, (float)totalAutres / total * 100);
    printf("================================================================================\n\n");
}


// Pour chaque âge : sa part dans le total + la répartition conducteurs / passagers / piétons
void afficherRepartitionRoles(ChainonAge* tete, int filtreGenre, int tranche) {
    int ageMax = ageMaximum(tete);
    int debutMin = (tete->stats.age / tranche) * tranche;
    int debutMax = (ageMax / tranche) * tranche;

    // ÉTAPE A : totaux et plus grande valeur
    int totalCond = compterTranche(tete, 0, ageMax, filtreGenre, 1);
    int totalPass = compterTranche(tete, 0, ageMax, filtreGenre, 2);
    int totalPiet = compterTranche(tete, 0, ageMax, filtreGenre, 3);
    int total = totalCond + totalPass + totalPiet;

    if (total == 0) {
        printf("\nAucune donnee ne correspond aux filtres selectionnes.\n");
        return;
    }

    int max = 0;
    for (int debut = debutMin; debut <= debutMax; debut += tranche) {
        int n = compterTranche(tete, debut, debut + tranche - 1, filtreGenre, 0);
        if (n > max) max = n;
    }

    // ÉTAPE B : affichage
    printf("\n================================================================================\n");
    printf("     REPARTITION PAR TYPE D'USAGER");
    if (filtreGenre == 1) printf(" - HOMMES");
    if (filtreGenre == 2) printf(" - FEMMES");
    if (filtreGenre == 3) printf(" - AUTRES");
    printf("\n     Total des victimes prises en compte : %d\n", total);
    printf("     (Cond. / Pass. / Pieton = repartition parmi les victimes de cet age)\n");
    printf("================================================================================\n");
    printf("    AGE |                                | %% total |  Cond.  Pass. Pieton\n");

    for (int debut = debutMin; debut <= debutMax; debut += tranche) {
        int fin = debut + tranche - 1;
        int c = compterTranche(tete, debut, fin, filtreGenre, 1);
        int p = compterTranche(tete, debut, fin, filtreGenre, 2);
        int pi = compterTranche(tete, debut, fin, filtreGenre, 3);
        int n = c + p + pi;

        if (n > 0) {
            afficherAge(debut, tranche);
            printf(" | ");
            afficherBarre(n, max, 0);
            printf(" | %6.2f%% | %5.1f%% %5.1f%% %5.1f%%\n",
                   (float)n / total * 100,
                   (float)c / n * 100, (float)p / n * 100, (float)pi / n * 100);
        }
    }

    printf("================================================================================\n");
    printf("Conducteurs : %d (%.1f%%)  Passagers : %d (%.1f%%)  Pietons : %d (%.1f%%)\n",
           totalCond, (float)totalCond / total * 100,
           totalPass, (float)totalPass / total * 100,
           totalPiet, (float)totalPiet / total * 100);
    printf("================================================================================\n\n");
}


// Répartition par âge d'un groupe précis (ex : femmes piétonnes)
void afficherDistribution(ChainonAge* tete, int filtreGenre, int filtreRole, int tranche) {
    int ageMax = ageMaximum(tete);
    int debutMin = (tete->stats.age / tranche) * tranche;
    int debutMax = (ageMax / tranche) * tranche;

    // ÉTAPE A : total et plus grande valeur
    int total = compterTranche(tete, 0, ageMax, filtreGenre, filtreRole);
    if (total == 0) {
        printf("\nAucune donnee ne correspond aux filtres selectionnes.\n");
        return;
    }

    int max = 0;
    for (int debut = debutMin; debut <= debutMax; debut += tranche) {
        int n = compterTranche(tete, debut, debut + tranche - 1, filtreGenre, filtreRole);
        if (n > max) max = n;
    }

    // ÉTAPE B : affichage
    printf("\n================================================================================\n");
    printf("     RESULTATS - POURCENTAGES PAR AGE\n");
    printf("     Total des victimes prises en compte : %d\n", total);
    printf("================================================================================\n");

    for (int debut = debutMin; debut <= debutMax; debut += tranche) {
        int n = compterTranche(tete, debut, debut + tranche - 1, filtreGenre, filtreRole);
        if (n > 0) {
            afficherAge(debut, tranche);
            printf(" | ");
            afficherBarre(n, max, 0);
            printf(" | %6.2f%% (%d)\n", (float)n / total * 100, n);
        }
    }
    printf("================================================================================\n\n");
}


/* =====================================================================
   4. MENU INTERACTIF
   ===================================================================== */

// Lit un nombre entre min et max, et redemande tant que la saisie est mauvaise
int lireChoix(int min, int max) {
    int choix;
    int lu;
    int c;

    while (1) {
        printf("Votre choix (%d a %d) : ", min, max);
        lu = scanf("%d", &choix);

        // Plus rien à lire au clavier (Ctrl+D) : on renvoie min pour ne pas boucler à l'infini
        if (lu == EOF) {
            printf("\n");
            return min;
        }

        // On vide le reste de la ligne (sinon une lettre tapée resterait bloquée pour toujours)
        do {
            c = getchar();
        } while (c != '\n' && c != EOF);

        if (lu == 1 && choix >= min && choix <= max) {
            return choix;
        }
        printf("Saisie invalide, recommencez.\n");
    }
}


// Menu principal du mode AGE_DATA : l'utilisateur consulte autant qu'il veut
void menuAgeData(ChainonAge* tete) {
    int choix;
    int choixGenre = 0;
    int choixRole = 0;
    int tranche = 1;   // 1 = âge par âge

    do {
        printf("\n--------------- MENU AGE_DATA ---------------\n");
        printf("  1 : Pyramide des ages (hommes / femmes)\n");
        printf("  2 : Repartition par type d'usager (conducteur / passager / pieton)\n");
        printf("  3 : Choisir un groupe precis (ex : femmes pietonnes)\n");
        if (tranche == 1) {
            printf("  4 : Regrouper par tranches d'age (actuellement : age par age)\n");
        } else {
            printf("  4 : Regrouper par tranches d'age (actuellement : %d ans)\n", tranche);
        }
        printf("  0 : Quitter\n");
        choix = lireChoix(0, 4);

        if (choix == 1 || choix == 3) {
            printf("\nQuel role souhaitez-vous consulter ?\n");
            printf("  0 : Tous les roles\n  1 : Conducteurs\n  2 : Passagers\n  3 : Pietons\n");
            choixRole = lireChoix(0, 3);
        }
        if (choix == 2 || choix == 3) {
            printf("\nQuel genre souhaitez-vous consulter ?\n");
            printf("  0 : Tous les genres\n  1 : Hommes\n  2 : Femmes\n  3 : Autres\n");
            choixGenre = lireChoix(0, 3);
        }

        if (choix == 1) {
            afficherPyramide(tete, choixRole, tranche);
        } else if (choix == 2) {
            afficherRepartitionRoles(tete, choixGenre, tranche);
        } else if (choix == 3) {
            afficherDistribution(tete, choixGenre, choixRole, tranche);
        } else if (choix == 4) {
            printf("\nTaille d'une tranche en annees (1 = age par age, 10 = 0-9, 10-19...)\n");
            tranche = lireChoix(1, 50);
        }
    } while (choix != 0);
}


// Fonction appelée par le main : charge le fichier, lance le menu, libère la mémoire
void lancerModeAge(char* nomFichier) {
    int nbValides, nbIgnorees;

    printf("Chargement du fichier %s...\n", nomFichier);
    ChainonAge* tete = chargerFichierCSV(nomFichier, &nbValides, &nbIgnorees);
    printf("Chargement termine : %d victimes prises en compte, %d lignes ignorees\n", nbValides, nbIgnorees);
    printf("(lignes ignorees = donnees manquantes ou incoherentes)\n");

    menuAgeData(tete);

    libererListeAge(tete);
    printf("Memoire liberee. Au revoir !\n");
}
