/* Prize display screen object and the row records it clears. */
#ifndef HST_PRIZE_DISPLAY_H
#define HST_PRIZE_DISPLAY_H

enum { PRIZE_PANE_COUNT = 2, PRIZE_ROW_COUNT = 16 };

struct Widget;
struct Choice;

typedef struct PrizePane {
    char pad[0x60];
    float x; /* 0x60 */
    float y; /* 0x64 */
    char pad68[0x78 - 0x68];
    float scale; /* 0x78 */
} PrizePane;

/* Coloured rectangle. */
typedef struct PrizeFrame {
    unsigned color; /* 0x0 */
    short x0; /* 0x4 */
    short y0; /* 0x6 */
    short x1; /* 0x8 */
    short y1; /* 0xa */
} PrizeFrame;

/* One entry of a row table; entries are 0x30 bytes apart. */
typedef struct PrizeRow {
    char pad[0x20];
    unsigned char shown; /* 0x20 */
    char pad21[0x30 - 0x21];
} PrizeRow;

typedef struct PrizeDisplay {
    const void *vptr; /* 0x0 */
    char pad4[0x54 - 4];
    int unk54; /* 0x54 */
    unsigned char done; /* 0x58 */
    char pad59[0x60 - 0x59];
    int state; /* 0x60 */
    int unk64; /* 0x64 */
    PrizePane *panes[PRIZE_PANE_COUNT]; /* 0x68 */
    PrizeFrame *area1; /* 0x70 where the sprites of the first table appear */
    char pad74[0x7c - 0x74];
    PrizeFrame *flash; /* 0x7c */
    PrizeFrame *area2; /* 0x80 */
    char pad84[0x9c - 0x84];
    struct Widget *info_widget; /* 0x9c */
    void *board; /* 0xa0 */
    struct Choice *choice; /* 0xa4 */
    int selected; /* 0xa8 */
    int scroll; /* 0xac */
    unsigned char active; /* 0xb0 */
    unsigned char has_choice; /* 0xb1 */
    unsigned char alt_layout; /* 0xb2 */
    char padb3;
    float base_x; /* 0xb4 */
    float base_y; /* 0xb8 */
    float flash_x0; /* 0xbc */
    float flash_x1; /* 0xc0 */
    float flash_y0; /* 0xc4 */
    float flash_y1; /* 0xc8 */
} PrizeDisplay;

#endif
