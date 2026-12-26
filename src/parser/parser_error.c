#include "cub3d.h"

/* Parser hatasında map ve dosya belleğini serbest bırakır. */
static int parser_error(t_game *game)
{
    free_map(&game->map);
    array_free(game->file);
    game->file = NULL;
    return (1);
}