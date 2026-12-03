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





