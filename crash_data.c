#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "crash_data.h"

#define TAILLE_LIGNE 256
#define NB_COLONNES 9
#define AGE_INCONNU 255

/* ---------- Creation et gestion des listes ---------- */

victime_c * creerVictime(uint8_t age, uint8_t type, uint8_t genre, uint8_t gravite){
    victime_c *v = malloc(sizeof(victime_c));
    if(v == NULL){
        fprintf(stderr, "Erreur : allocation memoire impossible\n");
        exit(1);
    }

    v->age = age;
    v->type = type;
    v->genre = genre;
    v->gravite = gravite;
    v->suivant = NULL;

    return v;
}

Vehicule * creerVehicule(const char *id, int8_t trajet){
    Vehicule *v = malloc(sizeof(Vehicule));
    if(v == NULL){
        fprintf(stderr, "Erreur : allocation memoire impossible\n");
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
    for(Vehicule *v = a->vehicules; v != NULL; v = v->suivant){
        if(strncmp(v->id, id, 3) == 0) return v;
    }
    return NULL;
}

void ajouterVictime(Vehicule *v, victime_c *vic){
    vic->suivant = v->victimes;
    v->victimes = vic;
}

/* ---------- Lecture du fichier CSV ---------- */

Arbre * chargerAccidents(const char *chemin){
    FILE *fichier = fopen(chemin, "r");
    if(fichier == NULL){
        fprintf(stderr, "Erreur : impossible d'ouvrir %s\n", chemin);
        exit(1);
    }

    char ligne[TAILLE_LIGNE];
    if(fgets(ligne, sizeof ligne, fichier) == NULL){
        fprintf(stderr, "Erreur : fichier vide\n");
        exit(1);
    }

    Arbre *racine = NULL;
    int numero = 1;

    while(fgets(ligne, sizeof ligne, fichier) != NULL){
        numero++;
        ligne[strcspn(ligne, "\r\n")] = '\0';
        if(ligne[0] == '\0') continue;

        char *c[NB_COLONNES];
        int n = 0;
        char *champ = strtok(ligne, ";");
        while(champ != NULL && n < NB_COLONNES){
            c[n++] = champ;
            champ = strtok(NULL, ";");
        }
        if(n != NB_COLONNES){
            fprintf(stderr, "Erreur ligne %d : %d colonnes attendues\n", numero, NB_COLONNES);
            exit(1);
        }
        if(strlen(c[2]) > 3){
            fprintf(stderr, "Erreur ligne %d : vehicle_id trop long\n", numero);
            exit(1);
        }

        int annee = atoi(c[0]);
        if(annee < 1900 || annee > 2100){
            fprintf(stderr, "Erreur ligne %d : annee invalide\n", numero);
            exit(1);
        }
        long id = atol(c[1]);
        if(id < 0 || id > 99999999){
            fprintf(stderr, "Erreur ligne %d : collision_id invalide\n", numero);
            exit(1);
        }
        uint64_t cle = (uint64_t)annee * 100000000ULL + (uint64_t)id;

        int naissance = atoi(c[7]);
        int age = annee - naissance;
        if(naissance <= 0 || age < 0 || age > 254) age = AGE_INCONNU;

        int trajet = atoi(c[8]);

        int h = 0;
        Arbre *noeud = NULL;
        racine = insererAVL(racine, cle, &h, &noeud);

        Vehicule *veh = rechercherVehicule(noeud, c[2]);
        if(veh == NULL){
            veh = creerVehicule(c[2], (int8_t)trajet);
            veh->suivant = noeud->vehicules;
            noeud->vehicules = veh;
        } else if(veh->trajet <= 0 && trajet > 0){
            veh->trajet = (int8_t)trajet;
        }

        ajouterVictime(veh, creerVictime((uint8_t)age, (uint8_t)atoi(c[4]),
                                         (uint8_t)atoi(c[6]), (uint8_t)atoi(c[5])));
    }

    fclose(fichier);
    return racine;
}

/* ---------- Affichage ---------- */

static const char * texteGravite(uint8_t g){
    switch(g){
        case 1: return "indemne";
        case 2: return "tué";
        case 3: return "blessé grave";
        case 4: return "blessé léger";
        default: return "non renseigné";
    }
}

static const char * texteType(uint8_t t){
    switch(t){
        case 1: return "conducteur";
        case 2: return "passager";
        case 3: return "piéton";
        default: return "inconnu";
    }
}

static const char * texteGenre(uint8_t g){
    if(g == 1) return "masculin";
    if(g == 2) return "féminin";
    return "non relevé";
}

static const char * texteTrajet(int8_t t){
    switch(t){
        case 1: return "domicile-travail";
        case 2: return "domicile-école";
        case 3: return "courses";
        case 4: return "déplacement professionnel";
        case 5: return "loisirs";
        default: return (t >= 6) ? "autre" : "non renseigné";
    }
}

void afficherAccident(Arbre *a){
    printf("\n=== Accident %llu ===\n", (unsigned long long)a->cle);
    for(Vehicule *v = a->vehicules; v != NULL; v = v->suivant){
        printf("\nVéhicule %s - trajet : %s\n", v->id, texteTrajet(v->trajet));
        for(victime_c *vic = v->victimes; vic != NULL; vic = vic->suivant){
            if(vic->age == AGE_INCONNU) printf("  - âge inconnu");
            else printf("  - %d ans", vic->age);
            printf(", %s, %s, %s\n", texteGenre(vic->genre),
                   texteType(vic->type), texteGravite(vic->gravite));
        }
    }
}

/* ---------- Menu ---------- */

void menuRecherche(Arbre *racine){
    char saisie[64];
    while(1){
        printf("\nAnnée de l'accident (0 pour quitter) : ");
        if(fgets(saisie, sizeof saisie, stdin) == NULL) break;
        int annee;
        if(sscanf(saisie, "%d", &annee) != 1 || annee < 0){
            printf("Saisie invalide.\n");
            continue;
        }
        if(annee == 0) break;

        printf("Identifiant de l'accident : ");
        if(fgets(saisie, sizeof saisie, stdin) == NULL) break;
        long id;
        if(sscanf(saisie, "%ld", &id) != 1 || id < 0 || id > 99999999){
            printf("Saisie invalide.\n");
            continue;
        }

        uint64_t cle = (uint64_t)annee * 100000000ULL + (uint64_t)id;
        Arbre *trouve = rechercherAVL(racine, cle);
        if(trouve == NULL) printf("Aucun accident ne correspond à cette recherche.\n");
        else afficherAccident(trouve);
    }
}

/* ---------- Liberation memoire ---------- */

void libererAccidents(Arbre *a){
    if(a == NULL) return;
    libererAccidents(a->fg);
    libererAccidents(a->fd);

    Vehicule *v = a->vehicules;
    while(v != NULL){
        victime_c *vic = v->victimes;
        while(vic != NULL){
            victime_c *suivVic = vic->suivant;
            free(vic);
            vic = suivVic;
        }
        Vehicule *suivVeh = v->suivant;
        free(v);
        v = suivVeh;
    }
    free(a);
}

/* ---------- Mode CRASH_DATA ---------- */

void modeCrashData(const char *chemin){
    Arbre *racine = chargerAccidents(chemin);
    menuRecherche(racine);
    libererAccidents(racine);
}
