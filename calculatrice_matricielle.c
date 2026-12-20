/*
 * Calculatrice matricielle en console
 * Compilation : gcc -Wall -Wextra -o calculatrice calculatrice_matricielle.c
 * Execution   : ./calculatrice   (calculatrice.exe sous Windows)
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX 10   /* dimension maximale d'une matrice : 10 x 10 */

typedef struct {
    int    lignes;
    int    colonnes;
    double v[MAX][MAX];
} Matrice;

/* ---------- Saisie securisee ---------- */

/* Le resultat est renvoye par pointeur (passage par reference). */
void lireReel(const char *invite, double *valeur)
{
    char buf[64], *fin;
    double x;

    while (1) {
        printf("%s", invite);
        if (fgets(buf, sizeof buf, stdin) == NULL) {
            printf("\nFin de saisie.\n");
            exit(0);
        }
        for (char *p = buf; *p; p++)      /* accepte la virgule : 2,5 */
            if (*p == ',') *p = '.';

        x = strtod(buf, &fin);
        if (fin == buf || (*fin != '\n' && *fin != '\0')) {
            printf("  Entree invalide, tapez un nombre.\n");
            continue;
        }
        *valeur = x;
        return;
    }
}

void lireEntier(const char *invite, int min, int max, int *valeur)
{
    double x;
    while (1) {
        lireReel(invite, &x);
        if (x != (int)x)
            printf("  Tapez un nombre entier.\n");
        else if (x < min || x > max)
            printf("  La valeur doit etre entre %d et %d.\n", min, max);
        else
            break;
    }
    *valeur = (int)x;
}

/* ---------- Entrees / sorties de matrices ---------- */

void saisirMatrice(Matrice *m, const char *nom)
{
    char invite[40];

    printf("\n-- Saisie de la matrice %s --\n", nom);
    lireEntier("Nombre de lignes   : ", 1, MAX, &m->lignes);
    lireEntier("Nombre de colonnes : ", 1, MAX, &m->colonnes);

    for (int i = 0; i < m->lignes; i++)
        for (int j = 0; j < m->colonnes; j++) {
            sprintf(invite, "  %s[%d][%d] = ", nom, i + 1, j + 1);
            lireReel(invite, &m->v[i][j]);
        }
}

void afficherMatrice(const Matrice *m, const char *nom)
{
    printf("\n%s (%d x %d) :\n", nom, m->lignes, m->colonnes);
    for (int i = 0; i < m->lignes; i++) {
        printf("  | ");
        for (int j = 0; j < m->colonnes; j++) {
            double x = m->v[i][j];
            if (x == 0.0) x = 0.0;        /* evite l'affichage de -0.00 */
            printf("%9.2f ", x);
        }
        printf("|\n");
    }
}

/* ---------- Operations ----------
   Chaque fonction renvoie 1 si l'operation est possible, 0 si les
   dimensions sont incompatibles (gestion d'erreur). */

int ajouter(const Matrice *a, const Matrice *b, Matrice *r, int signe)
{
    if (a->lignes != b->lignes || a->colonnes != b->colonnes)
        return 0;
    r->lignes   = a->lignes;
    r->colonnes = a->colonnes;
    for (int i = 0; i < a->lignes; i++)
        for (int j = 0; j < a->colonnes; j++)
            r->v[i][j] = a->v[i][j] + signe * b->v[i][j];
    return 1;
}

int multiplier(const Matrice *a, const Matrice *b, Matrice *r)
{
    if (a->colonnes != b->lignes)         /* condition : colonnes(A) = lignes(B) */
        return 0;
    r->lignes   = a->lignes;
    r->colonnes = b->colonnes;
    for (int i = 0; i < a->lignes; i++)
        for (int j = 0; j < b->colonnes; j++) {
            r->v[i][j] = 0;
            for (int k = 0; k < a->colonnes; k++)
                r->v[i][j] += a->v[i][k] * b->v[k][j];
        }
    return 1;
}

void transposer(const Matrice *a, Matrice *r)
{
    r->lignes   = a->colonnes;
    r->colonnes = a->lignes;
    for (int i = 0; i < a->lignes; i++)
        for (int j = 0; j < a->colonnes; j++)
            r->v[j][i] = a->v[i][j];
}

/* Determinant des matrices 2x2 et 3x3 (regle de Sarrus pour 3x3). */
int determinant(const Matrice *a, double *det)
{
    if (a->lignes != a->colonnes || a->lignes < 2 || a->lignes > 3)
        return 0;

    if (a->lignes == 2) {
        *det = a->v[0][0] * a->v[1][1] - a->v[0][1] * a->v[1][0];
    } else {
        *det = a->v[0][0] * (a->v[1][1] * a->v[2][2] - a->v[1][2] * a->v[2][1])
             - a->v[0][1] * (a->v[1][0] * a->v[2][2] - a->v[1][2] * a->v[2][0])
             + a->v[0][2] * (a->v[1][0] * a->v[2][1] - a->v[1][1] * a->v[2][0]);
    }
    return 1;
}

/* ---------- Menu ---------- */

void afficherDimension(const char *nom, const Matrice *m)
{
    if (m->lignes == 0)
        printf("  %s : (non saisie)\n", nom);
    else
        printf("  %s : %d x %d\n", nom, m->lignes, m->colonnes);
}

/* Verifie qu'une matrice a ete saisie avant de l'utiliser. */
int estSaisie(const Matrice *m, const char *nom)
{
    if (m->lignes == 0) {
        printf("  Erreur : la matrice %s n'est pas encore saisie.\n", nom);
        return 0;
    }
    return 1;
}

int main(void)
{
    Matrice A = {0}, B = {0}, R;
    double det;
    int choix;

    do {
        printf("\n===== CALCULATRICE MATRICIELLE =====\n");
        afficherDimension("A", &A);
        afficherDimension("B", &B);
        printf("1. Saisir la matrice A\n");
        printf("2. Saisir la matrice B\n");
        printf("3. Afficher A et B\n");
        printf("4. Addition       A + B\n");
        printf("5. Soustraction   A - B\n");
        printf("6. Multiplication A x B\n");
        printf("7. Transposee de A\n");
        printf("8. Determinant de A (2x2 ou 3x3)\n");
        printf("0. Quitter\n");
        lireEntier("Votre choix : ", 0, 8, &choix);

        switch (choix) {
            case 1: saisirMatrice(&A, "A"); break;
            case 2: saisirMatrice(&B, "B"); break;
            case 3:
                if (estSaisie(&A, "A")) afficherMatrice(&A, "A");
                if (estSaisie(&B, "B")) afficherMatrice(&B, "B");
                break;
            case 4:
            case 5:
                if (estSaisie(&A, "A") && estSaisie(&B, "B")) {
                    if (ajouter(&A, &B, &R, choix == 4 ? 1 : -1))
                        afficherMatrice(&R, choix == 4 ? "A + B" : "A - B");
                    else
                        printf("  Erreur : A (%dx%d) et B (%dx%d) doivent avoir "
                               "les memes dimensions.\n",
                               A.lignes, A.colonnes, B.lignes, B.colonnes);
                }
                break;
            case 6:
                if (estSaisie(&A, "A") && estSaisie(&B, "B")) {
                    if (multiplier(&A, &B, &R))
                        afficherMatrice(&R, "A x B");
                    else
                        printf("  Erreur : colonnes de A (%d) different des "
                               "lignes de B (%d).\n", A.colonnes, B.lignes);
                }
                break;
            case 7:
                if (estSaisie(&A, "A")) {
                    transposer(&A, &R);
                    afficherMatrice(&R, "Transposee de A");
                }
                break;
            case 8:
                if (estSaisie(&A, "A")) {
                    if (determinant(&A, &det))
                        printf("\nDeterminant de A = %.2f\n", det);
                    else
                        printf("  Erreur : A doit etre carree, de taille 2x2 ou 3x3 "
                               "(A est %dx%d).\n", A.lignes, A.colonnes);
                }
                break;
        }
    } while (choix != 0);

    printf("A bientot !\n");
    return 0;
}
