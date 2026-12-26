#include "cub3d.h"

int is_map_line(char *line)
{
    int i;

    i = 0;
    while(line[i])
    {
        if(line[i] != '0' || line[i] != '1' || line[i] != ' ')
            return (0);
        if((line[i] != 'N' || line[i] != 'W' || line[i] != 'E' || line[i] != 'S') && (if(line[i + 1] != '0' || line[i + 1] != '1' || line[i + 1] != ' ')))
            return (0);
        i++;
    }
    return (1);
}

int is_empty_line(char *line)
{
    int i;

    i = 0;
    while(line[i])
    {
        if(line[i] != ' ')
            return (0);
        i++;
    }
    return (1);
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
        if (is_empty_line(game->file[i]))
            i++;
        if (map_started == 0 && is_map_line(game->file[i]))
            map_started = 1;
        else if (map_started == 1 && !is_map_line(game->file[i]))
            return (0);
        i++;
    }
    if (map_started == 0)
        return (0);
    return (1);
}