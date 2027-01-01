#include "cub3d.h"

/* Dört texture ve iki renk tanımının tamamlandığını kontrol eder. */
static int all_definitions_found(int *seen)
{
    int i;

    i = 0;
    while (i < 6)
    {
        if (!seen[i])
            return (0);
        i++;
    }
    return (1);
}

/* Satırın identifier bilgisini belirler. */
static int get_identifier(char *line)
{
    line = ft_skip_spaces(line);
    if (line[0] == 'N' && line[1] == 'O' && (line[2] == ' ' || line[2] == '\t'))
        return (0);
    if (line[0] == 'S' && line[1] == 'O' && (line[2] == ' ' || line[2] == '\t'))
        return (1);
    if (line[0] == 'W' && line[1] == 'E' && (line[2] == ' ' || line[2] == '\t'))
        return (2);
    if (line[0] == 'E' && line[1] == 'A' && (line[2] == ' ' || line[2] == '\t'))
        return (3);
    if (line[0] == 'F' && (line[1] == ' ' || line[1] == '\t'))
        return (4);
    if (line[0] == 'C' && (line[1] == ' ' || line[1] == '\t'))
        return (5);
    return (-1);
}

int parse_texture_color(t_game *game, int *seen, int i, int map_start)
{
    while (i < map_start)
    {
        if (!ft_isspace(game->file[i]))
        {
            if (get_identifier(game->file[i]) < 0)
                return (0);
            if (get_identifier(game->file[i]) < 4)
            {
                if (!extract_texture(game, game->file[i], seen))
                    return (0);
            }
            else if (!extract_color(game, game->file[i], seen))
                return (0);
        }
        i++;
    }
    return (1);
}

/* Map öncesindeki texture ve color tanımlarını tek seferde işler. */
int extract_texture_and_color(t_game *game)
{
    int i;
    int map_start;
    int seen[6];

    if (!game || !game->file)
        return (0);
    i = 0;
    while (i < 6)
        seen[i++] = 0;
    map_start = ft_find_map_start(game->file);
    if (map_start < 0)
        return (0);
    if (!parse_texture_color(game, seen, 0, map_start))
        return (0);
    return (all_definitions_found(seen));
}