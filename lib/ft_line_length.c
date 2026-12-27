#include "cub3d.h"

int ft_line_length(char *line)
{
    int i;

    i = 0;
    while (line[i])
        i++;
    return (i);
}
