/* Team-select screen of a wireless game (the source's debug text calls it AdhocSelectTeam): the screen, its widgets and
   the matching room it shows. Field names are a guess from the sources that use them. */
#ifndef HST_TEAM_SELECT_SCREEN_H
#define HST_TEAM_SELECT_SCREEN_H

#include "hst/match_room.h"

struct TeamWidget {
    virtual void s0();
    virtual void Show(int off);         /* slot 1 */
};

struct TeamCursor {
    virtual void s0();
    virtual void Show(int off);         /* slot 1 */
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void Refresh();             /* slot 10 */
};

struct TeamTitle {
    virtual void s0();
    virtual void Show(int off);         /* slot 1 */
    char pad04[0xf8 - 4];
    const char *text;                   /* 0xf8 */
    char padfc[0x138 - 0xfc];
    int align;                          /* 0x138 */
};

struct TeamPart { int unk0; };

struct TeamSelectScreen {
    virtual void s0();
    virtual void s1();
    virtual void Update();              /* slot 2 */
    char pad04[0x54 - 4];
    unsigned char active;               /* 0x54 */
    unsigned char closing;              /* 0x55 */
    char pad56[2];
    TeamCursor *cursor;                 /* 0x58 */
    char pad5c[0x640 - 0x5c];
    MatchRoom *room;                    /* 0x640 */
    char pad644[0x650 - 0x644];
    TeamWidget *unk650;
    TeamWidget *unk654;
    TeamWidget *unk658;
    TeamWidget *unk65c;
    char pad660[0x680 - 0x660];
    TeamWidget *unk680;
    TeamWidget *unk684;
    TeamTitle *title;                   /* 0x688 */
    TeamPart *unk68c;
    TeamPart *unk690;
    TeamPart *unk694;
    TeamPart *unk698;
    char pad69c[0x185c - 0x69c];
    bool seatOpen[4];                   /* 0x185c */
    char pad1860[4];
    int frames;                         /* 0x1864 */
};

#endif
