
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
  - Règle :
  - Gain / Coût attendu :
- *Loi vortex :*
  - Règle :
  - Gain / Coût attendu :
- *Loi roundabout :*
  - Règle :
  - Gain / Coût attendu :

= Étape 1 : Moteur de Simulation avec lois _none_ et _snake_

#grid(
  
)

= Étape 2 : Deux nouvelles lois : _vortex_ et _roundabout_

#grid(
  
)

= Étape 3 : Modifications de l'environnement

== Modification 1 : Variation de la densité (`-d 0.1, 0.3, 0.5, 0.7`)

#grid(
  
)

== Modification 2 : Ajout d'obstacles (`--obstacles 0.1, 0.25`)

#grid(
  
)

== Modification 3 : Introduction de tricheurs (`--cheaters 0.1, 0.3, 0.5`)

#grid(
  
)

== Modification 4 : Variation de la taille de la grille (`-n 6, 10, 14, 20` avec `-d 0.2`)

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

= Retour d'expérience
