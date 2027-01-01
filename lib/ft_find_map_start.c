#include "cub3d.h"

/* Map başlangıcının dosyadaki satır indeksini bulur. */
int ft_find_map_start(char **file)
{
    int i;

    i = 0;
    while (file[i])
    {
        if (ft_is_map_start(file[i]))
            return (i);
        i++;
    }
    return (-1);
}
