#include "cub3d.h"

static void copy_map(char **file, int start, t_map *map)
{
    int i;
    int j;

    i = 0;
    while (i < map->map_height)
    {
        j = 0;
        while (j < line_length(file[start + i]))
        {
            map->map[i][j] = file[start + i][j];
            j++;
        }
        i++;
    }
}

static int allocate_map(t_map *map)
{
    int i;
    int j;

    map->map = calloc(map->map_height, sizeof(char *));
    if (!map->map)
        return (0);
    i = 0;
    while (i < map->map_height)
    {
        map->map[i] = malloc(map->map_width + 1);
        if (!map->map[i])
        {
            free_map(map);
            return (0);
        }
        j = 0;
        while (j < map->map_width)
            map->map[i][j++] = ' ';
        map->map[i][j] = '\0';
        i++;
    }
    return (1);
}

/* Map'in yüksekliğini ve en uzun satırın genişliğini hesaplar. */
static void map_dimensions(char **file, int start, t_map *map)
{
    int i;
    int length;

    i = start;
    map->map_height = 0;
    map->map_width = 0;
    while (file[i])
    {
        length = line_length(file[i]);
        if (length > map->map_width)
            map->map_width = length;
        map->map_height++;
        i++;
    }
}

/* Satırın başındaki boşlukları geçerek ilk karakteri bulur. */
static char first_map_char(char *line)
{
    while (*line == ' ')
        line++;
    return (*line);
}

/* Dosyanın tamamında ilk map satırını arar. */
static int find_map_start(char **file)
{
    int i;

    i = 0;
    while (file[i])
    {
        if (!isspace(file[i]) && first_map_char(file[i]) == '1')
            return (i);
        i++;
    }
    return (-1);
}