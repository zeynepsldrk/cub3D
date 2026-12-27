#include "cub3d.h"

void free_map(t_map *map)
{
    if (map->map)
        array_free(map->map);
    map->map = NULL;
    map->map_width = 0;
    map->map_height = 0;
}
