#include<unistd.h>
#include<stdio.h>
#include<stdint.h>

//Type 1
    //NARRATION MARKER
struct client_message{
    uint16_t mesg_len;
    char rec_name[32];
    char send_name[30];
    char name_end[2];
    char *mesg;
} __attribute__((packed));

struct narration_message{
    uint8_t type;
    uint16_t mesg_len;
    char rec_name[32];
    char send_name[30];
    char narr_mark[2];
    char *mesg;
} __attribute__((packed));

//Type 2 => action, sent by client {type, room} [CHANGEROOM]
//Type 3 => action, sent by client [FIGHT]
//Type 4 => action, sent by client {type, target}[PVPFIGHT]
//Type 5 => action, sent by client {type, target} [LOOT]
//Type 6 => action, sent by client [START]
//Type 8 => confirmation, sent by server {type, type_accepted} [ACCEPT]
struct accept{
    uint8_t type;
    uint8_t accept_type;
} __attribute__((packed));

//Type 12 => action, sent by client [LEAVE]

//Type 7 => [ERROR]
struct error{
    uint8_t type;
    uint8_t code;
    uint16_t mesg_len;
    const char *mesg;
} __attribute__((packed));

//Type 10 => [CHARACTER]
struct client_character {
    char name[32];
    uint8_t flags;
    uint16_t attack;
    uint16_t defense;
    uint16_t regen;
    uint16_t health;
    uint16_t gold;
    uint16_t curr_room;
    uint16_t desc_len;
    char* desc;
} __attribute__((packed));

struct client_player{
    char name[32];
    uint16_t curr_room;
    int fd;
};

struct server_character {
    uint8_t type;
    char name[32];
    uint8_t flags;
    uint16_t attack;
    uint16_t defense;
    uint16_t regen;
    uint16_t health;
    uint16_t gold;
    uint16_t curr_room;
    uint16_t desc_len;
    const char* desc;
    
} __attribute__((packed));

    //bit mask for character flags
enum FlagMask {
    ALIVE       = 1 << 7,
    JOIN_BATTLE = 1 << 6,
    MONSTER     = 1 << 5,
    STARTED     = 1 << 4,
    READY       = 1 << 3
};

//Type 9 => [ROOM]
struct room{
    uint8_t type;
    uint16_t room_num;
    char room_name[32];
    uint16_t desc_len;
    const char *desc;

    uint16_t num_connect;
    const struct connection *connections;
    struct server_character en;

} __attribute__((packed));

//Type 11
struct game {
    uint8_t type;
	uint16_t init_pts;
    uint16_t stat_lim;
    uint16_t desc_len;
	const char *desc;
} __attribute__((packed));

//Type 13 => [CONNECTION]
struct connection{
    uint8_t type;
    uint16_t room_num;
    char room_name[32];
    uint16_t desc_len;
    const char *desc;

} __attribute__((packed));

//Type 14 => [VERSION]
struct version{
    uint8_t type;
    uint8_t major;
    uint8_t minor;
    uint16_t ext_len;
} __attribute__((packed));