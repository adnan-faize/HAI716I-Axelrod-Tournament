
#let IMAGE_BOX_MAX_WIDTH = 120pt
#let IMAGE_BOX_MAX_HEIGHT = 50pt

#set document(author: "Adnan FAIZE", title: "Journal de Bord")
#set par(justify: true, leading: 0.52em);

#set heading(numbering: "1.1")
#show heading: it => {
  if it.numbering != none {
    numbering(it.numbering, ..counter(heading).at(it.location()))
    h(1em)
    it.body
  } else {
    it.body
  }
  v(0.5em)
}

#set page(
  numbering: "1",
  number-align: center,
  header: context {
    let page-number = counter(page).get().at(0)
    if page-number > 1 {
      align(end)[
        #text(size: 12pt, weight: "regular")[Projet nº2 (Partie 2) : Une loi pour circuler]
      ]
    }
  },
  footer: context {
    let page-number = counter(page).get().at(0) - 1
    if page-number > 0 {
      line(length: 100%, stroke: 0.5pt)
      v(-2pt)
      text(size: 12pt, weight: "regular")[
        HAI716I
        #h(1fr)
        #page-number / #(counter(page).final().at(0) - 1)
        #h(1fr)
        2026-2027
      ]
    }
  },
)

#block[
  #box(height: IMAGE_BOX_MAX_WIDTH, width: IMAGE_BOX_MAX_WIDTH)[
    #align(start + horizon)[
      #image("../res/UM.svg")
    ]
  ]
  #h(1fr)
  #box(height: IMAGE_BOX_MAX_WIDTH, width: IMAGE_BOX_MAX_WIDTH)[
    #align(center + horizon)[
      #image("../res/FdS.png")
    ]
  ]
  #h(1fr)
  #box(height: IMAGE_BOX_MAX_WIDTH, width: IMAGE_BOX_MAX_WIDTH)[
    #align(end + horizon)[
      #image("../res/DI.png")
    ]
  ]
]

#v(1fr)

#align(center + horizon)[
  #text(size: 14pt, tracking: 2pt)[
    #smallcaps[
      HAI716I -- Programmation Orientée Agents & Systèmes Multi-Agents
    ]
  ]
  #line(length: 100%, stroke: 0.5pt)
  #text(size: 20pt, weight: "bold")[Journal de Bord Projet nº2 (Partie 2) : Une loi pour circuler]
  #line(length: 100%, stroke: 0.5pt)
]

#align(center + horizon)[
  Adnan FAIZE
]

#v(1fr)

#align(center)[
  #block(width: 70%)[
    #text(size: 11pt, weight: "medium", fill: luma(60))[
      *Résumé :* Ce projet étudie l'impact des lois sociales sur la circulation des robots autonomes sur une grille $n times n$. À travers un simulateur déterministe en C++20, nous compraons le comportement _sans loi_, la _loi du serpent_ du cours, ainsi que deux nouvelles lois (_vortex_ et _roundabout_), en mesurant les conflits, le nombre de pas par trajet et le débit.
    ]
  ]
]

#v(1fr)

#align(center + bottom)[
  Année 1 Master Informatique parcours IMAGINE
  #linebreak()
  2026 -- 2027
]

#pagebreak()

= Cadre et Protocole Expérimental

== Environnement et Règles
- *Simulateur* : développé en C++20 (`partie2-traffic-laws/build/main`).
- *Grille* : grille carrée de taille $n times n$ (par défaut $n = 10$).
- *Objectif des robots* : chaque robot reçoit `destinations` ($g = 5$ par défaut dans nos expériences) destinations successives tirées uniformément parmi les cases libres (distinctes de sa position courante). Une fois ses $g$ destinations atteintes, le robot sort de la grille afin de ne pas bloquer la circulation des autres agents.
- *Critère d'arrêt* : la simulation s'arrête dès que tous les robots ont atteint leurs $g$ destinations, ou à défaut à `max_steps` ($t = 5000$) pour éviter une boucle infinie en cas de blocage.
- *Résolution des conflits* :
  - *Conflit d'échange (face-à-face)* : si deux robots veulent échanger leurs cases au même pas, les deux restent sur place.
  - *Conflit de sommet (même case cible)* :
    - Un robot déjà présent sur la case et qui reste sur place est prioritaire.
    - Sinon, selon `--conflict` (`priority` par défaut : le plus petit `id` passe ; `random` : tirage aléatoire ; `cancel` : tous restent sur place).
  - La résolution est itérée jusqu'à convergence (point fixe) pour gérer les conflits en cascade.
- *Reproductibilité* : générateur déterministe `FastRng` (SplitMix64) avec graine fixe `--seed 42` et mélange de Fisher–Yates.
- *Replanification* : lorsqu'un robot reste bloqué $>= 2$ pas consécutifs (`stuck_steps >= 2`), il replanifie son chemin par BFS en évitant les cases actuellement occupées par d'autres robots.

== Métriques relevées
- `steps_taken` : nombre total de pas simulés avant terminaison.
- `total_conflicts` : nombre de conflits détectés (sommets et échanges).
- `destinations_reached` : nombre total de destinations atteintes.
- `avg_steps_per_trip` : nombre moyen de pas par trajet accompli.
- `idle_steps` : nombre cumulé de pas où un robot actif est resté sur place.

= Fiches des Lois Sociales

- *Sans loi :*
  - Règle : auncune restriction ; chaque robot peut se déplacer vers les 4 cases voisines libres (N/S/E/W) et suit un plus court chemin (BFS).
  - Gain / Coût attendu : trajets les plus courts ($O(n)$), mais forte congestion et blocages dès que la densité augmente.
- *Loi du serpent (cours 5) :*
  - Règle : impose un cycle hamiltonien orienté unique parcourant toute la grille (nécessite $n$ pair).
  - Gain / Coût attendu : garantit 0 conflit et 0 pas d'attente sans obstacle, au prix de détours importants ($O(n^2)$ pas par trajet).
- *Loi vortex :*
  - Règle : les anneaux concentriques $r = min(x, y, n-1-x, n-1-y)$ tournent alternativement dans le sens horaire ($r$ pair) et anti-horaire ($r$ impair), reliés par des ponts cardinaux (`x == n/2` vers l'intérieur, `y == n/2` vers l'extérieur). Repli orthogonal local si toutes les arêtes légales sont bloquées par des obstacles.
  - Utilité : fortement connexe pour tout $n >= 4$ (chaque anneau est un cycle complet qui croise les deux axes de transition).
  - Gain / Coût attendu : supprime les face-à-face sur les anneaux tout en gardant des trajets en $O(n)$.
- *Loi roundabout :*
  - Règle : chaque bloc $2 times 2$ circule dans le sens horaire, avec une sortie à sens unique par case vers le bloc voisin (nécessite $n$ pair). Repli orthogonal local si les sorties sont bloquées par des obstacles.
  - Utilité : fortement connexe sur toute grille paire $n >= 4$ (chaque bloc est un cycle de 4 cases et chaque paire de lignes/colonnes forme des voies parallèles de sens opposés).
  - Gain / Coût attendu : aucune arête bidirectionnelle (0 échange face-à-face) et facteur de branchement de 2 permettant des trajets très courts ($O(n)$).

= Étape 1 : Moteur de Simulation avec lois _none_ et _snake_

== Mesures de référence ($10 times 10$, 20 robots, 5 destinations/robot, graine 42)

```bash
./build/main run -l none  -n 10 -r 20 -g 5 -t 5000 -s 42
./build/main run -l snake -n 10 -r 20 -g 5 -t 5000 -s 42
```

#grid(
  columns: (1fr, 1fr),
  gutter: 6pt,
  figure(
    image("data/a.png"),
    caption: [Sans loi]
  ),
  figure(
    image("data/b.png"),
    caption: [Loi du serpent]
  )
)

== Coût de la garantie du serpent et évolution avec le nombre de robots

Sur une grille $10 times 10$, le serpent élimine totalement les collisions (`0` conflit, `0` pas d'attente), mais multiplie la longueur moyenne d'un trajet par 4.14× (`53.39` pas contre `12.88` pour `none`), car la distance moyenne le long d'un cycle hamiltonien de $n^2 = 100$ cases est d'environ $n^2 / 2 = 50$ pas.

Évolution avec le nombre de robots ($10 times 10$, `-g 5 -t 5000 -s 42`, `d = 0.1, 0.2, 0.3, 0.5, 0.7`) :

#figure(
  align(center)[#table(
    columns: 3,
    align: (auto,auto,auto,),
    table.header([Robots], [`none` (pas / conflits / moy)], [`snake` (pas / conflits / moy)],),
    table.hline(),
    [10], [63 / 38 / 9.02], [288 / 0 / 44.50],
    [20], [99 / 229 / 12.88], [369 / 0 / 53.39],
    [30], [114 / 600 / 17.97], [333 / 0 / 48.13],
    [50], [5000 (bloqué, 247/250) / 5161 / 40.59], [409 / 0 / 50.64],
    [70], [5000 (bloqué, 145/350) / 101275 / 56.74], [402 / 0 / 51.45]
  )]
  , kind: table
)

- Critère de décision : tant que la densité est faible ($<= 30%$ sur $10 times 10$), `none` termine nettement plus vite que `snake` malgré les conflits. Dès que la densité atteint 50 % ou plus, `none` s'effondre dans la congestion (explosion quadratique des conflits et interblocages) et n'arrive plus à terminer dans la limite de `5000` pas, tandis que `snake` garde un coût constant ($approx 50$ pas/trajet, `0` conflit). La loi du serpent vaut donc son coût dès que le taux de congestion de `none` dépasse son surcoût de détour $O(n^2)$ (ici à partir de ~40–50 % d'occupation), ou lorsque la sûreté stricte (0 collision) est exigée.

= Étape 2 : Deux nouvelles lois : _vortex_ et _roundabout_

```bash
./build/main run -l vortex     -n 10 -r 20 -g 5 -t 5000 -s 42
./build/main run -l roundabout -n 10 -r 20 -g 5 -t 5000 -s 42
```

#grid(
  columns: (1fr, 1fr),
  gutter: 6pt,
  figure(
    image("data/a.png"),
    caption: [Loi vortex]
  ),
  figure(
    image("data/b.png"),
    caption: [Loi roundabout]
  )
)

*Analyse* :
- `vortex` réduit les conflits de 86 % par rapport à `none` ($32$ contre $229$) pour un temps total quasi identique ($107$ pas contre $99$).
- `roundabout` est la plus rapide des 4 lois ($72$ pas totaux, $9.21$ pas/trajet), tout en divisant les conflits par $4.2times$ par rapport à `none`.

= Étape 3 : Modifications de l'environnement

== Modification 1 : Variation de la densité (`-d 0.1, 0.3, 0.5, 0.7`)

Précitions :
- `none` devrait s'effondrer à partir de $d >= 0.5$ à cause des blocages mutuels.
- `snake` doit rester invariant à 0 conflit quelle que soit la densité.
- `vortex` et `roundabout` devraient rester beaucoup plus rapides que `snake` tout en résistant mieux que `none` grâce à l'absence de face-à-face.

```bash
for d in 0.1 0.3 0.5 0.7; do
  for l in none snake vortex roundabout; do
    ./build/main run -l $l -n 10 -d $d -g 5 -t 5000 -s 42 -q -o densite.csv
  done
done
```

#grid(
  columns: (1fr, 1fr, 1fr, 1fr),
  rows: (auto, auto, auto, auto),
  gutter: 6pt,
  figure(
    image("data/a.png"),
    caption: [Sans loi, densité 0.1]
  ),
  figure(
    image("data/b.png"),
    caption: [Sans loi, densité 0.3]
  ),
  figure(
    image("data/a.png"),
    caption: [Sans loi, densité 0.5]
  ),
  figure(
    image("data/b.png"),
    caption: [Sans loi, densité 0.7]
  ),
  figure(
    image("data/a.png"),
    caption: [Loi du serpent, densité 0.1]
  ),
  figure(
    image("data/b.png"),
    caption: [Loi du serpent, densité 0.3]
  ),
  figure(
    image("data/a.png"),
    caption: [Loi du serpent, densité 0.5]
  ),
  figure(
    image("data/b.png"),
    caption: [Loi du serpent, densité 0.7]
  ),
  figure(
    image("data/a.png"),
    caption: [Loi vortex, densité 0.1]
  ),
  figure(
    image("data/b.png"),
    caption: [Loi vortex, densité 0.3]
  ),
  figure(
    image("data/a.png"),
    caption: [Loi vortex, densité 0.5]
  ),
  figure(
    image("data/b.png"),
    caption: [Loi vortex, densité 0.7]
  ),
  figure(
    image("data/a.png"),
    caption: [Loi roundabout, densité 0.1]
  ),
  figure(
    image("data/b.png"),
    caption: [Loi roundabout, densité 0.3]
  ),
  figure(
    image("data/a.png"),
    caption: [Loi roundabout, densité 0.5]
  ),
  figure(
    image("data/b.png"),
    caption: [Loi roundabout, densité 0.7]
  )
)

== Modification 2 : Ajout d'obstacles (`--obstacles 0.1, 0.25`)

Prédiction : 
- `snake` va être très fortement pénalisé car un seul obstacle coupe le cycle hamiltonien.
- `none`, `vortex` et `roundabout` devraient continuer à fonctionner grâce au repli orthogonal et à la replanification, avec une dégradation proportionnelle au taux d'obstacles.

```bash
for o in 0.1 0.25; do
  for l in none snake vortex roundabout; do
    ./build/main run -l $l -n 10 -r 20 --obstacles $o -g 5 -t 5000 -s 42 -q -o obstacles.csv
  done
done
```

#grid(

)

== Modification 3 : Introduction de tricheurs (`--cheaters 0.1, 0.3, 0.5`)

Prédiction :
- Les tricheurs (qui suivent `none`) vont casser la garantie 0-conflit de `snake`, et augmenter les conflits sur `vortex` et `roundabout`, tout en réduisant potentiellement la longueur moyenne des trajets.

```bash
for c in 0.1 0.3 0.5; do
  for l in snake vortex roundabout; do
    ./build/main run -l $l -n 10 -r 20 --cheaters $c -g 5 -t 5000 -s 42 -q -o tricheurs.csv
  done
done
```

#grid(

)

== Modification 4 : Variation de la taille de la grille (`-n 6, 10, 14, 20` avec `-d 0.2`)

Prédiction : 
- Le coût de `snake` doit croître quadratiquement en $O(n^2)$.
- `vortex` et `roundabout` doivent croître linéairement en $O(n)$.
- `none` devrait saturer sur les grandes grilles à cause du nombre absolu élevé de robots (`39` puis `80`).

```bash
for n in 6 10 14 20; do
  for l in none snake vortex roundabout; do
    ./build/main run -l $l -n $n -d 0.2 -g 5 -t 5000 -s 42 -q -o taille.csv
  done
done
```

#grid(

)

= Démarches d'implémentation du projet

- Système de commandes : à l'origine, l'architecture a été pensée pour accueillir plusieurs sous-commandes (`run`, `verify`, `compare`, `benchmark`, `replay`) partageant des options communes via `getopt_long` et `CommandRegistry`. Par manque de temps, nous avons décidé de nous concentrer uniquement sur la commande la plus importante — `run` — en la rendant complète (grille live dans le terminal sans effacer l'écran, export CSV, graine fixe, tous paramètres configurables), tout en laissant les autres commandes à l'état de squelette compilable.
- Modifications de l'environnement : bien que le sujet n'en exige qu'une partie (deux seul, quatre en binôme), nous avons choisi par curiosité d'implémenter les quatre (`--density`, `--obstacles`, `--cheaters`, `--size`) afin d'observer toutes les interactions entre lois sociales et perturbations.
- Logique du simulateur :
  1. Séparer ce qui est légal (`Law::legal_moves`) de la recherche de chemin (`Pathfinder::next_step` en BFS) pour que toute nouvelle loi fonctionne automatiquement sans dupliquer le pathfinding.
  2. Garantir une reproductibilité stricte entre machines grâce à `FastRng` (SplitMix64 + mélange de Fisher–Yates) plutôt que `std::shuffle` / `std::uniform_int_distribution`.
  3. Résoudre les conflits (sommets et échanges face-à-face) dans une boucle jusqu'au point fixe pour gérer proprement les blocages en cascade.

= Problèmes rencontrés et corrections

- Erreur de linkage : `undefined reference to 'typeinfo for Law`. `Law::validate_grid` était déclarée virtuelle non-pure sans corps dans `law.cpp`. Corrigé en passant la méthode à `= 0` dans `law.hpp`.
- Robots terminés qui bloquaient la grille : les robots ayant atteint leur quota restaient garés sur la grille et bloquaient complètement le cycle de `snake`. Corrigé en faisant sortir les robots terminés de la grille.
- Interblocages persistants sur `none` et `roundabout` : deux robots face à face rejouaient indéfiniment le même plus court chemin statique. Corrigé par l'ajout de `stuck_steps` et d'une replafnification du chemin contournant les cases occupées dès que `stuck_steps >= 2`.
- Curseur du terminal caché après `Ctrl+C` : résolu par l'ajout de gestionnaires `SIGINT`/`SIGTERM`.
