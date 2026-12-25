/* Option screen with rows of values (the row cursor, each row's list of choices and the chosen index). Field names are a
   guess from the sources that use them. */
#ifndef HST_OPTION_ROWS_H
#define HST_OPTION_ROWS_H

enum { OPTION_ROWS = 13, OPTION_ROWS_SHOWN = 5 };

struct ChoiceTag {};

struct ChoiceList {
    int *data;
    unsigned size;
    unsigned cap;
};

struct HelpLine;

struct RowValues {
    int v[(0x280 - 0x244) / 4];
    int &operator[](int row) { return v[row]; }
};

struct OptionRows {
    char pad000[0x54];
    unsigned char shortList;            /* 0x054 only the rows of the short table */
    char pad055[0x214 - 0x55];
    HelpLine *help;                     /* 0x214 */
    char pad218[0x224 - 0x218];
    int shown;                          /* 0x224 cursor's place on the screen */
    int cursor;                         /* 0x228 */
    int repeat[6];                      /* 0x22c up, down, left, right, L, R */
    RowValues value;                    /* 0x244 chosen index of each row */
    unsigned char enabled[OPTION_ROWS]; /* 0x280 */
    char pad28d[0x344 - 0x28d];
    ChoiceList choices[OPTION_ROWS];    /* 0x344 */
    char pad3e0[0x3f8 - 0x3e0];
    int top;                            /* 0x3f8 first row on the screen */
};

#endif
