/* Option screen with rows of values (the row cursor, each row's list of choices and the chosen index). Field names are a
   guess from the sources that use them. */
#ifndef HST_OPTION_ROWS_H
#define HST_OPTION_ROWS_H

enum { OPTION_ROWS = 13, OPTION_ROWS_SHOWN = 5, OPTION_LINES = 6 };

/* Items of the layout: six of each kind, one for each line, then the arrows of the list. */
enum {
    OPTION_ITEM_PLAIN = 1,
    OPTION_ITEM_CHOSEN = 7,
    OPTION_ITEM_LEFT = 13,
    OPTION_ITEM_RIGHT = 19,
    OPTION_ITEM_LOCK = 25,
    OPTION_ITEM_BASE = 31,
    OPTION_ITEM_FRAME = 37,
    OPTION_ITEM_BASE2 = 43,
    OPTION_ITEM_MARK = 49,
    OPTION_ITEM_UP = 67,
    OPTION_ITEM_DOWN = 68
};

struct ChoiceTag {};

struct ChoiceList {
    int *data;
    unsigned size;
    unsigned cap;
};

struct HelpLine;
struct OptionList;
struct SaveObj;
struct OptionText;
struct PaneItem;

struct RowValues {
    int v[(0x280 - 0x244) / 4];
    int &operator[](int row) { return v[row]; }
};

struct OptionRows {
    char pad000[0x54];
    unsigned char shortList;            /* 0x054 only the rows of the short table */
    char pad055[0xa0 - 0x55];
    unsigned char numberArrows;         /* 0x0a0 arrows beside the number row */
    char pad0a1[0xc8 - 0xa1];
    PaneItem *item[70];                 /* 0x0c8 items of the layout (OPTION_ITEM_...) */
    OptionText *text[2 * OPTION_LINES]; /* 0x1e0 texts of the lines, then the smaller texts below them */
    OptionList *list;                   /* 0x210 */
    HelpLine *help;                     /* 0x214 */
    char pad218[0x21c - 0x218];
    SaveObj *save;                      /* 0x21c */
    char pad220[4];
    int shown;                          /* 0x224 cursor's place on the screen */
    int cursor;                         /* 0x228 */
    int repeat[6];                      /* 0x22c up, down, left, right, L, R */
    RowValues value;                    /* 0x244 chosen index of each row */
    unsigned char enabled[OPTION_ROWS]; /* 0x280 */
    char pad28d[0x290 - 0x28d];
    ChoiceList names[OPTION_ROWS];      /* 0x290 */
    char pad32c[0x344 - 0x32c];
    ChoiceList choices[OPTION_ROWS];    /* 0x344 */
    char pad3e0[0x3f8 - 0x3e0];
    int top;                            /* 0x3f8 first row on the screen */
    int scrollTime;                     /* 0x3fc frames, for the swing of the arrows */
    int choiceTime;                     /* 0x400 */
    int upY;                            /* 0x404 places of the arrows in the layout */
    int downY;                          /* 0x408 */
    int leftX;                          /* 0x40c */
    int rightX;                         /* 0x410 */
};

#endif
