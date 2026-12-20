# Calculatrice matricielle (C)

Programme en C, en console, pour effectuer des opérations sur des matrices.

## Fonctionnalités

- Saisie de deux matrices A et B (jusqu'à 10 × 10)
- Addition et soustraction
- Multiplication (A × B)
- Transposée
- Déterminant des matrices 2×2 et 3×3
- Gestion des erreurs de dimensions (opération refusée avec un message clair)

## Compétences mises en pratique

- Tableaux à deux dimensions
- Décomposition modulaire (une fonction par opération)
- Structures (`struct`) et passage par référence (pointeurs)
- Validation de saisie (`fgets`, `strtod`)

## Logique de la multiplication

![Schéma de la multiplication](schema_multiplication.png)

La multiplication A × B n'est possible que si le nombre de colonnes de A est égal au nombre de lignes de B. Chaque case c(i,j) est la somme des produits de la ligne i de A par la colonne j de B.

## Compilation et utilisation

```bash
gcc -o calculatrice calculatrice_matricielle.c
./calculatrice
```

Sous Windows, lancez `calculatrice.exe`.
