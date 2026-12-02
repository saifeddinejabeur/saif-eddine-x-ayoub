# Arena de Défis Algorithmiques

Petite plateforme de défis de programmation en **langage C** (mode console).
L'étudiant résout des défis algorithmiques, gagne des points et peut comparer son score avec les autres joueurs.

## Compilation et exécution

```bash
make
./arena
```

ou directement : `gcc -Wall -o arena main.c && ./arena`

## Les défis

| Tâche | Défi | Principe |
|-------|------|----------|
| 1 | Le Compte est Bon | 6 nombres tirés au hasard + une cible. On saisit des opérations (`25 * 5`) jusqu'à atteindre la cible. Les opérations sont vérifiées (nombres disponibles, division entière, résultat positif). |
| 2 | Mastermind Algorithmique | Deviner une séquence secrète de 4 nombres (1 à 6) en 10 essais maximum. Le programme indique le nombre de bien placés / mal placés. |
| 3 | Course de Robots | Labyrinthe avec départ `D`, arrivée `A` et murs `#`. Le joueur donne une suite de mouvements (N, S, E, O). Le parcours est affiché, puis la solution la plus courte, calculée avec un **BFS**. |
| 4 | Tri Ultime | Variante 1 : trier un tableau avec un nombre limité d'échanges. Variante 2 : mesure du nombre de comparaisons / échanges des tris à bulles, par sélection et par insertion. |
| 6 | Score et classement | Points selon la difficulté et l'efficacité, sauvegarde dans `scores.txt`, affichage du top 10. |
| 7 | Interface utilisateur | Menu en console, pseudo du joueur, messages et affichage des grilles. |
| Bonus | Devine le nombre | Défi supplémentaire basé sur la recherche dichotomique (nombre entre 1 et 100, 10 essais). |

## Calcul du score

```
score = base - (pénalité x essais) - (temps en secondes / 10)     (minimum 5 points)
```

| Défi | Base | Pénalité par... |
|------|------|-----------------|
| Course de Robots | 50 | mouvement en trop par rapport au chemin optimal (x3) |
| Compte est Bon | 40 | opération utilisée (x3) |
| Mastermind | 40 | essai utilisé (x3) |
| Tri Ultime | 30 | échange utilisé (x2) |
| Devine le nombre | 25 | essai utilisé (x2) |

Les points de chaque joueur sont cumulés dans le fichier `scores.txt` (format : `pseudo total`).

## Structure du projet

```
main.c       code source (un fichier, une section par défi)
Makefile     compilation
README.md    documentation
scores.txt   créé automatiquement au premier score
```

## Limites

- Les labyrinthes sont fixes (2 grilles prédéfinies, une choisie au hasard).
- Le pseudo ne doit pas contenir d'espace.
- Le classement affiche les 10 meilleurs joueurs.
