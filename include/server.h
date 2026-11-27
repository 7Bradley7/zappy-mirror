/*
** EPITECH PROJECT, 2024
** Zappy
** File description:
** server
*/

#ifndef SERVER_H_
    #define SERVER_H_
    #include "zappy.h"
    #include "header.h"
    #include "map.h"
    #include <signal.h>

    #define MAX_FDS 1000
    #define TIME_UNIT_LIFE 126
    #define LEVEL_WIN 8

typedef enum {
    ALIVE,
    DEAD
} status;

typedef enum {
    NORTH = 0,
    EAST = 1,
    SOUTH = 2,
    WEST = 3,
} orientation;

typedef struct coordinate_s {
    int x;
    int y;
} coordinate_t;

typedef struct queue_s {
    char **cmd;
    bool is_launch;
    struct timespec start_time_queue;
    struct timespec current_time_queue;

    struct queue_s *next;
} queue_t;

typedef struct player_s {
    int fd;
    int id;
    char *team;
    int level;
    bool is_connected;
    int fd_gui;
    bool is_gui;

    status status;
    queue_t *queue;
    coordinate_t coord;
    resources_t inventory;
    orientation orientation;
    struct timespec start_time;
    struct timespec current_time;
    struct timespec start_time_queue;
    struct timespec current_time_queue;
    struct player_s *next;
} player_t;

typedef struct teams_s {
    int nbr_player_connected;
    int nbr_slot_avalaible;
    int max_player;
    char *name;
    struct teams_s *next;
} teams_t;

typedef struct time_game_s {
    struct timespec start_time;
    struct timespec current_time;
    struct timespec timeout;

    struct timespec eat_countdown;
    struct timespec incantation_start_time;
    struct timespec fork_start_time;
    // double command_wait_time;
} time_game_t;

typedef struct game_s {
    map_infos_t *mp;
    player_t *player;
    teams_t *teams;
    time_game_t *time;

    bool is_won;
    int port;
    int max_clients;
    int freq;
    int fd_gui;
} game_t;

typedef struct server_s {
    fd_set rfds;
    fd_set wfds;
    int max_fd;
    int socket_desc;
    struct sockaddr_in serv_addr;
    int used_fds[MAX_FDS];
} server_t;

/**
 * @brief Server function references 
 */
int run_server(char **params);
void map_setup(game_t *game);
void display_array_map(map_t **map, int x, int y);
void handle_events(server_t *info, game_t **game);
void handle_clients(server_t *info, game_t *game);
void handle_commands(server_t *info, game_t *game);
void handle_time(game_t **game);
void connect_nbr(char **args, int *client_fd, game_t *game);
void handling_commands_execution(game_t *game, char **args);
void dequeue(queue_t **queue);
void handle_win_loose(server_t *info, game_t *game);
void update_team_infos(char *name, teams_t *teams);

/**
 * @brief Map linked list setup references
 */
map_t *map_list(size_t x, size_t y);
void display_map(map_t *map);
void free_user_list(map_t **map);

/**
 * @brief Lib function references
 */
int count_elements_array(char **arr);
char **str_tok_word_array(char *str_not_parsed, const char *delim);
char **extract_names(int argc, char **argv, int *name_count);
void display_array(char **arr);
int count_elements_array(char **arr);
void distribute_resources(map_t **map, map_infos_t *mp);


player_t *player_list(player_t **player, teams_t **teams, int fd, coordinate_t coor);
queue_t *queue_list(queue_t **queue, char **args);
void team_init(game_t *game, char **params);
int count_int(int nb);
char *convert_int(int nb);
int check_params(char **params, game_t *game);
int count_players(game_t *game);
void team_init_default(game_t *game, char **params);

/**
 * @brief Map linked list setup references
 */
map_t *map_list(size_t x, size_t y);
void display_map(map_t *map);
void free_user_list(map_t **map);
char **extract_names(int argc, char **argv, int *name_count);
/**
 * @brief server to gui commands
 */
char *command_msz(game_t *game);
char *command_ppo(game_t *game, int client_fd);
char *command_bct(game_t *game);
char *command_tna(game_t *game);
char *command_pnw(game_t *game, int client_fd);
char *command_pbc(game_t *game, int client_fd, char *message);
char *command_seg(char *winner_team, game_t *game);
char *command_plv(game_t *game, int client_fd);
void process_command(int *client_fd, char **command, game_t *game);
char *command_pin(game_t *game, int client_fd);
char *command_pic(game_t *game, int *client_fd, int *list_id, int nb_id);
char *command_pex(game_t *game, int client_fd);
char *command_pfk(game_t *game, int client_fd);
char *command_pdr(game_t *game, int client_fd, int res_to_drop);
char *command_enw(game_t *game, int client_fd);
char *command_ebo(game_t *game);
char *command_bct_tile(int *client_fd, game_t *game, int x, int y);
char *command_pdi(game_t *game, int client_fd);
#endif /* !SERVER_H_ */
