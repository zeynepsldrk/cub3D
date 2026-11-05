#include "cub3d.h"

int main(int ac, char **arg)
{
    t_game game;
    
    if (parse_checker(ac, arg[1], game))
        return (1);
    //buraya geldiğinde argüman kontrolü ve harita kontrolü bitmiş olacaktır.
    insert_map(*game); //kontrolden geçmiş harita ve ayarların structa yerleştirmeyi yapan fonksiyon başlatılacaktır. 
    //oyunu başlatma işlemleri MinilibX-raycasting-oyuncu hareketleri başlatılacaktır
    //freele
    return (0);
}