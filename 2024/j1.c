#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NB_ELEMENT 99999

void insertionSort(int *v, int length);

int main()
{
    int tab[NB_ELEMENT];
    FILE *fichier; // Pointeur vers le fichier
    int nb1, nb2, length = 0, sum = 0;
    int *liste1, *liste2;

    // Ouvrir le fichier en mode lecture ("r")
    fichier = fopen("j1-1.txt", "r");

    if (fichier == NULL)  // Vérification d'erreur
    {
        printf("Erreur : impossible d'ouvrir le fichier.\n");
        return 1;
    }

    // initialisation des vecteurs
    liste1 = (int *)malloc(sizeof(int));
    liste2 = (int *)malloc(sizeof(int));

    if (liste1 == NULL || liste2 == NULL)
    {
        printf("Erreur : initialisation impossible");
        return 1;
    }
    // Lire les données formatées
    while (fscanf(fichier, "%d   %d", &nb1, &nb2) != EOF)
    {
        liste1 = (int *)realloc(liste1, (length + 1) * sizeof(int));
        liste2 = (int *)realloc(liste2, (length + 1) * sizeof(int));
        liste1[length] = nb1;
        liste2[length] = nb2;
        length++;
    }

    insertionSort(liste1, length);
    insertionSort(liste2, length);

    for (int i = 0; i < NB_ELEMENT; i++)
    {
        tab[i] = 0;
    }
    

    for (int i = 0; i < length; i++)
    {
        tab[liste2[i]]++;
    }

    for (int i = 0; i < length; i++)
    {
        sum += liste1[i] * tab[liste1[i]];
    }
    

    printf("La somme vaut %d\n", sum);
    

    free(liste1);
    free(liste2);
    fclose(fichier);

    return 0;
}

void insertionSort(int *v, int length)
{
    int i, j, tmp;
    for (i = 0; i < length; i++)
    {
        tmp = v[i];
        for (j = i - 1; j >= 0 && v[j] > tmp; j--)
        {
            v[j + 1] = v[j];
        }
        v[j + 1] = tmp;
    }
    
}