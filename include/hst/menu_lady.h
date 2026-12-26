/* The main menu's character and what she shows: her lines, her balloon, the lobby pane and the letter (C++ only). The
   source defines the empty log call FUN_002a0b30 before it includes this file. */
#ifndef HST_MENU_LADY_H
#define HST_MENU_LADY_H

#include "hst/letter_ui.h"

extern "C" const char DAT_002cc1c4[];   /* "stamp_id = %d\n" */

/* One line the character can say. */
struct TalkRow {
    const char *text;
    int face;
    int motion;
    int kind;               /* 0xc 0..3: none, I, S, E */
};

/* The groups of lines. */
struct TalkTable {
    int rowCount;
    TalkRow *rows;
    int groupCount;
    int first[64];          /* 0x0c first row of each group */
    int Count(int group) const;
    TalkRow *Row(int group, int index);
    int Kind(int group, int index) const;
};

inline int TalkTable::Count(int group) const
{
    return first[group + 1] - first[group];
}

inline TalkRow *TalkTable::Row(int group, int index)
{
    group = first[group];           /* now the first row of the group */
    index += group;
    return &rows[index];
}

/* Speech balloon. */
struct Balloon {
    virtual void v0();
    virtual void v1();
    virtual void Update();
    char pad004[0x54 - 4];
    int state;              /* 0x054 0 and 4: closed */
    char pad058[0x17c - 0x58];
    int openFrames;         /* 0x17c */
    bool IsOpen() const { return state != 0 && state != 4; }
};

struct FadePart {
    char pad00[0x78];
    float level;            /* 0x78 */
};

struct LobbyPane {
    virtual void v0();
    virtual void v1();
    virtual void Update();
    char pad04[0x64 - 4];
    int motion;             /* 0x64 negative when it stands still */
    FadePart *fade;         /* 0x68 */
    bool IsDone() const { return motion < 0 || fade->level <= 0.0f; }
};

struct LobbyModels {
    virtual void v0();
    virtual void v1();
    virtual void Update();
    char pad04[0x5c - 4];
    int motion;             /* 0x5c */
    FadePart *fade;         /* 0x60 */
    bool IsDone() const { return motion < 0 || fade->level <= 0.0f; }
};

struct LobbyView {
    LobbyPane *pane;
    LobbyModels *models;
    int shown;              /* 0x8 which of the two plays */
    bool Advance();
};

/* Model of the letter screen: its third virtual takes the picture it shows. */
struct LetterModel {
    virtual void v0();
    virtual void v1();
    virtual void SetPicture(int);
};

enum { LADY_IDLE, LADY_TALK, LADY_VIEW, LADY_VOICE, LADY_TALK_END, LADY_LETTER };

enum { MOTION_STAND = 0, MOTION_WAIT = 10, MOTION_LOOK = 11, MOTION_LOOK_BACK = 12, MOTION_SPECIAL = 14 };

/* Animated character of the main menu. */
struct MenuLady {
    char pad000[0x124];
    int playing;            /* 0x124 */
    char pad128[0x1b0 - 0x128];
    int state;              /* 0x1b0 LADY_ */
    int frame;              /* 0x1b4 frames in this state */
    int group;              /* 0x1b8 lines she says */
    int nextGroup;
    int prevGroup;
    int line;               /* 0x1c4 */
    Balloon *balloon;       /* 0x1c8 */
    TalkTable *talk;        /* 0x1cc */
    LetterUi *letter;       /* 0x1d0 */
    LobbyView *view;        /* 0x1d4 */
    int blinkWait;          /* 0x1d8 */
    int face;               /* 0x1dc */
    int motion;             /* 0x1e0 */
    unsigned char busy;     /* 0x1e4 */
    unsigned char blinking; /* 0x1e5 */
    char pad1e6[2];
    int event;              /* 0x1e8 */
    int voiceSlot;          /* 0x1ec */
    int idleWait;           /* 0x1f0 */
    int idleMotion;         /* 0x1f4 */
    int voiceFrame;         /* 0x1f8 */
    unsigned char closed;   /* 0x1fc */
};

inline int TalkTable::Kind(int group, int index) const
{
    group = first[group];           /* now the first row of the group */
    index += group;
    int kind = rows[index].kind;
    if (kind > 0)
        FUN_002a0b30(DAT_002cc1c4, kind);
    return kind;
}

#endif
