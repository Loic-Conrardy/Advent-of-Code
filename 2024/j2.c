#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGNE 256

int fcttest(int *tab, int length);

int main()
{
    FILE *fichier; // Pointeur vers le fichier
    int nb, length, sum = 0;
    int verif, validity;
    char ligne[MAX_LIGNE];

    // Ouvrir le fichier en mode lecture ("r")
    fichier = fopen("j2.txt", "r");

    if (fichier == NULL)  // Vérification d'erreur
    {
        printf("Erreur : impossible d'ouvrir le fichier.\n");
        return 1;
    }

    // Lire les données formatées
    while (fgets(ligne, sizeof(ligne), fichier) != NULL)
    {
        char *token = strtok(ligne, " "); // Découpe la ligne en "tokens" (nombres séparés par un espace)
        int *liste = (int *)malloc(sizeof(int));
        length = 0;

        // Lire chaque nombre sur la ligne
        while (token != NULL)
        {
            liste = (int *)realloc(liste, (length + 1) * sizeof(int));
            nb = atoi(token); // Convertir le token en un entier
            liste[length] = nb;
            token = strtok(NULL, " "); // Passer au prochain token
            length++;
        }
        
        validity = fcttest(liste, length);
        int *newTab = (int *)malloc((length - 1) * sizeof(int));

        for (int i = 0; i < length && validity == 0; i++)
        {
            for (int j = 0; j < length; j++)
            {
                if (i > j)
                    newTab[j] = liste[j];
                else if (j > i)
                    newTab[j - 1] = liste[j];
            }
            validity = fcttest(newTab, length - 1);
        }
        
        if (validity == 1)
            sum++;

        free(newTab);
        free(liste);
    }

    printf("la somme vaut %d\n", sum);

    fclose(fichier);

    return 0;
}

int fcttest(int *tab, int length)
{
    int verif, test = 1;
    for (int i = 1; i < length; i++)
    {
        if (i == 1)
        {
            if (tab[i] > tab[i - 1])
                verif = 1;
            else
                verif = 0;
        }
        
        if (verif == 1)
        {
            //  augmente
            if (tab[i] <= tab[i - 1])
                test = 0;
            else if (tab[i] - tab[i - 1] > 3 || tab[i] - tab[i - 1] < 1)
                test = 0;
        }
        else
        {
            //  diminue
            if (tab[i] >= tab[i - 1])
                test = 0;
            else if (tab[i - 1] - tab[i] > 3 || tab[i - 1] - tab[i] < 1)
                test = 0;
        }
    }
    return test;
}