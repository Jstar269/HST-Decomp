#ifndef HST_LOBBY_STEP_H
#define HST_LOBBY_STEP_H

/* Lobby and menu state objects used by the per-update lobby step (0x001c3280, 0x001c6354). */

struct LobbyLabelNode {
    char pad0[8];
    char *text;
};

struct LobbyLabelCount {
    char pad0[8];
    int count;
};

struct LobbyLabelList {
    char pad0[0x60];
    LobbyLabelNode *node;
    int size;
};

/* Result of FUN_0018c9f4. */
struct LobbyLabelSet {
    char pad0[4];
    int hasEntry;
    LobbyLabelCount *head;
    LobbyLabelList *list;
};

/* Button panel behind the global at DAT_003415ac. */
struct LobbyPanel {
    char pad0[0x58];
    int **buttons;
};

struct LobbyStepState {
    char pad0[8];
    int active;
    char padC[0x18 - 0xc];
    int screen;
    char pad1c[0xe8 - 0x1c];
    int mode;
    int wait;
    unsigned char hasBack;
    unsigned char confirmed;
};

struct LobbyGame {
    char pad0[0x1320];
    char sub[1];
};

struct LobbySys {
    char pad0[0xab4c];
    unsigned char flag;
};

#endif
