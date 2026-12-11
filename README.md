## Structure du projet

| Fichier | Rôle |
|---|---|
| `main.c` | Programme principal : lit le mode et le fichier, puis lance le bon traitement |
| `year_data.c` / `year_data.h` | Mode YEAR_DATA (tableau statique) |
| `age_data.c` / `age_data.h` | Mode AGE_DATA (liste chaînée) |
| `crash_data.c` / `crash_data.h` | Mode CRASH_DATA (lecture du CSV, listes de véhicules et de victimes, menu de recherche) |
| `avl.c` / `avl.h` | Arbre AVL des accidents (insertion, rotations, recherche) |
| `Makefile` | Compilation et nettoyage |

## Compilation et exécution

### Prérequis

- Un compilateur `gcc`
- L'outil `make`
- Un système Linux (ou WSL / macOS)

### Compilation

Placez-vous dans le dossier du projet, puis lancez :

```
make
```

L'exécutable `crashTech` est créé dans le dossier. Pour supprimer les fichiers générés (`.o` et exécutable) :

```
make clean
```

### Exécution

Le programme prend deux arguments : le mode de traitement et le fichier de données CSV.

```
./crashTech MODE fichier.csv
```

Les trois modes disponibles :

```
./crashTech YEAR_DATA data.csv
./crashTech AGE_DATA data.csv
./crashTech CRASH_DATA data.csv
```

Si un argument est manquant, le mode est inconnu ou le fichier est introuvable, le programme affiche un message d'erreur explicite et s'arrête.

### Utilisation

- **YEAR_DATA** : un menu demande l'année (entre 2005 et 2024) dont on veut consulter les statistiques. On peut consulter autant d'années que souhaité, puis quitter.
- **AGE_DATA** : un menu permet de choisir l'affichage de la pyramide des âges, par type de personne ou par genre, avec des filtres possibles.
- **CRASH_DATA** : le programme demande l'année puis l'identifiant d'un accident, par exemple `2005` puis `1`. Il affiche alors les véhicules impliqués, leur type de trajet, et les victimes de chaque véhicule (âge, genre, type d'usager, gravité). Si aucun accident ne correspond, le programme l'indique. Saisir `0` pour l'année permet de quitter.

### Format du fichier CSV

Le fichier doit contenir les colonnes suivantes, séparées par des points-virgules, avec une ligne d'en-tête :

```
year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose
```


### Auteurs

-  BENFELLA Sohane
-  HAHA EllaR
-  RAAMACHANDIRANE Vélou
