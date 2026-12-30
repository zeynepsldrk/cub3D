#include "cub3d.h"

/* Satırın başındaki boşluk ve tab karakterlerini geçer. */
static char *skip_spaces(char *str)
{
    while (*str == ' ' || *str == '\t')
        str++;
    return (str);
}

/* Map başlangıcının dosyadaki satır indeksini bulur. */
static int find_map_start(char **file)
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

/* Satırın identifier bilgisini belirler. */
static int get_identifier(char *line)
{
    line = skip_spaces(line);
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

int get_path(char *path, int len, char **copy)
{
    path = skip_spaces(path);
    len = ft_strlen(path);
    while (len > 0 && (path[len - 1] == ' ' || path[len - 1] == '\t'))
        len--;
    if (len == 0)
        return (0);
    *copy = malloc(len + 1);
    if (!*copy)
        return (0);
    len = ft_strlcpy(*copy, path, len + 1); // +1 için emin değilim
    return (1);
}

/* Texture yolunu doğru game alanına yerleştirir. */
static void set_texture(t_game *game, int id, char *path)
{
    if (id == 0)
        game->texture_file.no_texture = path;
    else if (id == 1)
        game->texture_file.so_texture = path;
    else if (id == 2)
        game->texture_file.we_texture = path;
    else if (id == 3)
        game->texture_file.ea_texture = path;
}

/* Texture dosya yolunun okunabilir olduğunu kontrol eder. */
static int check_texture_path(char *path)
{
    return (access(path, R_OK) == 0);
}

/* Texture identifier'ından sonraki dosya yolunu bulur. */
static char *get_texture_path(char *line)
{
    line = skip_spaces(line);
    line += 2;
    line = skip_spaces(line);
    if (*line == '\0' || *line == '\r')
        return (NULL);
    return (line);
}

/* Tek bir texture tanımını kontrol eder ve game yapısına kaydeder. */
static int extract_texture(t_game *game, char *line, int *seen)
{
    int id;
    int len;
    char *path;
    char *copy;

    id = get_identifier(line);
    if (id < 0 || id > 3 || seen[id])
        return (0);
    path = get_texture_path(line);
    if (!path || !get_path(path, &copy))
        return (0);
    if (!check_texture_path(copy))
        return (free(copy), 0);
    set_texture(game, id, copy);
    seen[id] = 1;
    return (1);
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
    map_start = find_map_start(game->file);
    if (map_start < 0)
        return (0);
    if (!parse_texture_color(game, seen, 0, map_start))
        return (0);
    return (all_definitions_found(seen));
}
