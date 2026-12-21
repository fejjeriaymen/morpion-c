#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 3
#define VIDE '.'
#define TAILLE_NOM 30

void lireLigne(char ligne[], int taille) {
    int c;
    do {
        if (fgets(ligne, taille, stdin) == NULL) exit(0);
        if (strchr(ligne, '\n') == NULL)
            while ((c = getchar()) != '\n' && c != EOF); /* vider le reste */
    } while (strspn(ligne, " \t\r\n") == strlen(ligne));
}

void lireNom(const char message[], char nom[]) {
    char ligne[100];
    printf("%s", message);
    lireLigne(ligne, sizeof ligne);
    sscanf(ligne, "%29s", nom);
}

int menu(void) {
    char ligne[100], extra;
    int choix;
    while (1) {
        printf("\n=============================\n");
        printf("           MORPION\n");
        printf("=============================\n");
        printf("1. Joueur contre joueur\n");
        printf("2. Joueur contre ordinateur\n");
        printf("3. Quitter\n\nVotre choix : ");
        lireLigne(ligne, sizeof ligne);
        if (sscanf(ligne, "%d %c", &choix, &extra) == 1 && choix >= 1 && choix <= 3)
            return choix;
        printf("Choix invalide !\n");
    }
}


void initGrille(char g[N][N]) {
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            g[i][j] = VIDE;
}

void afficher(char g[N][N]) {
    int i, j;
    printf("\n        X=1     X=2     X=3\n");
    printf("    +-------+-------+-------+\n");
    for (i = 0; i < N; i++) {
        printf("Y=%d |", i + 1);
        for (j = 0; j < N; j++)
            printf("   %c   |", g[i][j]);
        printf("\n    +-------+-------+-------+\n");
    }
}


int gagne(char g[N][N], char s) {
    int i;
    for (i = 0; i < N; i++) {
        if (g[i][0] == s && g[i][1] == s && g[i][2] == s) return 1; /* ligne */
        if (g[0][i] == s && g[1][i] == s && g[2][i] == s) return 1; /* colonne */
    }
    if (g[0][0] == s && g[1][1] == s && g[2][2] == s) return 1;
    if (g[0][2] == s && g[1][1] == s && g[2][0] == s) return 1;
    return 0;
}

/* ---------- Coups ---------- */

void coupJoueur(char g[N][N], char s) {
    char ligne[100], extra;
    int x, y;
    while (1) {
        printf("Position X Y (1 a 3) > ");
        lireLigne(ligne, sizeof ligne);
        if (sscanf(ligne, "%d %d %c", &x, &y, &extra) != 2)
            printf("Saisie invalide !\n");
        else if (x < 1 || x > N || y < 1 || y > N)
            printf("Position invalide !\n");
        else if (g[y - 1][x - 1] != VIDE)
            printf("Case deja occupee !\n");
        else {
            g[y - 1][x - 1] = s; /* les indices commencent a 0 */
            return;
        }
    }
}

/* V1 : une case libre au hasard */
void coupAleatoire(char g[N][N]) {
    int i, j;
    do {
        i = rand() % N;
        j = rand() % N;
    } while (g[i][j] != VIDE);
    g[i][j] = 'O';
}

/* Si une case fait gagner s, l'ordinateur y joue et on retourne 1 */
int essayer(char g[N][N], char s) {
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            if (g[i][j] == VIDE) {
                g[i][j] = s;           /* essai */
                if (gagne(g, s)) {
                    g[i][j] = 'O';
                    return 1;
                }
                g[i][j] = VIDE;        /* annuler l'essai */
            }
    return 0;
}

/* V2 : gagner, sinon bloquer, sinon centre, sinon hasard */
void coupOrdinateur(char g[N][N]) {
    if (essayer(g, 'O')) return;
    if (essayer(g, 'X')) return;
    if (g[1][1] == VIDE) { g[1][1] = 'O'; return; }
    coupAleatoire(g);
}

/* ---------- Partie ---------- */

void jouerPartie(int mode) {
    char g[N][N];
    char nom1[TAILLE_NOM], nom2[TAILLE_NOM] = "Ordinateur";
    char symbole, *nom;
    int coups = 0;

    lireNom("Nom du joueur 1 (X) : ", nom1);
    if (mode == 1)
        lireNom("Nom du joueur 2 (O) : ", nom2);

    initGrille(g);
    symbole = (rand() % 2 == 0) ? 'X' : 'O'; /* tirage au sort */
    afficher(g);

    while (1) {
        nom = (symbole == 'X') ? nom1 : nom2;
        printf("\nAu tour de %s (%c)\n", nom, symbole);

        if (mode == 2 && symbole == 'O')
            coupOrdinateur(g);
        else
            coupJoueur(g, symbole);
        coups++;
        afficher(g);

        if (gagne(g, symbole)) {
            printf("\nVictoire de %s (%c) !\n", nom, symbole);
            return;
        }
        if (coups == N * N) {
            printf("\nMatch nul !\n");
            return;
        }
        symbole = (symbole == 'X') ? 'O' : 'X';
    }
}

int main(void) {
    int choix;
    srand((unsigned)time(NULL));
    while ((choix = menu()) != 3)
        jouerPartie(choix);
    printf("Au revoir !\n");
    return 0;
}
