#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <string.h>
#include <math.h>

#define NOM_FICHIER "data3.txt"
#define MAX 1000

int main()
{
    int fd = open(NOM_FICHIER, O_RDONLY);
    char tmp;
    int sum = 0;
    int nbDigit = 0;
    int posMax, posMax2;
    int tab[MAX];
    if (fd == -1)
    {
        fprintf(stderr, "Erreur: ouverture du fichier impossible\n");
    }

    while (read(fd, &tmp, sizeof(char)) > 0)
    {
        //printf("%c\n", tmp);
        if (tmp >= '0' && tmp <= '9')
        {
            tab[nbDigit] = tmp - '0';
            nbDigit++;
        }
        else if (tmp == '\n')
        {
            posMax = 0;
            for (int i = 1; i < nbDigit - 1; i++)
            {
                if (tab[posMax] < tab[i])
                    posMax = i;
            }
            posMax2 = posMax + 1;
            for (int j = posMax2 + 1; j < nbDigit; j++)
            {
                if (tab[posMax2] < tab[j])
                    posMax2 = j;
            }
            sum += 10 * tab[posMax] + tab[posMax2];

            nbDigit = 0;
        }
    }

    printf("somme = %d\n", sum);

    close(fd);
    
    return 0;
}