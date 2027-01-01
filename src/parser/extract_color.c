#include "cub3d.h"

/* RGB değerlerini taban veya tavan rengi olarak kaydeder. */
static void set_color(t_game *game, int id, int *rgb)
{
    int i;

    i = 0;
    while (i < 3)
    {
        if (id == 4)
            game->color.floor[i] = rgb[i];
        else
            game->color.ceiling[i] = rgb[i];
        i++;
    }
}

/* Sayının önündeki boşlukları geçerek RGB değerini okur. */
static int parse_number(char **str, int *value)
{
    int number;
    int digits;

    *str = ft_skip_spaces(*str);
    number = 0;
    digits = 0;
    while (**str >= '0' && **str <= '9')
    {
        number = number * 10 + (**str - '0');
        if (number > 255)
            return (0);
        (*str)++;
        digits++;
    }
    if (!digits)
        return (0);
    *value = number;
    return (1);
}

/* Üç RGB değerini virgül ve boşluk kurallarına göre ayrıştırır. */
static int parse_rgb(char *str, int *rgb)
{
    int i;

    i = 0;
    while (i < 3)
    {
        if (!parse_number(&str, &rgb[i]))
            return (0);
        str = ft_skip_spaces(str);
        if (i < 2 && *str++ != ',')
            return (0);
        i++;
    }
    str = ft_skip_spaces(str);
    return (*str == '\0' || *str == '\r');
}

/* Tek bir color tanımını kontrol eder ve game yapısına kaydeder. */
int extract_color(t_game *game, char *line, int *seen)
{
    int id;
    int rgb[3];

    id = get_identifier(line);
    if ((id != 4 && id != 5) || seen[id])
        return (0);
    line = ft_skip_spaces(line) + 1;
    if (!parse_rgb(line, rgb))
        return (0);
    set_color(game, id, rgb);
    seen[id] = 1;
    return (1);
}
