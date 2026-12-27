#include "cub3d.h"

//argüman sayısı ve dosya uzantısı kontrolü yapan fonksiyon
int is_valid(int ac, char *arg)
{
    if (ac != 2)
    {
        write(2, "Error: Wrong argument count.\n", 30);
        return (1);
    }
    if (ft_strlen(arg) < 4)
    {
        write(2, "Error: Invalid file input.\n", 27);
        return (1);
    }
    if (ft_strncmp(arg + ft_strlen(arg) - 4, ".cub", 4) == 0)
        return (0);
    else
    {
        write(2, "Error: Invalid file input.\n", 27);
        return (1);
    }
}

//Harita dosyasının  içeriği kontrol edilmeden içindekileri geçici map'e kopyalayan fonksiyon
char **copy_file(int fd)
{
    char **temp;
    char *line;
    int i;

    i = 0;
    line = get_next_line(fd);
    while (line)
    {
        temp = ft_split(line, '\n');
        free(line);
        i++;
        line = get_next_line(fd);
    }
    return (temp);
}

int is_parser_issue(char *arg, t_game *game)
{
    int     fd;

    fd = open(arg, O_RDONLY);
    if (fd < 0)
    {
        perror("Error: File cant open.");
        return (1);
    }
    game->file = copy_file(fd);
    if(!is_map_in_the_end(game))
    {
        array_free(game->file);
        return (1);
    }
    if(!categorize_parser_checker(game))
    {
        close(fd);
        return (1);
    }
    close(fd);
    return (0);
}

int parse_checker(int ac, char **arg, t_game *game)
{
    if (is_valid(ac, arg[1]))
        return (1);
    if (is_parser_issue(arg[1], game))
        return (1);
    return (0);
}
