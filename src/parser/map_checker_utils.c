#include "cub3d.h"

void set_player(t_game *game, int x, int y, char direction)
{
    game->player.coordinates[0] = (float)x + 0.5f;
    game->player.coordinates[1] = (float)y + 0.5f;
    game->player.direction = direction;
}

/* Bir koordinatın map sınırları içerisinde ve boşluk dışında olduğunu kontrol eder. */
int is_inside_map(t_map *map, int x, int y)
{
    if (x < 0 || y < 0 || x >= map->map_width
        || y >= map->map_height)
        return (0);
    return (map->map[y][x] != ' ');
}

/* Yürünebilir hücrenin dört komşusunun da geçerli olduğunu kontrol eder. */
int check_neighbors(t_map *map, int x, int y)
{
    if (!is_inside_map(map, x - 1, y) || !is_inside_map(map, x + 1, y))
        return (0);
    if (!is_inside_map(map, x, y - 1) || !is_inside_map(map, x, y + 1))
        return (0);
    return (1);
}

/* Yürünebilir alanların boşluklara açılmadığını kontrol eder. */
int map_is_closed(t_map *map)
{
    int x;
    int y;
    char c;

    y = 0;
    while (y < map->map_height)
    {
        x = 0;
        while (x < map->map_width)
        {
            if (is_inside_map(map, x, y))
                c = map->map[y][x];
            if ((c == '0' || ft_is_player_char(c))
                && !check_neighbors(map, x, y))
                return (0);
            x++;
        }
        y++;
    }
    return (1);
}

/* Geçersiz karakterleri ve oyuncu sayısını kontrol eder. */
int check_map_content(t_game *game, t_map *map, int players)
{
    int x;
    int y;

    x = 0;
    y = 0;
    while (y < map->map_height)
    {
        x = 0;
        while (map->map[y][x])
        {
            if (ft_is_player_char(map->map[y][x]))
            {
                players++;
                set_player(game, x, y, map->map[y][x]);
            }
            x++;
        }
        y++;
    }
    if (players != 1)
        set_player(game, 0, 0, '\0');
    return (players == 1);
}
