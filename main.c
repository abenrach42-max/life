#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void    ft_putstr(char *str)
{
    int i = 0;
    while (str[i] != '\0')
    {
        putchar(str[i]);
        i++;
    }
    return ;
}

void    free_tab(char **tab, int row)
{
    for (int i = 0; i < row; i++)
        free(tab[i]);
    free(tab);
    return ;
}

char **init_tab(int col, int row)
{
    char **tab;
    tab = (char **)malloc(sizeof(char *) * row);
    if (tab == NULL)
        return (NULL);
    for (int i = 0; i< row; i++)
    {
        tab[i] = (char *)malloc(sizeof(char) * (col + 1));
        if (tab[i] == NULL)
            return (free_tab(tab, i), NULL);
        for (int y = 0; y < col; y++)
            tab[i][y] = ' ';
        tab[i][col] = '\0';
    }
    return (tab);
}

char    **write_tab(char **tab, int row, int col)
{
    int i = 0;
    int y = 0;
    int write = 0;
    char buffer;
    while ((read(0, &buffer, 1)) == 1)
    {
        if (buffer == 'w')
        {
            i--;
            if (i < 0)
                return (free_tab(tab, row), NULL);
            break;
        }
        else if (buffer == 's')
        {
            i++;
            if (i < 0)
                return (free_tab(tab, row), NULL);
            break;
        }
    }
}

int main(int ac, char **av)
{
    if (ac != 4)
        return (1);
    int col = atoi(av[1]);
    int row = atoi(av[2]);
    int it = atoi(av[3]);
    (void)it;
    char **tab = init_tab(col, row);
    if (tab == NULL)
        return (1);
    //ecriture tu tab
    tab = write_tab(tab, row, col);
    if (tab == NULL)
        return (1);
    // affichage du tableau
    for (int i = 0; i < row; i++)
    {
        ft_putstr(tab[i]);
        putchar('\n');
    }
    free_tab(tab, row);
    return (0);
}