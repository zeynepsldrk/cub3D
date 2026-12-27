#include "cub3d.h"

int ft_is_map_start(char *line)
{
    int i;

    i = 0;
    while (line[i] == ' ')
        i++;
    return (line[i] == '1');
}
