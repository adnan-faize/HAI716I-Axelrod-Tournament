# Journal de Bord — Projet 2 (Partie 2) : Une loi pour circuler

**Auteur :** Adnan FAIZE  
**UE :** HAI716I — Programmation Orientée Agents & Systèmes Multi-Agents  
**Sujet :** Sujet C — Une loi pour circuler  

---

## Résumé

Ce projet étudie l'impact des lois sociales sur la circulation de robots autonomes sur une grille $n \times n$. À travers un simulateur déterministe en C++20 (`FastRng`), nous comparons le comportement sans loi (`none`), la loi du serpent du cours (`snake`), ainsi que deux nouvelles lois originales (`vortex` et `roundabout`), en mesurant les conflits, le nombre de pas par trajet et le débit.

Les résultats montrent un compromis clair : `none` s'effondre dans les interblocages dès que la densité ou la taille augmente, tandis que `snake` garantit `0` collision mais impose un détour quadratique $O(n^2)$. À l'inverse, `vortex` et surtout `roundabout` conservent des trajets en $O(n)$ tout en éliminant les conflits face-à-face, offrant un débit nettement supérieur dans la majorité des régimes (sauf en présence d'un fort taux d'obstacles pour `vortex`).

---

## 0. Démarche d'Implémentation (*Chain of Thought*) et Retour d'Expérience

### 0.1 Choix d'architecture et priorisation
- **Système de commandes** : à l'origine, l'architecture a été pensée pour accueillir plusieurs sous-commandes (`run`, `verify`, `compare`, `benchmark`, `replay`) partageant des options communes via `getopt_long` et `CommandRegistry`. Par manque de temps, nous avons décidé de nous concentrer uniquement sur la commande la plus importante — **`run`** — en la rendant complète (grille live dans le terminal sans effacer l'écran, export CSV, graine fixe, tous paramètres configurables), tout en laissant les autres commandes à l'état de squelette compilable.
- **Modifications de l'environnement** : bien que le sujet n'en exige qu'une partie (deux seul, quatre en binôme), nous avons choisi par curiosité d'implémenter **les quatre** (`--density`, `--obstacles`, `--cheaters`, `--size`) afin d'observer toutes les interactions entre lois sociales et perturbations.
- **Logique du simulateur** :
  1. Séparer *ce qui est légal* (`Law::legal_moves`) de *la recherche de chemin* (`Pathfinder::next_step` en BFS) pour que toute nouvelle loi fonctionne automatiquement sans dupliquer le pathfinding.
  2. Garantir une reproductibilité stricte entre machines grâce à `FastRng` (SplitMix64 + mélange de Fisher–Yates) plutôt que `std::shuffle` / `std::uniform_int_distribution`.
  3. Résoudre les conflits (sommets et échanges face-à-face) dans une boucle jusqu'au point fixe pour gérer proprement les blocages en cascade.

### 0.2 Ce qui a marché du premier coup
- L'enregistrement automatique des lois (`LawRegistry`) et des commandes (`CommandRegistry`), ainsi que la fusion des options `getopt_long` partagées et spécifiques.
- Le générateur déterministe `FastRng` : les simulations avec la même graine sont immédiatement reproductibles à l'identique.
- Le cycle hamiltonien de `snake` (0 conflit dès la première exécution sans obstacle) et le modèle de micro-rond-points `roundabout`.

### 0.3 Ce qui a surpris
- **La supériorité de `roundabout` sur `none`** : même à densité modérée (`20` robots sur `10x10`), `roundabout` termine plus vite (`72` pas contre `99`) et avec des trajets plus courts (`9.21` contre `12.88` pas/trajet) car il supprime les face-à-face et évite les détours de replanification.
- **L'effet paradoxal des tricheurs sur `snake`** : en ignorant la loi, les tricheurs cassent le `0` conflit de `snake`, mais réduisent la moyenne de pas par trajet (`53.39 -> 31.11` à 50 % de tricheurs) en prenant des raccourcis.
- **La fragilité de `vortex` face à 25 % d'obstacles** : dès que les ponts cardinaux (`x == n/2`, `y == n/2`) sont bloqués, les robots restent piégés sur leur anneau, alors que `roundabout` garde deux sorties par case et continue de progresser.

### 0.4 Ce qui n'a pas marché et comment cela a été réglé
- **Erreur de linkage `typeinfo for Law`** : `Law::validate_grid` était déclarée virtuelle non-pure sans implémentation dans `law.cpp`. Réglé en la passant à `= 0` dans `law.hpp`.
- **Robots terminés bloquant `snake`** : au passage à un nombre fixe de destinations par robot, les robots ayant fini restaient garés sur la grille et bloquaient le cycle du serpent (`9674` conflits). Réglé en faisant sortir les robots terminés de la grille.
- **Interblocages sur `none`** : deux robots face à face rejouaient le même plus court chemin statique (`9953` conflits sur $10 \times 10$). Réglé en ajoutant `stuck_steps` et une replanification BFS contournant les cases occupées dès `stuck_steps >= 2`.
- **Curseur terminal perdu sur `Ctrl+C`** : réglé par un gestionnaire `SIGINT`/`SIGTERM` async-signal-safe écrivant `\033[?25h` sur `STDOUT_FILENO`.

---

## 1. Protocole Expérimental

### 1.1 Environnement et Règles
- **Simulateur** : développé en C++20 (`partie2-traffic-laws/build/main`).
- **Grille** : grille carrée de taille $n \times n$ (par défaut $n = 10$).
- **Objectif des robots** : chaque robot reçoit `destinations` ($g = 5$ par défaut dans nos expériences) destinations successives tirées uniformément parmi les cases libres (distinctes de sa position courante). Une fois ses $g$ destinations atteintes, le robot sort de la grille afin de ne pas bloquer la circulation des autres agents.
- **Critère d'arrêt** : la simulation s'arrête dès que tous les robots ont atteint leurs $g$ destinations, ou à défaut à `max_steps` ($t = 5000$) pour éviter une boucle infinie en cas de blocage.
- **Résolution des conflits** :
  - **Conflit d'échange (face-à-face)** : si deux robots veulent échanger leurs cases au même pas, les deux restent sur place.
  - **Conflit de sommet (même case cible)** :
    - Un robot déjà présent sur la case et qui reste sur place est prioritaire.
    - Sinon, selon `--conflict` (`priority` par défaut : le plus petit `id` passe ; `random` : tirage aléatoire ; `cancel` : tous restent sur place).
  - La résolution est itérée jusqu'à convergence (point fixe) pour gérer les conflits en cascade.
- **Reproductibilité** : générateur déterministe `FastRng` (SplitMix64) avec graine fixe `--seed 42` et mélange de Fisher–Yates.
- **Replanification** : lorsqu'un robot reste bloqué $\ge 2$ pas consécutifs (`stuck_steps >= 2`), il replanifie son chemin par BFS en évitant les cases actuellement occupées par d'autres robots.

### 1.2 Métriques relevées
- `steps_taken` : nombre total de pas simulés avant terminaison.
- `total_conflicts` : nombre de conflits détectés (sommets et échanges).
- `destinations_reached` : nombre total de destinations atteintes.
- `avg_steps_per_trip` : nombre moyen de pas par trajet accompli.
- `idle_steps` : nombre cumulé de pas où un robot actif est resté sur place.

---

## 2. Fiches des Lois Sociales

1. **`none` (Sans loi)** — [law_none.cpp](src/simulation/laws/law_none.cpp)  
   - *Règle* : aucune restriction ; chaque robot peut se déplacer vers les 4 voisins orthogonaux libres et suit un plus court chemin (BFS).  
   - *Gain / Coût attendu* : trajets les plus courts ($O(n)$), mais forte congestion et interblocages dès que la densité augmente.

2. **`snake` (Le serpent, cours 5)** — [law_snake.cpp](src/simulation/laws/law_snake.cpp)  
   - *Règle* : impose un cycle hamiltonien orienté unique parcourant toute la grille (nécessite $n$ pair).  
   - *Gain / Coût attendu* : garantit **0 conflit** et **0 pas d'attente** sans obstacle, au prix de détours importants ($O(n^2)$ pas par trajet).

3. **`vortex` (Anneaux concentriques alternés)** — [law_vortex.cpp](src/simulation/laws/law_vortex.cpp)  
   - *Règle* : les anneaux concentriques $r = \min(x, y, n-1-x, n-1-y)$ tournent alternativement dans le sens horaire ($r$ pair) et anti-horaire ($r$ impair), reliés par des ponts cardinaux (`x == n/2` vers l'intérieur, `y == n/2` vers l'extérieur). Repli orthogonal local si toutes les arêtes légales sont bloquées par des obstacles.  
   - *Utilité* : fortement connexe pour tout $n \ge 4$ (chaque anneau est un cycle complet qui croise les deux axes de transition).  
   - *Gain / Coût attendu* : supprime les face-à-face sur les anneaux tout en gardant des trajets en $O(n)$.

4. **`roundabout` (Micro-rond-points $2 \times 2$)** — [law_roundabout.cpp](src/simulation/laws/law_roundabout.cpp)  
   - *Règle* : chaque bloc $2 \times 2$ circule dans le sens horaire, avec une sortie à sens unique par case vers le bloc voisin (nécessite $n$ pair). Repli orthogonal local si les sorties sont bloquées par des obstacles.  
   - *Utilité* : fortement connexe sur toute grille paire $n \ge 4$ (chaque bloc est un cycle de 4 cases et chaque paire de lignes/colonnes forme des voies parallèles de sens opposés).  
   - *Gain / Coût attendu* : aucune arête bidirectionnelle (0 échange face-à-face) et facteur de branchement de 2 permettant des trajets très courts ($O(n)$).

---

## 3. Étape 1 : Sans loi (`none`), puis le serpent (`snake`)

### 3.1 Mesures de référence ($10 \times 10$, 20 robots, 5 destinations/robot, graine 42)

```bash
./build/main run -l none  -n 10 -r 20 -g 5 -t 5000 -s 42 -q -o etape1.csv
./build/main run -l snake -n 10 -r 20 -g 5 -t 5000 -s 42 -q -o etape1.csv
```

| Loi | Pas totaux | Conflits | Destinations atteintes | Pas moy. / trajet | Pas d'attente |
| --- | ---: | ---: | ---: | ---: | ---: |
| `none` | 99 | 229 | 100 / 100 | 12.88 | 382 |
| `snake` | 369 | 0 | 100 / 100 | 53.39 | 0 |

### 3.2 Coût de la garantie du serpent et évolution avec le nombre de robots

Sur une grille $10 \times 10$, le serpent élimine totalement les collisions (`0` conflit, `0` pas d'attente), mais multiplie la longueur moyenne d'un trajet par **4.14×** (`53.39` pas contre `12.88` pour `none`), car la distance moyenne le long d'un cycle hamiltonien de $n^2 = 100$ cases est d'environ $n^2 / 2 = 50$ pas.

**Évolution avec le nombre de robots** ($10 \times 10$, `-g 5 -t 5000 -s 42`, `d = 0.1, 0.2, 0.3, 0.5, 0.7`) :

| Robots | `none` (pas / conflits / moy) | `snake` (pas / conflits / moy) |
| ---: | --- | --- |
| 10 | 63 / 38 / 9.02 | 288 / 0 / 44.50 |
| 20 | 99 / 229 / 12.88 | 369 / 0 / 53.39 |
| 30 | 114 / 600 / 17.97 | 333 / 0 / 48.13 |
| 50 | 5000 (bloqué, 247/250) / 5161 / 40.59 | 409 / 0 / 50.64 |
| 70 | 5000 (bloqué, 145/350) / 101275 / 56.74 | 402 / 0 / 51.45 |

- **Critère de décision** : tant que la densité est faible ($\le 30\%$ sur $10 \times 10$), `none` termine nettement plus vite que `snake` malgré les conflits. Dès que la densité atteint **50 % ou plus**, `none` s'effondre dans la congestion (explosion quadratique des conflits et interblocages) et n'arrive plus à terminer dans la limite de `5000` pas, tandis que `snake` garde un coût constant ($\approx 50$ pas/trajet, `0` conflit). La loi du serpent vaut donc son coût dès que le taux de congestion de `none` dépasse son surcoût de détour $O(n^2)$ (ici à partir de ~40–50 % d'occupation), ou lorsque la sûreté stricte (0 collision) est exigée.

---

## 4. Étape 2 : Nos propres lois (`vortex` et `roundabout`)

```bash
./build/main run -l vortex     -n 10 -r 20 -g 5 -t 5000 -s 42 -q -o etape2.csv
./build/main run -l roundabout -n 10 -r 20 -g 5 -t 5000 -s 42 -q -o etape2.csv
```

| Loi | Pas totaux | Conflits | Destinations atteintes | Pas moy. / trajet | Pas d'attente |
| --- | ---: | ---: | ---: | ---: | ---: |
| `none` | 99 | 229 | 100 / 100 | 12.88 | 382 |
| `snake` | 369 | 0 | 100 / 100 | 53.39 | 0 |
| `vortex` | 107 | 32 | 100 / 100 | 15.30 | 44 |
| `roundabout` | **72** | 54 | 100 / 100 | **9.21** | 78 |

**Analyse** :
- `vortex` réduit les conflits de **86 %** par rapport à `none` (`32` contre `229`) pour un temps total quasi identique (`107` pas contre `99`).
- `roundabout` est la plus rapide des 4 lois (`72` pas totaux, `9.21` pas/trajet), tout en divisant les conflits par **4.2×** par rapport à `none`.

---

## 5. Étape 3 : Modifications de l'environnement

### 5.1 Modification 1 : Variation de la densité (`-d 0.1, 0.3, 0.5, 0.7`)

**Prédiction (avant simulation)** :
- `none` devrait s'effondrer à partir de $d \ge 0.5$ à cause des blocages mutuels.
- `snake` doit rester invariant à 0 conflit quelle que soit la densité.
- `vortex` et `roundabout` devraient rester beaucoup plus rapides que `snake` tout en résistant mieux que `none` grâce à l'absence de face-à-face.

**Commandes** :
```bash
for d in 0.1 0.3 0.5 0.7; do
  for l in none snake vortex roundabout; do
    ./build/main run -l $l -n 10 -d $d -g 5 -t 5000 -s 42 -q -o densite.csv
  done
done
```

**Résultats** :

| Densité ($r$) | `none` (pas / conflits) | `snake` (pas / conflits) | `vortex` (pas / conflits) | `roundabout` (pas / conflits) |
| ---: | --- | --- | --- | --- |
| 0.1 (10) | 63 / 38 | 288 / 0 | 110 / 6 | 70 / 6 |
| 0.3 (30) | 114 / 600 | 333 / 0 | 129 / 60 | 64 / 85 |
| 0.5 (50) | 5000 (247/250) / 5161 | 409 / 0 | 149 / 231 | 121 / 545 |
| 0.7 (70) | 5000 (145/350) / 101275 | 402 / 0 | 233 / 910 | 215 / 2069 |

**Comparaison et explication** : Prédiction confirmée. Même à **70 % d'occupation** (`70` robots sur `100` cases), `roundabout` (`215` pas) et `vortex` (`233` pas) terminent près de 2× plus vite que `snake` (`402` pas), alors que `none` reste bloqué à `145/350` destinations après `101 275` conflits.

---

### 5.2 Modification 2 : Ajout d'obstacles (`--obstacles 0.1, 0.25`)

**Prédiction (avant simulation)** :
- `snake` va être très fortement pénalisé car un seul obstacle coupe le cycle hamiltonien.
- `none`, `vortex` et `roundabout` devraient continuer à fonctionner grâce au repli orthogonal et à la replanification, avec une dégradation proportionnelle au taux d'obstacles.

**Commandes** :
```bash
for o in 0.1 0.25; do
  for l in none snake vortex roundabout; do
    ./build/main run -l $l -n 10 -r 20 --obstacles $o -g 5 -t 5000 -s 42 -q -o obstacles.csv
  done
done
```

**Résultats** ($10 \times 10$, 20 robots, `max_steps = 5000`) :

| Obstacles | `none` (dest / conflits / moy) | `snake` (dest / conflits / moy) | `vortex` (dest / conflits / moy) | `roundabout` (dest / conflits / moy) |
| ---: | --- | --- | --- | --- |
| 10 % | 93/100 / 5155 / 13.12 | 2/100 / 36 / 34.50 | 42/100 / 8934 / 36.26 | **78/100** / 1718 / 9.49 |
| 25 % | **79/100** / 5424 / 27.72 | 0/100 / 0 / 0.00 | 4/100 / 7543 / 15.50 | 38/100 / 14986 / 11.34 |

**Comparaison et explication** : Comme prévu, `snake` s'effondre (`2` destinations à 10 %, `0` à 25 %). En revanche, `vortex` souffre plus que prévu à 25 % (`4/100`) : quand des obstacles coupent les rares ponts cardinaux (`x == n/2`, `y == n/2`), les robots tournent en rond sur leur anneau sans pouvoir changer d'anneau. `roundabout` résiste nettement mieux (`78/100` à 10 %) car chaque case dispose de 2 sorties et du repli local.

---

### 5.3 Modification 3 : Introduction de tricheurs (`--cheaters 0.1, 0.3, 0.5`)

**Prédiction (avant simulation)** :
- Les tricheurs (qui suivent `none`) vont casser la garantie 0-conflit de `snake`, et augmenter les conflits sur `vortex` et `roundabout`, tout en réduisant potentiellement la longueur moyenne des trajets.

**Commandes** :
```bash
for c in 0.1 0.3 0.5; do
  for l in snake vortex roundabout; do
    ./build/main run -l $l -n 10 -r 20 --cheaters $c -g 5 -t 5000 -s 42 -q -o tricheurs.csv
  done
done
```

**Résultats** ($10 \times 10$, 20 robots) :

| Tricheurs | `snake` (pas / conflits / moy) | `vortex` (pas / conflits / moy) | `roundabout` (pas / conflits / moy) |
| ---: | --- | --- | --- |
| 0 % | 369 / 0 / 53.39 | 107 / 32 / 15.30 | 72 / 54 / 9.21 |
| 10 % | 389 / 12 / 45.32 | 119 / 55 / 16.20 | 72 / 74 / 9.69 |
| 30 % | 381 / 116 / 39.85 | 112 / 118 / 15.58 | 108 / 180 / 13.18 |
| 50 % | 384 / 92 / 31.11 | 162 / 231 / 17.62 | 81 / 127 / 10.12 |

**Comparaison et explication** : Prédiction vérifiée. Sur `snake`, `30 %` de tricheurs font passer les conflits de `0` à `116` tout en abaissant `avg_steps_per_trip` de `53.39` à `39.85` (les tricheurs coupent à travers le serpent). Sur `vortex`, les conflits montent régulièrement (`32 -> 55 -> 118 -> 231`), mais tous les robots finissent quand même leurs 100 destinations.

---

### 5.4 Modification 4 : Variation de la taille à densité constante (`-d 0.2`, $n = 6, 10, 14, 20$)

**Prédiction (avant simulation)** :
- Le coût de `snake` doit croître quadratiquement en $O(n^2)$.
- `vortex` et `roundabout` doivent croître linéairement en $O(n)$.
- `none` devrait saturer sur les grandes grilles à cause du nombre absolu élevé de robots (`39` puis `80`).

**Commandes** :
```bash
for n in 6 10 14 20; do
  for l in none snake vortex roundabout; do
    ./build/main run -l $l -n $n -d 0.2 -g 5 -t 5000 -s 42 -q -o taille.csv
  done
done
```

**Résultats** :

| Taille ($r$) | `none` (pas / conflits / moy) | `snake` (pas / conflits / moy) | `vortex` (pas / conflits / moy) | `roundabout` (pas / conflits / moy) |
| ---: | --- | --- | --- | --- |
| $6 \times 6$ (7) | 40 / 33 / 6.69 | 130 / 0 / 17.80 | 61 / 1 / 8.74 | 32 / 3 / 5.03 |
| $10 \times 10$ (20) | 99 / 229 / 12.88 | 369 / 0 / 53.39 | 107 / 32 / 15.30 | 72 / 54 / 9.21 |
| $14 \times 14$ (39) | 5000 (189/195) / 3079 / 17.51 | 748 / 0 / 101.94 | 166 / 109 / 23.54 | 86 / 107 / 11.41 |
| $20 \times 20$ (80) | 5000 (394/400) / 6690 / 25.22 | 1634 / 0 / 198.96 | 294 / 271 / 33.71 | 134 / 414 / 16.70 |

**Comparaison et explication** : Prédiction confirmée avec une grande netteté :
- `snake` passe de `17.80` ($n=6$) à `198.96` pas/trajet ($n=20$), confirmant la croissance en $O(n^2)$ (`1634` pas totaux sur $20 \times 20$).
- `roundabout` passe de `5.03` à `16.70` pas/trajet et termine en **134 pas** sur $20 \times 20$ (**12×** plus vite que `snake`).
- `none` reste bloqué à `394/400` destinations sur $20 \times 20$.

---

## 6. Impasses Rencontrées et Corrections

1. **Erreur de linkage `undefined reference to 'typeinfo for Law'`** : `Law::validate_grid` était déclarée virtuelle non-pure sans corps dans `law.cpp` (fonction clé absente). Corrigée en passant la méthode à `= 0` dans `law.hpp`.
2. **Robots terminés qui bloquaient la grille** : lors du passage à un nombre fixe de destinations par robot, les robots ayant atteint leur quota restaient garés sur la grille et bloquaient complètement le cycle de `snake` (`9674` conflits). Corrigé en faisant sortir les robots terminés de la grille.
3. **Interblocages persistants sur `none` (et `roundabout`)** : deux robots face à face rejouaient indéfiniment le même plus court chemin statique (`9953` conflits sur $10 \times 10$). Corrigé par l'ajout de `stuck_steps` et d'une replanification BFS contournant les cases occupées dès que `stuck_steps >= 2`.
4. **Curseur terminal caché après `Ctrl+C`** : résolu par l'ajout de gestionnaires `SIGINT`/`SIGTERM` écrivant `\033[?25h` de manière async-signal-safe dans `TerminalGrid`.

