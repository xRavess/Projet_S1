#include <stdio.h>
#include <stdlib.h>


// Représente UNE personne (une ligne lue dans le CSV)
typedef struct {   
    int annee_incident;
    int annee_naissance;
    int role;   // 1: conducteur, 2: passager, 3: piéton
    int genre;  // 1: masculin, 2: féminin, 3: autre
} Victime;



// Représente les statistiques cumulées pour UN âge précis
typedef struct {    
    int age;
    int compteurs[4][4];     // Tableau croisé : compteurs[genre][role]
} StatsAge;



// Le maillon de la liste chaînée triée par âge
typedef struct NodeAge {
    StatsAge stats;          
    struct NodeAge* suivant; 
} NodeAge;



// Calcule l'âge d'une victime lors de l'incident
int calculerAge(Victime* v, int annee_incident){
    if (v == NULL){
        exit(1);
    }
    return (annee_incident - v->annee_naissance);
}



// Insère un nouvel âge en gardant l'ordre croissant / met à jour les compteurs existants
NodeAge* insererOuMettreAJourAge(NodeAge* tete, Victime* v, int annee_incident) {
    if (v == NULL) return tete;
    
    int age = calculerAge(v, annee_incident);
    
   // Normalisation sécurisée 
    int g;
    if (v->genre >= 1 && v->genre <= 3) {
        g = v->genre;
    } else {
        g = 3; // Valeur par défaut de sécurité
    }

    int r;
    if (v->role >= 1 && v->role <= 3) {
        r = v->role;
    } else {
        r = 3; 
    }
    //Parcourir la liste pour voir si cet âge existe déjà
    NodeAge* temp = tete;
    while(temp != NULL){
        if (temp->stats.age == age){
            // L'âge existe : on incrémente la case croisée correspondante
            temp->stats.compteurs[g][r]++;
            return tete; // On retourne la tête de liste inchangée
        }
        temp = temp->suivant;
    }
    
    //L'âge n'existe pas, on crée un nouveau maillon
    NodeAge* nv = (NodeAge*)malloc(sizeof(NodeAge));
    if(nv == NULL){
        return tete;
    }
    
    nv->stats.age = age;     
    
    // Initialisation de toute la matrice des compteurs à 0
    for(int i = 0; i < 4; i++){
        for(int j = 0; j < 4; j++){
            nv->stats.compteurs[i][j] = 0;
        }
    }
    
    nv->stats.compteurs[g][r] = 1;
    nv->suivant = NULL;

    //Insertion triée dans la liste chaînée
    if (tete == NULL || age < tete->stats.age) {   //au début
        nv->suivant = tete;
        return nv; 
    }

    NodeAge* courant = tete;   //milieu ou fin
    while (courant->suivant != NULL && courant->suivant->stats.age < age) {
        courant = courant->suivant;
    }
    
    nv->suivant = courant->suivant;
    courant->suivant = nv;
    
    return tete;
}



// 3. LA FONCTION DE FILTRAGE (Pour le Menu)
/* Permet de récupérer les stats selon les choix de l'utilisateur :
  - filtreGenre : 0 (tous), 1 (homme), 2 (femme), 3 (autre)
  - filtreRole  : 0 (tous), 1 (conducteur), 2 (passager), 3 (piéton) */
int obtenirStatistiquesFiltrees(StatsAge stats, int filtreGenre, int filtreRole) {
    int total = 0;

    // Cas 1 : Genre précis ET Rôle précis (ex: Femmes piétonnes -> genre 2, rôle 3)
    if (filtreGenre != 0 && filtreRole != 0) {
        return stats.compteurs[filtreGenre][filtreRole];
    }
    
    // Cas 2 : Genre précis, mais TOUS les rôles 
    if (filtreGenre != 0 && filtreRole == 0) {
        for (int r = 1; r <= 3; r++) {
            total += stats.compteurs[filtreGenre][r];
        }
        return total;
    }
    
    // Cas 3 : Rôle précis, mais TOUS les genres 
    if (filtreGenre == 0 && filtreRole != 0) {
        for (int g = 1; g <= 3; g++) {
            total += stats.compteurs[g][filtreRole];
        }
        return total;
    }
    
    // Cas 4 : Aucun filtre, on prend tout le monde pour cet âge
    for (int g = 1; g <= 3; g++) {
        for (int r = 1; r <= 3; r++) {
            total += stats.compteurs[g][r];
        }
    }
    return total;
}



// Libère toute la mémoire de la liste chaînée des âges
void libererListeAge(NodeAge* tete) {
    NodeAge* courant = tete;
    while (courant != NULL) {
        NodeAge* suivant = courant->suivant;
        free(courant); 
        courant = suivant; 
    }
}


// 4. FONCTION D'AFFICHAGE DE LA PYRAMIDE (Avec pourcentages et filtres)
void afficherPyramideAvecPourcentages(NodeAge* tete, int filtreGenre, int filtreRole) {
    if (tete == NULL) {
        printf("Aucune donnee d'age a afficher.\n");
        return;
    }

    // ÉTAPE A : Calculer le total global de toutes les victimes correspondant aux filtres
    // On parcourt toute la liste pour sommer les effectifs de chaque âge
    int totalGlobal = 0;
    NodeAge* temp = tete;
    while (temp != NULL) {
        totalGlobal += obtenirStatistiquesFiltrees(temp->stats, filtreGenre, filtreRole);
        temp = temp->suivant;
    }

    // Sécurité : si aucun résultat ne correspond au filtre, on prévient l'utilisateur
    if (totalGlobal == 0) {
        printf("\nAucune donnee ne correspond aux filtres selectionnes.\n");
        return;
    }

    // En-tête du tableau de résultats
    printf("\n==================================================\n");
    printf("     RESULTATS - POURCENTAGES PAR AGE\n");
    printf("==================================================\n");
    printf("Total des victimes prises en compte : %d\n\n", totalGlobal);

    // ÉTAPE B : Parcourir à nouveau la liste pour afficher chaque âge et son pourcentage
    temp = tete;
    while (temp != NULL) {
        // Récupérer le nombre de victimes pour cet âge précis avec les filtres
        int effectifAge = obtenirStatistiquesFiltrees(temp->stats, filtreGenre, filtreRole);
        
        // On n'affiche que les âges qui ont au moins une victime
        if (effectifAge > 0) {
            // Calcul du pourcentage : (effectif de l'âge / total global) * 100
            // On fait un cast en (float) pour éviter la division entière
            float pourcentage = (float)effectifAge / totalGlobal * 100.0f;

            // Affichage de l'âge (aligné sur 3 caractères)
            printf("Age %3d | ", temp->stats.age);

            // Dessin de la barre graphique (par exemple : 1 caractère '#' pour chaque 0.5%)
            int nbCaracteres = (int)(pourcentage * 2); 
            for (int i = 0; i < nbCaracteres; i++) {
                printf("#");
            }

            // Affichage du pourcentage exact à la place du nombre brut (ex: 18.2%)
            printf(" (%.1f%%)\n", pourcentage);
        }

        temp = temp->suivant;
    }
    printf("==================================================\n\n");
}



// 5. MENU INTERACTIF POUR LE MODE AGE_DATA
void menuAgeData(NodeAge* tete) {
    int choixGenre, choixRole;

    printf("\n--- MENU FILTRES AGE_DATA ---\n");
    
    // Demande du filtre genre
    printf("Quel genre souhaitez-vous consulter ?\n");
    printf("  0 : Tous les genres\n");
    printf("  1 : Hommes\n");
    printf("  2 : Femmes\n");
    printf("  3 : Autres\n");
    printf("Votre choix : ");
    scanf("%d", &choixGenre);

    // Demande du filtre rôle
    printf("\nQuel role souhaitez-vous consulter ?\n");
    printf("  0 : Tous les roles\n");
    printf("  1 : Conducteurs\n");
    printf("  2 : Passagers\n");
    printf("  3 : Pietons\n");
    printf("Votre choix : ");
    scanf("%d", &choixRole);

    // Appel de la fonction d'affichage avec les choix de l'utilisateur
    afficherPyramideAvecPourcentages(tete, choixGenre, choixRole);
}
















// Fonction pour charger le fichier CSV et remplir la liste chaînée des âges
NodeAge* chargerFichierCSV(const char* nomFichier, NodeAge* tete) {
    FILE* fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        printf("Erreur : Impossible d'ouvrir le fichier %s\n", nomFichier);
        return tete;
    }

    char ligne[1000]; // tableau pour stocker chaque ligne lue

    // Le fichier CSV possède une première ligne avec les titres des colonnes, on la saute
    fgets(ligne, sizeof(ligne), fichier);

    // 2. Lire le fichier ligne par ligne jusqu'à la fin (EOF)
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        Victime v;
        int collision_id, vehicule_id, location, severity, purpose; 
        // Note : On déclare des variables temporaires pour les colonnes du CSV 
        // dont le mode AGE_DATA n'a pas besoin (comme l'ID de l'accident ou la gravité).

        // 3. Découper la ligne avec sscanf en respectant l'ordre des colonnes du sujet :
        // 1: year, 2: collision_id, 3: vehicule_id, 4: location, 5: user_type (rôle), 
        // 6: severity, 7: gender (genre), 8: birth_year, 9: purpose
        int elementsLus = sscanf(ligne, "%d;%d;%d;%d;%d;%d;%d;%d;%d",
                                 &v.annee_incident,
                                 &collision_id,
                                 &vehicule_id,
                                 &location,
                                 &v.role,       // Correspond au user_type (5ème colonne)
                                 &severity,
                                 &v.genre,      // Correspond au gender (7ème colonne)
                                 &v.annee_naissance,
                                 &purpose);

        // Si la ligne a bien 9 éléments valides, on l'ajoute à notre liste chaînée
        if (elementsLus == 9) {
            tete = insererOuMettreAJourAge(tete, &v, v.annee_incident);
        }
    }

    // 4. Fermer le fichier proprement
    fclose(fichier);
    
    printf("Chargement du fichier CSV termine avec succes !\n");
    return tete;
}




