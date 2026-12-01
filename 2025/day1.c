#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <string.h>

#define NOM_FICHIER "data1.txt"
#define MAX 100

int main()
{
    int pos = 50, cmp = 0;
    char tmp;
    char direction;
    int nb = 0;
    int fd = open(NOM_FICHIER, O_RDONLY);
    if (fd == -1)
    {
        fprintf(stderr, "Erreur: ouverture du fichier impossible\n");
    }

    while (read(fd, &tmp, sizeof(char)) > 0)
    {
        //printf("char = %c", tmp);
        if (tmp == 'L' || tmp == 'R')
            direction = tmp;
        else if (tmp >= '0' && tmp <= '9')
            nb = 10 * nb + (tmp - '0');
        else
        {
            // tmp = \n
            //printf("nb = %d\n", nb);
            for (int i = 0; i < nb; i++)
            {
                if (direction == 'L')
                {
                    pos--;
                    if (pos < 0)
                        pos = 99;
                }
                else
                {
                    pos++;
                    if (pos > 99)
                        pos = 0;
                }

                if (pos == 0)
                {
                    cmp++;
                    //printf("nb = %d\n", nb);
                }
            }
            
            //printf("pos = %d\n", pos);

            nb = 0;
        }
    }

    printf("Le mot de passe: %d\n", cmp);

    close(fd);
    
    return 0;
}