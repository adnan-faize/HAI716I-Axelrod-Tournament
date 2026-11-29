# HAI716I - Projet 2 (Partie 2) : Une loi pour circuler

**Auteur :** Adnan Faize  
**Langage :** C++20

## Compilation & Prérequis

Le projet requiert un compilateur supportant **C++20** (`g++ 11+` ou `clang++ 14+`). Il n'a aucune dépendance externe.

```bash
cmake -B build
cmake --build build
```

L'exécutable se situe alors dans `build/main`.

---

## Commandes du programme

### Usage général

Affiche toutes les commandes disponibles (pour l'instant `run` est la seule qui fonctionne)

```bash
./main --help
./main <commande> --help
```

### Exécuter une simulation

```bash
./main run [options]
```

#### Options pour `run` 

- `-l, --law <name>` : loi sociale (`none` | `snake` | `roundabout` | `vortex`, défaut : `none`)
- `--delay <ms>` : Durée de chaque frame en millisecondes (défaul : `50`)
- `-n, --size <int>` : Dimesion de la grille `n x n` (`>= 4`, défaut : `10`)
- `-r, --robots <int>` : Nombre de robots (`>= 1`, défaut: `20`)
- `-d, --density <float>` : Occupation de la grille en `(0.0, 1.0)` (exclusif avec `--robots`)
- `-t, --steps <int>` : duration de la simulation en étapes (`>= 1`, défaut : `1000`)
- `-s, --seed <uint>` : Graine random (défaut : `42`)
- `-c, --conflict <mode>` : Police de résolution de conflit (`cancel` | `priority` | `random`, défaut : `priority`)
- `--obstacles <float>` : Poucentage d'obstacles dans la grille `[0.0, 0.8]` (défaut : `0.0`)
- `--cheaters <float>` : Pourcentage de tricheurs `[0.0, 1.0]` (défaut : `0.0`)
- `-o, --output <path>` : Exporter les résultats en csv
- `-q, --quiet` : Rien afficher sur le terminal
- `-h, --help` : Montre le message d'aide

### Exemples

```bash
# Simulation sans loi sociale avec affichage sur le terminal 
./build/main run -l none -n 10 -r 20 -t 500 -s 42

# Simulation sur le terminal avec la loi du serpent (une taille de grille paire est requise)
./build/main run -l snake -n 10 -r 20 -t 500 -s 42

# Exécution rapide sans affichage sur le terminal avec densité, obstacles, tricheurs et exportation au format CSV
./build/main run -l snake -n 14 -d 0.3 --obstacles 0.1 --cheaters 0.25 -t 1000 -s 42 -q -o results.csv
```

