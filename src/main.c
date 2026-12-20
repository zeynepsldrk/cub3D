#include "cub3d.h"

int main(int ac, char **arg)
{
    t_game game;
    
    if (parse_checker(ac, arg[1], game))
        return (1);
    //buraya geldiğinde parse işlemleri bitmiş olacak ve game struct'ı dolu olacak parse içinde hata durumları da kontrol edilmiş olacaktır
    //oyunu başlatma işlemleri MinilibX-raycasting-oyuncu hareketleri başlatılacaktır
    //freele
    return (0);
}