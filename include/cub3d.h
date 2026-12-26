#ifndef CUB3D_H
#define CUB3D_H

#include <unistd.h>

typedef struct s_map
{
    char **map;
    int map_width;
    int map_height;
}t_map;

typedef struct s_color
{
    int floor[3];
    int ceiling[3];
}t_color;

typedef struct s_player
{
    float coordinates[2];
    char direction;
    
}t_player;

typedef struct s_file
{
    char *no_texture;
    char *so_texture;
    char *we_texture;
    char *ea_texture;
}t_file;

typedef struct s_game
{
    t_map map;
    t_player player;
    t_file texture_file;
    t_color color;
    char **file;
}t_game;

#endif