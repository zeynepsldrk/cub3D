#include "cub3d.h"

/* Satırın başındaki boşluk ve tab karakterlerini geçer. */
char *ft_skip_spaces(char *str)
{
    while (*str == ' ' || *str == '\t')
        str++;
    return (str);
}

