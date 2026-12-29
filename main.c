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
        }
        else if (buffer == 's')
        {
            i++;
            if (i > (row - 1))
                return (free_tab(tab, row), NULL);
        }
        else if (buffer == 'a')
        {
            y--;
            if (y < 0)
                return (free_tab(tab, row), NULL);
        }
        else if (buffer == 'd')
        {
            y++;
            if (y > (col - 1))
                return (free_tab(tab, row), NULL);
        }
        else if (buffer == 'x')
        {
            if (write == 1)
                write = 0;
            else if (write == 0)
                write = 1;
        }
        if (write == 1 && tab[i][y] == ' ')
            tab[i][y] = 'O';
    }
    return (tab);
}

int count_voisin(char **tab, int i, int j, int row, int col)
{
    int count = 0;
    for (int x = -1; x <= 1; x++)
    {
        for (int y = -1; y <= 1; y++)
        {
            if (x == 0 && y == 0)
                continue;
            int idx_x = x + i;
            int idx_y = y + j;
            if (idx_x >= 0 && idx_x < row && idx_y >= 0 && idx_y < col)
            {
                if (tab[idx_x][idx_y] == 'O')
                    count++;
            }
        }
    }
    return (count);
}

char    **do_itaration(char **tab, int row, int col, int it)
{
    int x = 0;
    char **new_tab;
    while (x < it)
    {
        new_tab = init_tab(col, row);
        if (new_tab == NULL)
            return (free_tab(tab, row), NULL);
        for (int i = 0; i < row; i++)
        {
            for (int j = 0; j < col; j++)
            {
                int count = count_voisin(tab, i, j, row, col);
                if (tab[i][j] == 'O' && (count == 2 || count == 3))
                    new_tab[i][j] = 'O';
                else if (tab[i][j] == ' ' && count == 3)
                    new_tab[i][j] = 'O';
                else
                    new_tab[i][j] = ' ';
            }
        }
        free_tab(tab, row);
        tab = new_tab;
        x++;
    }
    return (tab);
}

int main(int ac, char **av)
{
    if (ac != 4)
        return (1);
    int col = atoi(av[1]);
    int row = atoi(av[2]);
    int it = atoi(av[3]);
    char **tab = init_tab(col, row);
    if (tab == NULL)
        return (1);
    //ecriture tu tab
    tab = write_tab(tab, row, col);
    if (tab == NULL)
        return (1);
    // iterateur
    tab = do_itaration(tab, row, col, it);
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