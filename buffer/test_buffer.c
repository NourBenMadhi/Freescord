#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include "buffer.h"


#define BUF_SIZE 64



int main(void)
{
    int fd;
    struct buffer *b;
    char ligne[BUF_SIZE];
    int c;

    fd = open("./buffer/test.txt", O_RDONLY);

    if (fd < 0)
    {
        perror("open");
        return 1;
    }

    /* Création buffer */
    b = buff_create(fd, BUF_SIZE);

    if (b == NULL)
    {
        printf("buff_create\n");
        close(fd);
        return 1;
    }

    printf("Buffer créé avec succès.\n");

    /******************************************/

    c = buff_getc(b);
    printf("Premier caractère lu : %c\n", c);

    c = buff_getc(b);
    printf("Deuxième caractère lu : %c\n", c);

    /******************************************/

    buff_ungetc(b, c);

    c = buff_getc(b);
    printf("Caractère relu après ungetc : %c\n", c);

    /******************************************/

    if (buff_ready(b))
        printf("Des octets sont encore disponibles dans le buffer.\n");
    else
        printf("Buffer vide.\n");

    /******************************************/

    while (buff_fgets(b, ligne, BUF_SIZE) != NULL)
    {
        printf("Ligne lue : %s", ligne);
    }

    printf("\n");

    /******************************************/

    if (buff_eof(b))
        printf("Oui\n");
    else
        printf("Non\n");

    /******************************************/
    buff_free(b);
    close(fd);

    return 0;
}
