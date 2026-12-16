# Snake

Ce projet est un jeu de Snake jouable directement dans le terminal. Le but est de guider le serpent vers la nourriture pour augmenter son score, tout en évitant les murs et son propre corps.

## Comment jouer

Lors du lancement, commencez par choisir la taille du plateau. Déplacez le serpent avec les flèches du clavier et appuyez sur Échap pour quitter.

Pour gagner des points, il faut manger les points `.`. Trois modificateurs peuvent aussi apparaître sur le plateau : `*` gèle temporairement le serpent, `@` lui permet de traverser les murs et `~` ralentit ses déplacements.

## Compilation et exécution

Le projet utilise C++20 et CMake 3.26.

Il a été testé sur macOS.

La bibliothèque `terminal_ctrl` est récupérée automatiquement par CMake avec `FetchContent`.

Pour compiler et lancer le jeu :

```sh
cmake -S . -B build
cmake --build build
./build/snake
```

## Organisation du code

- `include/Position.hpp` et `src/Position.cpp` contiennent la structure représentant une position et sa comparaison.
- `include/Board.hpp` et `src/Board.cpp` contiennent les dimensions du plateau et les murs de bordure.
- `include/Snake.hpp` et `src/Snake.cpp` contiennent le corps du serpent, sa direction, son score et ses déplacements.
- `include/Food.hpp` et `src/Food.cpp` gèrent la génération aléatoire de la nourriture.
- `src/main.cpp` contient le menu, l'affichage, les commandes et la boucle de jeu.

## Choix d'implémentation

Les positions sont représentées par deux coordonnées entières. Le corps du serpent est stocké dans un `vector` de positions, avec la tête en première position. Le plateau contient une grille de booléens indiquant les murs.

La nourriture est choisie aléatoirement parmi les cases qui ne sont ni des murs ni occupées par le serpent.

## Problèmes rencontrés

La principale difficulté concernait l'affichage dans le terminal et la lecture des touches sans bloquer le jeu. La bibliothèque `terminal_ctrl` a été utilisée pour le mode raw, les touches non bloquantes et la restauration du terminal à la fin du programme.

## Amélioration réalisée

Trois modificateurs sont disponibles : **Gèle**, **Fantôme** et **Ralentisseur**.

**Légende :** `*` = Gèle, `@` = Fantôme, `~` = Ralentisseur.

- `*` représente le modificateur Gèle sur le plateau.
- Quand le serpent atteint `*`, Gèle est actif pendant 50 frames.
- Pendant Gèle, manger la nourriture normale `.` ne fait pas grandir la queue.

- `@` représente le modificateur Fantôme sur le plateau.
- Quand le serpent atteint `@`, Fantôme est actif pendant 50 frames.
- Pendant Fantôme, le serpent peut traverser les murs et réapparaît de l'autre côté du plateau.

- `~` représente le modificateur Ralentisseur sur le plateau.
- Quand le serpent atteint `~`, il se déplace plus lentement pendant 50 frames, ce qui facilite les virages.
