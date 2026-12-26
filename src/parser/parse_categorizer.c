#include "cub3d.h"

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
    if (!map_checker(game) || !map_is_closed(&game->map))
    {
        free_map(&game->map);
        return (0);
    }
    return (1);
}

/* Map karakterlerini kontrol eder ve tam olarak bir oyuncu arar. */
int map_checker(t_game *game)
{
    int x;
    int y;
    int player_count;
    char c;

    y = 0;
    player_count = 0;
    while (y < game->map.map_height)
    {
        x = 0;
        while (x < game->map.map_width)
        {
            c = game->map.map[y][x];
            if (!is_valid_map_char(c))
                return (0);
            if (is_player_char(c))
            {
                player_count++;
                set_player(game, x, y, c);
            }
            x++;
        }
        y++;
    }
    return (player_count == 1);
}

//.cub dosyasının içeriğini ayırarak kontrol eden fonksiyon
int categorize_parser_checker(t_game *game)
{
    if (extract_map(game))
        return (parser_error(game));
    if(!map_checker(&game->map))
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
