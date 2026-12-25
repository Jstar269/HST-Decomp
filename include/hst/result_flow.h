/* Two-page result screen flow: its state object and the pad, fader and owner objects that it reads (C++). */
#ifndef HST_RESULT_FLOW_H
#define HST_RESULT_FLOW_H

/* Pad state; a two-bit field is 0 while its button is newly pressed. */
struct Pad {
    char pad00[0x89];
    signed char : 2;
    signed char next : 2;   /* 0x89 bits 2-3 */
    signed char : 2;
    signed char prev : 2;   /* 0x89 bits 6-7 */
    char pad8a;
    signed char toggle : 2; /* 0x8b bits 0-1 */
    signed char decide : 2; /* 0x8b bits 2-3 */
};

struct Fader {
    char pad00[0xc];
    float remaining; /* 0x0c */
};

struct Owner {
    char pad00[0x90];
    void *table; /* 0x90 csv reader */
};

struct GameState {
    char pad00[0x1414];
    unsigned char flagA; /* 0x1414 */
    unsigned char flagB; /* 0x1415 */
};

enum { STEP_FADE_IN, STEP_PAGE_ONE, STEP_PAGE_TWO, STEP_SLIDE_NEXT, STEP_SLIDE_PREV, STEP_FADE_OUT };
enum { SE_MOVE = 1, SE_DECIDE = 3, SE_TOGGLE = 6 };
enum { ACTION_RESET = 20 };

#define FADE_WHITE 65535.0f
#define SLIDE_WIDTH 480.0f
#define DEG_TO_RAD 0.017453292f

struct ResultFlow {
    char pad00[0x40];
    int action;              /* 0x40 */
    int entered;             /* 0x44 */
    char pad48[0x510 - 0x48];
    void *screen;            /* 0x510 */
    char pad514[0x584 - 0x514];
    Owner *owner;            /* 0x584 */
    char pad588[0x58c - 0x588];
    unsigned char inputOff;  /* 0x58c */
    char pad58d[0x5a2 - 0x58d];
    unsigned char slowFade;  /* 0x5a2 */
    char pad5a3[0x5c0 - 0x5a3];
    int view;                /* 0x5c0 1 or 2 */
    int step;                /* 0x5c4 STEP_* */
    float shift;             /* 0x5c8 */
    int timer;               /* 0x5cc */
};

#endif
