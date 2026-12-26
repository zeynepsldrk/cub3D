#include "cub3d.h"

int ft_isspace(char *line)
{
    int i;

    i = 0;
    while (line[i])
    {
        if (line[i] != ' ' && (line[i] < '\t' || line[i] > '\r'))
            return (0);
        i++;
    }
    return (1);
}
