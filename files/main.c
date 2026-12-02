/*
 * Arena de Defis Algorithmiques
 * Mini plateforme de defis de programmation en console (langage C)
 *
 * Defis : Le Compte est Bon, Mastermind, Course de Robots, Tri Ultime,
 *         Devine le nombre (defi supplementaire)
 * Score : sauvegarde dans scores.txt + classement
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_JOUEURS 100
#define FICHIER_SCORES "scores.txt"

#define LIG 7
#define COL 10

typedef struct {
    char nom[30];
    int total;
} Joueur;

char nomJoueur[30];

/* ------------------------------------------------------------------ */
/*  Fonctions utilitaires                                              */
/* ------------------------------------------------------------------ */

/* lit une ligne au clavier (on evite scanf pour ne pas avoir de soucis de buffer) */
void lireLigne(char *ligne, int taille) {
    if (fgets(ligne, taille, stdin) == NULL) {
        printf("\nFin de l'entree, au revoir.\n");
        exit(0);
    }
}

int lireEntier(const char *message) {
    char ligne[100];
    int n;
    while (1) {
        printf("%s", message);
        lireLigne(ligne, sizeof(ligne));
        if (sscanf(ligne, "%d", &n) == 1)
            return n;
        printf("Entree invalide, recommence.\n");
    }
}

void titre(const char *texte) {
    printf("\n=====================================\n");
    printf("  %s\n", texte);
    printf("=====================================\n");
}

/* score = base - penalite par essai - temps / 10, minimum 5 points */
int calculerScore(int base, int penalite, int essais, int secondes) {
    int s = base - penalite * essais - secondes / 10;
    if (s < 5)
        s = 5;
    return s;
}

/* ------------------------------------------------------------------ */
/*  Gestion des scores (Tache 6)                                       */
/* ------------------------------------------------------------------ */

int chargerScores(Joueur tab[]) {
    FILE *f = fopen(FICHIER_SCORES, "r");
    int n = 0;
    if (f == NULL)
        return 0;
    while (n < MAX_JOUEURS && fscanf(f, "%29s %d", tab[n].nom, &tab[n].total) == 2)
        n++;
    fclose(f);
    return n;
}

void sauvegarderScores(Joueur tab[], int n) {
    int i;
    FILE *f = fopen(FICHIER_SCORES, "w");
    if (f == NULL) {
        printf("Impossible d'ecrire dans %s\n", FICHIER_SCORES);
        return;
    }
    for (i = 0; i < n; i++)
        fprintf(f, "%s %d\n", tab[i].nom, tab[i].total);
    fclose(f);
}

void ajouterScore(int points) {
    Joueur tab[MAX_JOUEURS];
    int n = chargerScores(tab);
    int i, trouve = 0;

    for (i = 0; i < n; i++) {
        if (strcmp(tab[i].nom, nomJoueur) == 0) {
            tab[i].total += points;
            trouve = 1;
        }
    }
    if (!trouve && n < MAX_JOUEURS) {
        strcpy(tab[n].nom, nomJoueur);
        tab[n].total = points;
        n++;
    }
    sauvegarderScores(tab, n);
    printf(">>> +%d points pour %s !\n", points, nomJoueur);
}

void afficherClassement(void) {
    Joueur tab[MAX_JOUEURS];
    int n = chargerScores(tab);
    int i, j;

    titre("CLASSEMENT DES MEILLEURS PROGRAMMEURS");
    if (n == 0) {
        printf("Aucun score pour le moment.\n");
        return;
    }

    /* tri a bulles par score decroissant */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (tab[j].total < tab[j + 1].total) {
                Joueur tmp = tab[j];
                tab[j] = tab[j + 1];
                tab[j + 1] = tmp;
            }
        }
    }

    for (i = 0; i < n && i < 10; i++)
        printf("%2d. %-20s %5d pts\n", i + 1, tab[i].nom, tab[i].total);
}

/* ------------------------------------------------------------------ */
/*  Tache 1 : Le Compte est Bon                                        */
/* ------------------------------------------------------------------ */

void compteEstBon(void) {
    int possibles[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 25, 50, 75, 100};
    int dispo[6];
    int nb = 6, i, ops = 0;
    int cible;
    time_t debut;

    for (i = 0; i < 6; i++)
        dispo[i] = possibles[rand() % 14];
    cible = 100 + rand() % 900;

    titre("DEFI : LE COMPTE EST BON");
    printf("Utilise les nombres pour atteindre la cible.\n");
    printf("Chaque nombre ne s'utilise qu'une fois (le resultat devient un nouveau nombre).\n");
    printf("Operations : + - * /   (resultat entier positif)\n");

    debut = time(NULL);

    while (1) {
        char ligne[100], op;
        int a, b, ia = -1, ib = -1, res;

        printf("\nNombres : ");
        for (i = 0; i < nb; i++)
            printf("%d ", dispo[i]);
        printf("\nCible   : %d\n", cible);
        printf("Operation (ex: 25 * 5) ou 0 pour abandonner : ");
        lireLigne(ligne, sizeof(ligne));

        if (ligne[0] == '0') {
            printf("Tu as abandonne. Dommage !\n");
            return;
        }
        if (sscanf(ligne, "%d %c %d", &a, &op, &b) != 3) {
            printf("Format incorrect (exemple : 25 * 5)\n");
            continue;
        }

        /* on cherche a et b dans la liste (deux cases differentes) */
        for (i = 0; i < nb; i++)
            if (dispo[i] == a && ia == -1)
                ia = i;
        for (i = 0; i < nb; i++)
            if (dispo[i] == b && i != ia && ib == -1)
                ib = i;
        if (ia == -1 || ib == -1) {
            printf("Un des nombres n'est pas disponible.\n");
            continue;
        }

        switch (op) {
            case '+': res = a + b; break;
            case '-': res = a - b; break;
            case '*': res = a * b; break;
            case '/':
                if (b == 0 || a % b != 0) {
                    printf("Division impossible (pas un entier).\n");
                    continue;
                }
                res = a / b;
                break;
            default:
                printf("Operateur inconnu.\n");
                continue;
        }
        if (res <= 0) {
            printf("Le resultat doit etre positif.\n");
            continue;
        }

        printf("%d %c %d = %d\n", a, op, b, res);
        ops++;

        /* a et b sont remplaces par le resultat */
        dispo[ia] = res;
        dispo[ib] = dispo[nb - 1];
        nb--;

        if (res == cible) {
            int sec = (int)(time(NULL) - debut);
            printf("\nBRAVO ! Le compte est bon en %d operation(s) et %d s.\n", ops, sec);
            ajouterScore(calculerScore(40, 3, ops, sec));
            return;
        }
        if (nb == 1) {
            printf("Il ne reste plus qu'un nombre... perdu !\n");
            return;
        }
    }
}

/* ------------------------------------------------------------------ */
/*  Tache 2 : Mastermind algorithmique                                 */
/* ------------------------------------------------------------------ */

void mastermind(void) {
    int secret[4], essai[4];
    int i, j, tentatives = 0;
    time_t debut;

    for (i = 0; i < 4; i++)
        secret[i] = 1 + rand() % 6;

    titre("DEFI : MASTERMIND");
    printf("Devine la sequence secrete de 4 nombres (entre 1 et 6, doublons possibles).\n");
    printf("Tu as 10 essais.\n");

    debut = time(NULL);

    while (tentatives < 10) {
        char ligne[100];
        int bien = 0, mal = 0, ok = 1;
        int utS[4] = {0, 0, 0, 0};
        int utE[4] = {0, 0, 0, 0};

        printf("\nEssai %d/10 (ex: 1 2 3 4) : ", tentatives + 1);
        lireLigne(ligne, sizeof(ligne));
        if (sscanf(ligne, "%d %d %d %d", &essai[0], &essai[1], &essai[2], &essai[3]) != 4) {
            printf("Il faut 4 nombres.\n");
            continue;
        }
        for (i = 0; i < 4; i++)
            if (essai[i] < 1 || essai[i] > 6)
                ok = 0;
        if (!ok) {
            printf("Les nombres doivent etre entre 1 et 6.\n");
            continue;
        }
        tentatives++;

        /* d'abord les bien places */
        for (i = 0; i < 4; i++) {
            if (essai[i] == secret[i]) {
                bien++;
                utS[i] = 1;
                utE[i] = 1;
            }
        }
        /* ensuite les mal places */
        for (i = 0; i < 4; i++) {
            if (utE[i])
                continue;
            for (j = 0; j < 4; j++) {
                if (!utS[j] && essai[i] == secret[j]) {
                    mal++;
                    utS[j] = 1;
                    break;
                }
            }
        }

        printf("Bien places : %d | Mal places : %d\n", bien, mal);

        if (bien == 4) {
            int sec = (int)(time(NULL) - debut);
            printf("\nBRAVO ! Trouve en %d essai(s).\n", tentatives);
            ajouterScore(calculerScore(40, 3, tentatives, sec));
            return;
        }
    }
    printf("\nPerdu ! La sequence etait : %d %d %d %d\n", secret[0], secret[1], secret[2], secret[3]);
}

/* ------------------------------------------------------------------ */
/*  Tache 3 : Course de Robots (labyrinthe)                            */
/* ------------------------------------------------------------------ */

const char *labyrinthes[2][LIG] = {
    {
        "##########",
        "#D..#....#",
        "#.#.#.##.#",
        "#.#...#..#",
        "#.####.#.#",
        "#......#A#",
        "##########"
    },
    {
        "##########",
        "#D.......#",
        "#.##.#.#.#",
        "#.#..#.#.#",
        "#.#.##.#.#",
        "#...#..#A#",
        "##########"
    }
};

void afficherGrille(char g[LIG][COL + 1]) {
    int i;
    for (i = 0; i < LIG; i++)
        printf("  %s\n", g[i]);
}

/* BFS : renvoie la longueur du plus court chemin et remplit "chemin" (N,S,E,O) */
int plusCourtChemin(char g[LIG][COL + 1], int dl, int dc, int al, int ac, char *chemin) {
    int dist[LIG][COL], pl[LIG][COL], pc[LIG][COL];
    char dir[LIG][COL];
    int fl[LIG * COL], fc[LIG * COL];
    int debut = 0, fin = 0, i, j;
    int vl[4] = {-1, 1, 0, 0};
    int vc[4] = {0, 0, 1, -1};
    char lettres[4] = {'N', 'S', 'E', 'O'};

    for (i = 0; i < LIG; i++)
        for (j = 0; j < COL; j++)
            dist[i][j] = -1;

    dist[dl][dc] = 0;
    fl[fin] = dl;
    fc[fin] = dc;
    fin++;

    while (debut < fin) {
        int l = fl[debut], c = fc[debut];
        debut++;
        for (i = 0; i < 4; i++) {
            int nl = l + vl[i], nc = c + vc[i];
            if (nl < 0 || nl >= LIG || nc < 0 || nc >= COL)
                continue;
            if (g[nl][nc] == '#' || dist[nl][nc] != -1)
                continue;
            dist[nl][nc] = dist[l][c] + 1;
            pl[nl][nc] = l;
            pc[nl][nc] = c;
            dir[nl][nc] = lettres[i];
            fl[fin] = nl;
            fc[fin] = nc;
            fin++;
        }
    }

    if (dist[al][ac] == -1)
        return -1;

    /* on remonte du bout vers le debut */
    {
        int len = dist[al][ac];
        int l = al, c = ac, k = len;
        chemin[len] = '\0';
        while (k > 0) {
            int tl, tc;
            k--;
            chemin[k] = dir[l][c];
            tl = pl[l][c];
            tc = pc[l][c];
            l = tl;
            c = tc;
        }
        return len;
    }
}

/* affiche la grille avec le parcours marque par des '*' */
void afficherParcours(char g[LIG][COL + 1], int dl, int dc, const char *moves) {
    char copie[LIG][COL + 1];
    int i, l = dl, c = dc;

    for (i = 0; i < LIG; i++)
        strcpy(copie[i], g[i]);

    for (i = 0; moves[i] != '\0'; i++) {
        switch (toupper((unsigned char)moves[i])) {
            case 'N': l--; break;
            case 'S': l++; break;
            case 'E': c++; break;
            case 'O': c--; break;
            default: break;
        }
        if (l < 0 || l >= LIG || c < 0 || c >= COL || copie[l][c] == '#')
            break;
        if (copie[l][c] == '.')
            copie[l][c] = '*';
    }
    afficherGrille(copie);
}

void courseRobots(void) {
    char g[LIG][COL + 1];
    char solution[LIG * COL];
    char moves[200];
    int i, j, dl = 0, dc = 0, al = 0, ac = 0;
    int optimal, l, c, arrive = 0, nbMoves = 0;
    time_t debut;
    int choix = rand() % 2;

    for (i = 0; i < LIG; i++) {
        strcpy(g[i], labyrinthes[choix][i]);
        for (j = 0; j < COL; j++) {
            if (g[i][j] == 'D') { dl = i; dc = j; }
            if (g[i][j] == 'A') { al = i; ac = j; }
        }
    }

    optimal = plusCourtChemin(g, dl, dc, al, ac, solution);

    titre("DEFI : COURSE DE ROBOTS");
    printf("D = depart, A = arrivee, # = mur\n");
    printf("Donne la sequence de mouvements (N, S, E, O) sans espaces. Ex: EESS\n\n");
    afficherGrille(g);

    printf("\nTa sequence : ");
    debut = time(NULL);
    lireLigne(moves, sizeof(moves));
    moves[strcspn(moves, "\n")] = '\0';

    l = dl;
    c = dc;
    for (i = 0; moves[i] != '\0'; i++) {
        switch (toupper((unsigned char)moves[i])) {
            case 'N': l--; break;
            case 'S': l++; break;
            case 'E': c++; break;
            case 'O': c--; break;
            default:
                printf("Caractere '%c' ignore.\n", moves[i]);
                continue;
        }
        nbMoves++;
        if (l < 0 || l >= LIG || c < 0 || c >= COL || g[l][c] == '#') {
            printf("Le robot a tape un mur au mouvement %d !\n", nbMoves);
            break;
        }
        if (g[l][c] == 'A') {
            arrive = 1;
            break;
        }
    }

    printf("\nTon parcours :\n");
    afficherParcours(g, dl, dc, moves);

    if (arrive) {
        int sec = (int)(time(NULL) - debut);
        printf("\nArrivee atteinte en %d mouvements (optimal : %d).\n", nbMoves, optimal);
        ajouterScore(calculerScore(50, 3, nbMoves - optimal, sec));
    } else {
        printf("\nLe robot n'est pas arrive.\n");
    }

    printf("\nSolution la plus courte (%d mouvements) : %s\n", optimal, solution);
    afficherParcours(g, dl, dc, solution);
}

/* ------------------------------------------------------------------ */
/*  Tache 4 : Tri Ultime                                               */
/* ------------------------------------------------------------------ */

void afficherTab(int t[], int n) {
    int i;
    printf("Pos : ");
    for (i = 0; i < n; i++)
        printf("%3d ", i + 1);
    printf("\nVal : ");
    for (i = 0; i < n; i++)
        printf("%3d ", t[i]);
    printf("\n");
}

int estTrie(int t[], int n) {
    int i;
    for (i = 0; i < n - 1; i++)
        if (t[i] > t[i + 1])
            return 0;
    return 1;
}

/* variante : tri avec un nombre limite d'echanges, fait a la main */
void triManuel(void) {
    int t[8], n = 8, limite = 12, echanges = 0, i;
    time_t debut;

    for (i = 0; i < n; i++)
        t[i] = 1 + rand() % 50;

    printf("\nTrie le tableau en echangeant deux cases a la fois.\n");
    printf("Limite : %d echanges.\n", limite);
    debut = time(NULL);

    while (!estTrie(t, n) && echanges < limite) {
        char ligne[100];
        int a, b, tmp;

        printf("\nEchanges restants : %d\n", limite - echanges);
        afficherTab(t, n);
        printf("Positions a echanger (ex: 1 5) : ");
        lireLigne(ligne, sizeof(ligne));
        if (sscanf(ligne, "%d %d", &a, &b) != 2 || a < 1 || a > n || b < 1 || b > n || a == b) {
            printf("Positions invalides.\n");
            continue;
        }
        tmp = t[a - 1];
        t[a - 1] = t[b - 1];
        t[b - 1] = tmp;
        echanges++;
    }

    printf("\n");
    afficherTab(t, n);
    if (estTrie(t, n)) {
        int sec = (int)(time(NULL) - debut);
        printf("Tableau trie en %d echange(s) !\n", echanges);
        ajouterScore(calculerScore(30, 2, echanges, sec));
    } else {
        printf("Limite atteinte, le tableau n'est pas trie.\n");
    }
}

/* variante : mesurer le nombre de comparaisons / echanges de 3 algorithmes */
void comparerTris(void) {
    int original[10], t[10], n = 10;
    int i, j, comp, ech;

    for (i = 0; i < n; i++)
        original[i] = 1 + rand() % 99;

    printf("\nTableau de depart : ");
    for (i = 0; i < n; i++)
        printf("%d ", original[i]);
    printf("\n\n%-12s %12s %10s\n", "Algorithme", "Comparaisons", "Echanges");

    /* tri a bulles */
    memcpy(t, original, sizeof(original));
    comp = 0;
    ech = 0;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            comp++;
            if (t[j] > t[j + 1]) {
                int tmp = t[j];
                t[j] = t[j + 1];
                t[j + 1] = tmp;
                ech++;
            }
        }
    }
    printf("%-12s %12d %10d\n", "Bulles", comp, ech);

    /* tri par selection */
    memcpy(t, original, sizeof(original));
    comp = 0;
    ech = 0;
    for (i = 0; i < n - 1; i++) {
        int min = i;
        for (j = i + 1; j < n; j++) {
            comp++;
            if (t[j] < t[min])
                min = j;
        }
        if (min != i) {
            int tmp = t[i];
            t[i] = t[min];
            t[min] = tmp;
            ech++;
        }
    }
    printf("%-12s %12d %10d\n", "Selection", comp, ech);

    /* tri par insertion (un decalage compte comme un echange) */
    memcpy(t, original, sizeof(original));
    comp = 0;
    ech = 0;
    for (i = 1; i < n; i++) {
        int cle = t[i];
        j = i - 1;
        while (j >= 0) {
            comp++;
            if (t[j] > cle) {
                t[j + 1] = t[j];
                ech++;
                j--;
            } else {
                break;
            }
        }
        t[j + 1] = cle;
    }
    printf("%-12s %12d %10d\n", "Insertion", comp, ech);
}

void triUltime(void) {
    int choix;
    titre("DEFI : TRI ULTIME");
    printf("1. Jouer (tri manuel avec nombre limite d'echanges)\n");
    printf("2. Comparer les algorithmes de tri (mesures)\n");
    choix = lireEntier("Ton choix : ");
    if (choix == 1)
        triManuel();
    else if (choix == 2)
        comparerTris();
    else
        printf("Choix invalide.\n");
}

/* ------------------------------------------------------------------ */
/*  Tache 8 (supplementaire) : Devine le nombre                        */
/* ------------------------------------------------------------------ */

void devineNombre(void) {
    int secret = 1 + rand() % 100;
    int essais = 0, n;
    time_t debut;

    titre("DEFI BONUS : DEVINE LE NOMBRE");
    printf("J'ai choisi un nombre entre 1 et 100. Tu as 10 essais.\n");
    printf("Astuce : la recherche dichotomique permet de trouver en 7 essais maximum.\n");
    debut = time(NULL);

    while (essais < 10) {
        n = lireEntier("\nTa proposition : ");
        essais++;
        if (n == secret) {
            int sec = (int)(time(NULL) - debut);
            printf("Trouve en %d essai(s) !\n", essais);
            ajouterScore(calculerScore(25, 2, essais, sec));
            return;
        } else if (n < secret) {
            printf("Plus grand.\n");
        } else {
            printf("Plus petit.\n");
        }
    }
    printf("\nPerdu ! Le nombre etait %d.\n", secret);
}

/* ------------------------------------------------------------------ */
/*  Tache 7 : interface (menu principal)                               */
/* ------------------------------------------------------------------ */

void afficherMenu(void) {
    printf("\n*************************************\n");
    printf("*     ARENA DE DEFIS ALGORITHMIQUES  *\n");
    printf("*************************************\n");
    printf("Joueur : %s\n\n", nomJoueur);
    printf(" 1. Le Compte est Bon\n");
    printf(" 2. Mastermind Algorithmique\n");
    printf(" 3. Course de Robots\n");
    printf(" 4. Tri Ultime\n");
    printf(" 5. Devine le nombre (bonus)\n");
    printf(" 6. Classement\n");
    printf(" 0. Quitter\n");
}

int main(void) {
    char ligne[100];
    int choix;

    srand((unsigned int)time(NULL));

    printf("Bienvenue dans l'Arena de Defis Algorithmiques !\n");
    do {
        printf("Ton pseudo (sans espace) : ");
        lireLigne(ligne, sizeof(ligne));
    } while (sscanf(ligne, "%29s", nomJoueur) != 1);

    do {
        afficherMenu();
        choix = lireEntier("\nTon choix : ");
        switch (choix) {
            case 1: compteEstBon(); break;
            case 2: mastermind(); break;
            case 3: courseRobots(); break;
            case 4: triUltime(); break;
            case 5: devineNombre(); break;
            case 6: afficherClassement(); break;
            case 0: printf("A bientot %s !\n", nomJoueur); break;
            default: printf("Choix invalide.\n");
        }
    } while (choix != 0);

    return 0;
}
