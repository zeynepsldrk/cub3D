#include "cub3d.h"

void free_map(t_map *map)
{
    int i;

    if (map->map)
    {
        i = 0;
        while (i < map->map_height)
            free(map->map[i++]);
        free(map->map);
    }
    map->map = NULL;
    map->map_width = 0;
    map->map_height = 0;
}
