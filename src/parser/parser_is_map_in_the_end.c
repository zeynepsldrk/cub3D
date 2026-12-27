#include "cub3d.h"

int is_map_line(char *line)
{
    int i;

    i = 0;
    while(line[i])
    {
        if(ft_is_valid_map_char(line[i]))
            return (1);
        i++;
    }
    return (0);
}

//map dosyanın sonunda mı
int is_map_in_the_end(t_game *game)
{
    /*file N W E S " " F C ile başlamıyorsa ve 1 ile başlıyorsa maptir 
    map içindeysek N W E S ile karşılaşırsak da sonrasında 1 veya 0 dışında bir şey varsa hata ayrıca daha önce N W E S geçtiyse yine hata
    map içindeysek 1 veya 0 dan başka bir şey varsa hata
    bunun dışında problem yok demektir*/

    int map_started;
    int i;

    i = 0;
    map_started = 0;
    if (game->file == NULL)
        return (0);
    while (game->file[i])
    {
        if (ft_is_empty_line(game->file[i]) || ft_isspace(game->file[i]))
            i++;
        if (map_started == 0 && ft_is_map_start(game->file[i]))
            map_started = 1;
        else if (map_started == 1 && !is_map_line(game->file[i]))
            return (0);
        i++;
    }
    if (map_started == 0)
        return (0);
    return (1);
}