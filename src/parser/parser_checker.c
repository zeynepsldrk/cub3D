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
    if (ft_substr(arg, (ft_strlen(arg) - 4), 4) == ".cub")
        return (0);
    else
    {
        write(2, "Error: Invalid file input.\n", 27);
        return (1);
    }
}

//Harita dosyasının  içeriği kontrol edilmeden içindekileri geçici map'e kopyalayan fonksiyon
char **copy_file(int fd, char *line)
{
    char **temp;

    while ((line = get_next_line(fd)))
    {
        temp = ft_split(line, '\n');
        free(line);
    }
    return (temp);
}

//.cub dosyasının içeriğini ayırarak kontrol eden fonksiyon
int categorize_parser_checker(t_game *game)
{
    //hata olursa game içindeki file'i freele ve 1 döndür
    //array_free(game->file);
    t_map temp_map;

    extract_map(game, &temp_map);
    if(!map_checker(&temp_map))
    {
        array_free(game->file);
        return (0);
    }
    if(!extract_texture(game))
    {
        array_free(game->file);
        return (1);
    }
    if(!extract_color(game))
    {
        array_free(game->file);
        return (1);
    }
    //buraya geldiğinde harita, texture ve color kontrolü bitmiş olacak
    //file free edilebilir
    //extract edilirken kontrol edilip game içine yerleştirilecek
    array_free(game->file);
    return (0);
}

int is_parser_issue(char *arg, t_game *game)
{
    int     fd;
    char    *line;

    fd = open(arg, O_RDONLY);
    if (fd < 0)
    {
        perror("Error: File cant open.");
        return (1);
    }
    *game->file = copy_file(fd, line);
    if(!categorize_parser_checker(game))
    {
        close(fd);
        return (1);
    }
    close(fd);
    return (0);
}

int parse_checker(int ac, char **arg, t_game game)
{
    if (is_valid(ac, arg[1]))
        return (1);
    if (is_parser_issue(arg[1], &game))
        return (1);
    return (0);
}

