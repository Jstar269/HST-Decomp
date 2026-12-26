/* The option menu of a game with others as its per-frame update uses it: seven rows of options, of which the first is the
   number of players, the host's rules and the courts; hst/option_menu.h has the view of the function that enters its
   states. C++ only. */
#ifndef HST_ROOM_OPTION_MENU_H
#define HST_ROOM_OPTION_MENU_H

#include "hst/adhoc_room.h"

/* A sprite of the menu. */
struct OptionSprite {
    unsigned color;                 /* 0x00 */
    short x;                        /* 0x04 */
    short y;                        /* 0x06 */
    short offsetX;                  /* 0x08 distance it was moved */
    short offsetY;                  /* 0x0a */
    char pad0c[0x24 - 0xc];
    int firstFrame;                 /* 0x24 */
    int lastFrame;                  /* 0x28 */

    void SetFrame(int frame) { firstFrame = frame; lastFrame = frame; }
    void MoveTo(short to)
    {
        short from = x;
        short step = to - from;
        x = to;
        offsetX += (short)step;
    }
};

struct OptionText {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void SetTint(unsigned tint); /* +0x18 */
    char pad04[0xf8 - 4];
    const char *text;               /* 0xf8 */
    char padfc[0x138 - 0xfc];
    int align;                      /* 0x138 */
};

struct OptionCursor {
    char pad00[0xdc];
    int item;                       /* 0xdc */
    char pade0[0xe8 - 0xe0];
    unsigned char decided;          /* 0xe8 */
    char pade9;
    unsigned char moved;            /* 0xea */
};

enum { FLAG_SET_BITS = 32 };

struct FlagSet {
    unsigned bits;

    unsigned count() const
    {
        unsigned x = bits;
        x = x - ((x >> 1) & 0x55555555);
        x = (x & 0x33333333) + ((x >> 2) & 0x33333333);
        x = (x + (x >> 4)) & 0x0f0f0f0f;
        x = x + (x >> 8);
        return (x + (x >> 16)) & 0xff;
    }
    bool test(unsigned pos) const;
    void flip(unsigned pos);
    void reset(unsigned pos);
};

/* The courts that can be chosen and the marks that show them. */
struct CourtRow {
    FlagSet chosen;                 /* 0x00 */
    char pad04[0x18 - 4];
    int count;                      /* 0x18 */
    int court[(0x6c - 0x1c) / 4];   /* 0x1c */
};

/* The judges and the marks of the one on show. */
struct JudgeRow {
    char pad00[0x34];
    unsigned char fixed;            /* 0x34 */
    char pad35[3];
    int count;                      /* 0x38 */
    int judge[(0x8c - 0x3c) / 4];   /* 0x3c */
};

enum RowKind { ROW_JUDGES = 2, ROW_COURTS = 6 };

struct OptionRow {
    OptionSprite *line;             /* 0x00 */
    OptionSprite *left;             /* 0x04 */
    OptionSprite *right;            /* 0x08 */
    OptionSprite *frame;            /* 0x0c */
    OptionText *text;               /* 0x10 */
    int kind;                       /* 0x14 */
    int value;                      /* 0x18 */
    JudgeRow *judges;               /* 0x1c */
    CourtRow *courts;               /* 0x20 */
};

enum {
    OPTION_PLAYERS, OPTION_TEAMS, OPTION_JUDGE, OPTION_3, OPTION_4, OPTION_5, OPTION_COURT, OPTION_COUNT,
    ROWS_SHOWN = OPTION_COUNT - 1, ICONS = 4
};

struct RoomOptionMenu {
    void *vtable;
    char pad004[0x55 - 4];
    unsigned char finished;         /* 0x055 */
    char pad056[2];
    OptionCursor *cursor;           /* 0x058 */
    RoomInfo *info;                 /* 0x05c the room that is made or entered */
    char pad060[4];
    unsigned char joined;           /* 0x064 the room belongs to another player */
    unsigned char canChoose;        /* 0x065 who may choose the court all the same */
    char pad066[2];
    int frames;                     /* 0x068 */
    char pad06c[0x7c - 0x6c];
    OptionSprite *courtKey[2];      /* 0x07c */
    unsigned courtColor;            /* 0x084 */
    OptionSprite *courtArrow[2];    /* 0x088 */
    OptionSprite *icon[ICONS];      /* 0x090 */
    short iconX[ICONS];             /* 0x0a0 */
    int iconFrame;                  /* 0x0a8 */
    char pad0ac[0xc4 - 0xac];
    OptionText *name;               /* 0x0c4 */
    OptionRow row[OPTION_COUNT];    /* 0x0c8 */
    int &Value(int option) { return row[option].value; }
    OptionRow &Row(int option) { return row[option]; }
    JudgeRow judges;                /* 0x1c4 */
    CourtRow courts;                /* 0x250 */
    OptionSprite *courtMark;        /* 0x2bc */
    OptionSprite *title;            /* 0x2c0 */
    int titleFrame;                 /* 0x2c4 */
    RoomRules shownRules;           /* 0x2c8 */
};

#endif
