/* What the consoles of an ad-hoc match tell each other: a player, and the record of one console with its own player and the two rivals.
   The members are defined in the sources, because the functions they call have another address in each module. */
#ifndef HST_ROOM_RECORD_H
#define HST_ROOM_RECORD_H

enum { PEER_COUNT = 4 };

struct Str6 { char c[6]; };
struct Str16 { char c[16]; };
struct Str32 { char c[32]; };
struct Float2 { float v[2]; };
struct Float4 { float v[4]; };
struct Int4 { int v[4]; };
struct RoomWords { int w[43]; };

/* A player as the consoles tell it to each other (0x120 bytes); the first 200 bytes are the character. */
struct Player {
    char chara[0xc8];      /* 0x00 */
    unsigned char unkc8;   /* 0xc8 */
    unsigned char unkc9;
    unsigned char unkca;
    unsigned char team;    /* 0xcb */
    Str32 name;            /* 0xcc */
    unsigned char unkec;   /* 0xec */
    unsigned char unked;
    unsigned char unkee;
    unsigned char unkef;
    unsigned char unkf0;
    int unkf4;             /* 0xf4 seat */
    int id;                /* 0xf8 */
    float unkfc;           /* 0xfc */
    unsigned char unk100;  /* 0x100 */
    unsigned char unk101;
    int unk104;            /* 0x104 */
    Str16 unk108;          /* 0x108 */
    Float2 unk118;         /* 0x118 */
    Player();
    ~Player();
};

struct RoomInfo {
    RoomWords words;       /* 0x00 */
    RoomInfo();
};

/* What one console told the others (0x458 bytes). */
struct Record {
    Int4 ids;              /* 0x000 */
    int unk10;             /* 0x010 */
    unsigned char unk14;   /* 0x014 */
    Float4 unk18;          /* 0x018 */
    Float4 unk28;          /* 0x028 */
    Float2 unk38;          /* 0x038 */
    Player player;         /* 0x040 */
    Player rival;          /* 0x160 */
    Player rival2;         /* 0x280 */
    Str6 address;          /* 0x3a0 */
    RoomInfo info;         /* 0x3a8 */
    char pad454[4];
    Record();
    void Take(const Record &o);
};

#endif
