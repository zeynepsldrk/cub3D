#ifndef CUB3D_H
#define CUB3D_H

#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <stddef.h>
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

int		is_valid(int ac, char *arg);
char	**copy_file(int fd);
int		is_parser_issue(char *arg, t_game *game);
int		parse_checker(int ac, char **arg, t_game *game);

int		extract_map(t_game *game);
int		map_checker(t_game *game);
int		categorize_parser_checker(t_game *game);

int		is_map_line(char *line);
int		is_map_in_the_end(t_game *game);

int		extract_texture(t_game *game);
int		extract_color(t_game *game);
int		parser_error(t_game *game);

void	set_player(t_game *game, int x, int y, char direction);
int		is_inside_map(t_map *map, int x, int y);
int		check_neighbors(t_map *map, int x, int y);
int		map_is_closed(t_map *map);
int		check_map_content(t_game *game, t_map *map, int players);

void	copy_map(char **file, int start, t_map *map);
int		allocate_map(t_map *map);
void	map_dimensions(char **file, int start, t_map *map);
int		find_map_start(char **file);

void	array_free(char **array);
void	free_map(t_map *map);

int		ft_is_empty_line(char *line);
int		ft_is_map_start(char *line);
int		ft_is_player_char(char c);
int		ft_is_valid_map_char(char c);
int		ft_line_length(char *line);
char	**ft_split(char const *s, char c);
int ft_strchr(char *str);
int		ft_isspace(char *line);
char	*ft_strdup(const char *s);
char *ft_strjoin(char *s1, char *s2);
size_t	ft_strlcpy(char *dest, const char *src, size_t size);
size_t	ft_strlen(const char *s);
int	ft_strncmp(const char *s1, const char *s2, size_t n);
char *get_next_line(int fd);

#endif