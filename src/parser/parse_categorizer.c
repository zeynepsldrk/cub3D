#include "cub3d.h"

void extract_map(t_game *game, t_map *temp_map)
{

}

int map_checker(t_map *temp_map)
{

}

int extract_texture(t_game *game)
{

}

int extract_color(t_game *game)
{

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
