#include <stdio.h>
#include <string.h>
#include "crash_data.h"
#include "year_data.h"
#include "age_data.h"

int main(int argc, char *argv[]){

    if(argc != 2 && argc != 3){
        fprintf(stderr, "Usage : %s MODE [fichier.csv]\n", argv[0]);
        fprintf(stderr, "Modes : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        return 1;
    }

    const char *mode = argv[1];
    const char *chemin;
    char nom_fichier[256];

    // Si le nom du fichier est donné au lancement
    if(argc == 3){
        chemin = argv[2];
    }
    else {
        // Sinon, on demande à l'utilisateur de le saisir
        printf("Veuillez saisir le nom du fichier CSV : ");

        if(scanf("%255s", nom_fichier) != 1){
            printf("Erreur de saisie\n");
            return 1;
        }

        chemin = nom_fichier;
    }

    if(strcmp(mode, "YEAR_DATA") == 0) modeYearData(chemin);
    else if(strcmp(mode, "AGE_DATA") == 0) modeAgeData(chemin);
    else if(strcmp(mode, "CRASH_DATA") == 0) modeCrashData(chemin);
    else {
        fprintf(stderr, "Erreur : mode inconnu '%s'\n", mode);
        return 1;
    }

    return 0;
}
