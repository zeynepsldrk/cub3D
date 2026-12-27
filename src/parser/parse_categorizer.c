#include "cub3d.h"

/* Map karakterlerini, oyuncu sayısını ve haritanın kapalılığını kontrol eder. */
int map_checker(t_game *game)
{
    t_map *map;

    map = &(game->map);
    if (!map->map || map->map_height == 0 || map->map_width == 0)
        return (0);
    if (!check_map_content(game, map, 0))
        return (0);
    if (!map_is_closed(map))
        return (0);
    return (1);
}

/* Map'i game yapısına yerleştirir ve map kontrollerini gerçekleştirir. */
int extract_map(t_game *game)
{
    int start;

    if (!game || !game->file || game->map.map)
        return (0);
    start = find_map_start(game->file);
    if (start < 0)
        return (0);
    map_dimensions(game->file, start, &game->map);
    if (!allocate_map(&game->map))
        return (0);
    copy_map(game->file, start, &game->map);
    if (!map_checker(game))
    {
        free_map(&game->map);
        return (0);
    }
    return (1);
}

//.cub dosyasının içeriğini ayırarak kontrol eden fonksiyon
int categorize_parser_checker(t_game *game)
{
    if (extract_map(game))
        return (parser_error(game));
    if(!extract_texture(game))
        return (parser_error(game));
    if(!extract_color(game))
        return (parser_error(game));
    //buraya geldiğinde harita, texture ve color kontrolü bitmiş olacak
    //file free edilebilir
    array_free(game->file);
    return (0);
}
