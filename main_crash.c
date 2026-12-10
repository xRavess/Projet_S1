#include <stdio.h>
#include <string.h>
#include "crash_data.h"


int main(int argc, char *argv[]){
    if(argc != 3){
        fprintf(stderr, "Usage : %s MODE fichier.csv\n", argv[0]);
        return 1;
    }

    const char *mode = argv[1];
    const char *chemin = argv[2];

    if(strcmp(mode, "CRASH_DATA") == 0){
        modeCrashData(chemin);
    } else {
        fprintf(stderr, "Erreur : mode inconnu '%s'\n", mode);
        return 1;
    }

    return 0;
}
