#include "cub3d.h"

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

static int get_path(char *path, int len, char **copy)
{
    path = ft_skip_spaces(path);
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

/* Texture dosya yolunun okunabilir olduğunu kontrol eder. */
static int check_texture_path(char *path)
{
    return (access(path, R_OK) == 0);
}

/* Texture identifier'ından sonraki dosya yolunu bulur. */
static char *get_texture_path(char *line)
{
    line = ft_skip_spaces(line);
    line += 2;
    line = ft_skip_spaces(line);
    if (*line == '\0' || *line == '\r')
        return (NULL);
    return (line);
}

/* Tek bir texture tanımını kontrol eder ve game yapısına kaydeder. */
int extract_texture(t_game *game, char *line, int *seen)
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
