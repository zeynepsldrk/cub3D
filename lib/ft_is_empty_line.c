#include "cub3d.h"

int ft_is_empty_line(char *line)
{
    int i;

    i = 0;
    while(line[i])
    {
        if(line[i] != '\n')
            return (0);
        i++;
    }
    return (1);
}
