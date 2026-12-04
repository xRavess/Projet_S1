#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include<string.h>

#define max(a,b) ((a)>(b) ? (a):(b))
#define min(a,b) ((a)<(b) ? (a):(b))

typedef struct victime{
    uint8_t age;
    uint8_t type;
    uint8_t genre;
    uint8_t gravite;
    struct victime * suivant;
} Victime;

typedef struct vehicule{
    char id[4];
    int8_t trajet;
    Victime *victimes;
    struct vehicule * suivant;
} Vehicule;

typedef struct arbre{
	uint64_t cle;   //année * 100000000 + collision_id
	struct arbre * fg;
	struct arbre * fd;
    Vehicule *vehicules;
	int8_t eq;
}Arbre;

/*On utilise uint8_t et uint64_t pour une meilleur gestion de l'espace.
Aussi pour etre sur que la taille souhaite soit pris en compte sur tout les ordinateurs, meme windows en 32bit.*/


Victime * creerVictime(uint8_t age, uint8_t type, uint8_t genre, uint8_t gravite){
    Victime *v = malloc(sizeof(Victime));
    if(v==NULL){
        printf("Erreur de segmentation");
        exit(1);
    }

    v->age = age;
    v->type = type;
    v->genre = genre;
    v-> gravite = gravite;
    v->suivant = NULL;

    return v;
}

Vehicule * creerVehicule(const char *id, int8_t trajet){
    Vehicule *v = malloc(sizeof(Vehicule));
    if(v==NULL){
        printf("Erreur de segmentation");
        exit(1);
    }

    strncpy(v->id, id, 3);
    v->id[3] = '\0';
    v->trajet = trajet;
    v->victimes = NULL;
    v->suivant = NULL;
    return v;
}

Vehicule * rechercherVehicule(Arbre *a, const char *id){
    for(Vehicule *v  = a->vehicules; v!=NULL; v = v->suivant){
        if(strncmp(v->id, id, 3) == 0 ) return v;
    }
    return NULL;
}

void ajouterVictime(Vehicule *v, Victime *vic){
    vic->suivant = v->victimes;
    v->victimes = vic;
}

Arbre * creerAVL(uint64_t cle){
    Arbre * nouveau = malloc(sizeof(Arbre));
    if(nouveau == NULL){
        printf("Erreur de segmentation");
        exit(1);
    }

    nouveau->cle = cle;
    nouveau->fg = NULL;
    nouveau->fd = NULL;
    nouveau->vehicules = NULL;
    nouveau->eq = 0;

    return nouveau;
}

Arbre * rotationGauche(Arbre *a){
    Arbre *pivot = a->fd;
    int eq_a = a->eq, eq_p = pivot->eq;

    a->fd = pivot->fg;
    pivot->fg = a;
    a->eq = eq_a - max(eq_p, 0) - 1;
    pivot->eq = min(min(eq_a - 2, eq_a + eq_p - 2), eq_p - 1);
    return pivot;
}

Arbre * rotationDroite(Arbre *a){
    Arbre *pivot = a->fg;
    int eq_a = a->eq, eq_p = pivot->eq;

    a->fg = pivot->fd;
    pivot->fd = a;
    a->eq = eq_a - min(eq_p, 0) + 1;
    pivot->eq = max(max(eq_a + 2, eq_a + eq_p + 2), eq_p + 1);
    return pivot;
}

Arbre * doubleRotationGauche(Arbre *a){
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

Arbre * doubleRotationDroite(Arbre *a){
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}

Arbre * equilibrerAVL(Arbre * a){
    if(a->eq >= 2){
        if(a->fd->eq >= 0) return rotationGauche(a);
        return doubleRotationGauche(a);
    }
    if(a->eq <= -2){
        if(a->fg->eq <= 0) return rotationDroite(a);
        return doubleRotationDroite(a);
    }
    return a;
}


Arbre * insererAVL(Arbre * a, uint64_t cle, int *h, Arbre **noeud){
    if(a == NULL){
        *h = 1;
        a = creerAVL(cle);
        *noeud = a;
        return a;
    }
    if(cle == a->cle){
        *h = 0;
        *noeud = a;
        return a;
    }
    if(cle < a->cle){
        a->fg = insererAVL(a->fg, cle, h, noeud);
        *h = -*h;
    } else {
        a->fd = insererAVL(a->fd, cle, h, noeud);
    }
    if(*h != 0){
        a->eq += *h;
        a = equilibrerAVL(a);
        *h = (a->eq == 0) ? 0 : 1;
    }
    return a;
}


void afficherInfixe(Arbre * a){
    if(a == NULL) return;
    afficherInfixe(a->fg);
    printf("%llu (eq=%d)\n", (unsigned long long)a->cle, a->eq);
    afficherInfixe(a->fd);
}


int main(int argc, char *argv[]){
    if(argc < 2){
        fprintf(stderr, "Usage : %s fichier.csv\n", argv[0]);
        return 1;
    }
    const char *chemin = argv[1];

    FILE *ficher = fopen(chemin, "r");
    if(ficher == NULL){
        fprintf(stderr, "Erreur : impossible d'ouvrir %s\n", chemin);
        exit(1);
    }

    char ligne[256];
    fgets(ligne, sizeof ligne, ficher);
    while(fgets(ligne, sizeof ligne, ficher) != NULL){
        printf("%s", ligne);
    }

    fclose(ficher);

    Arbre *racine = NULL, *noeud;
    int h;
    uint64_t test[] = {5, 3, 8, 1, 2, 9, 10, 7, 4, 6};
    for(int i = 0; i < 10; i++){
        h = 0;
        racine = insererAVL(racine, test[i], &h, &noeud);
    }
    afficherInfixe(racine);

    return 0;
}


int main(int argc, char *argv[]){
    if(argc < 2){
        fprintf(stderr, "Usage : %s fichier.csv\n", argv[0]);
        return 1;
    }
    const char *chemin = argv[1];

    FILE *fichier = fopen(chemin, "r");
    if(fichier == NULL){
        fprintf(stderr, "Erreur : impossible d'ouvrir %s\n", chemin);
        exit(1);
    }

    char ligne[256];
    if(fgets(ligne, sizeof ligne, fichier) == NULL){     // en-tête
        fprintf(stderr, "Erreur : fichier vide\n");
        exit(1);
    }

    Arbre *racine = NULL;
    int numero = 1;

    while(fgets(ligne, sizeof ligne, fichier) != NULL){
        numero++;
        ligne[strcspn(ligne, "\r\n")] = '\0';
        if(ligne[0] == '\0') continue;                   // ligne vide

        // Découpage sur les ';'
        char *c[9];
        int n = 0;
        char *champ = strtok(ligne, ";");
        while(champ != NULL && n < 9){
            c[n++] = champ;
            champ = strtok(NULL, ";");
        }
        if(n != 9){
            fprintf(stderr, "Erreur ligne %d : 9 colonnes attendues\n", numero);
            exit(1);
        }
        if(strlen(c[2]) > 3){
            fprintf(stderr, "Erreur ligne %d : vehicle_id trop long\n", numero);
            exit(1);
        }

        // Conversion des champs
        int annee = atoi(c[0]);
        if(annee < 1900 || annee > 2100){
            fprintf(stderr, "Erreur ligne %d : annee invalide\n", numero);
            exit(1);
        }
        uint64_t cle = (uint64_t)annee * 100000000ULL + (uint64_t)atol(c[1]);

        int naissance = atoi(c[7]);
        int age = annee - naissance;
        if(naissance <= 0 || age < 0 || age > 254) age = 255;   // âge inconnu

        int trajet = atoi(c[8]);

        // Insertion dans l'AVL
        int h = 0;
        Arbre *noeud = NULL;
        racine = insererAVL(racine, cle, &h, &noeud);

        // Véhicule : on le cherche, sinon on le crée
        Vehicule *veh = rechercherVehicule(noeud, c[2]);
        if(veh == NULL){
            veh = creerVehicule(c[2], (int8_t)trajet);
            veh->suivant = noeud->vehicules;
            noeud->vehicules = veh;
        } else if(veh->trajet <= 0 && trajet > 0){
            veh->trajet = (int8_t)trajet;
        }

        // Victime
        ajouterVictime(veh, creerVictime((uint8_t)age, (uint8_t)atoi(c[4]),
                                         (uint8_t)atoi(c[6]), (uint8_t)atoi(c[5])));
    }

    fclose(fichier);

    afficherInfixe(racine);      // test temporaire

    // TODO : menu de recherche, puis libererAVL(racine)
    return 0;
}
