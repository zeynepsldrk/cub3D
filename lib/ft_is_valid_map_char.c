#include "cub3d.h"

int ft_is_valid_map_char(char c)
{
    return (c == '0' || c == '1' || c == 'N'
        || c == 'S' || c == 'E' || c == 'W');
}
