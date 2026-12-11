
#include <stdio.h>
#include <string.h>
#include "crash_data.h"
#include "year_data.h"
#include "age_data.h"

int main(int argc, char *argv[]) {

    if (argc != 3) {
        fprintf(stderr, "Usage : %s MODE fichier.csv\n", argv[0]);
        fprintf(stderr, "Modes : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        return 1;
    }

    const char *mode = argv[1];
    char *chemin = argv[2];

    if (strcmp(mode, "YEAR_DATA") == 0) {
        modeYearData(chemin);
    }
    else if (strcmp(mode, "AGE_DATA") == 0) {
        lancerModeAge(chemin);
    }
    else if (strcmp(mode, "CRASH_DATA") == 0) {
        modeCrashData(chemin);
    }
    else {
        fprintf(stderr, "Erreur : mode inconnu '%s'\n", mode);
        return 1;
    }

    return 0;
}

