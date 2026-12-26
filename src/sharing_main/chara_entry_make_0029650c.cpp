/* HSTMATCH module=hstp_trans_main.prx start=0x0029650c end=0x00296718 symbol=FUN_0029650c lang=c++ */
/* Reconstruction by an AI agent: port of chara_entry_make_00284f04.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/rival_chara.h"

struct S_00099c98 : public CharaRec {
    S_00099c98();
    S_00099c98 &operator=(const S_00099c98 &);
};

/* Character state: the table record and what the match adds to it. */
struct CharaState : public S_00099c98 {
    FlagPair p9c;
    unsigned char b9e, b9f;
    char strength;              /* 0xa0 */
    Float4 va4;
    float fb4;
    int ib8;
    short arr_bc[6];
    CharaState(short = 0, short = 0, short = 0, short = 0, short = 0, short = 0);   /* 0x8d388 */
    CharaState(const CharaState &);                         /* 0x285110 */
    ~CharaState();                                          /* 0xd7e30 */
};

struct Name { char text[32]; };
struct Tag16 { char text[16]; };
struct Float2 { float x, y; };

extern "C" char *FUN_000149a8(char *, const char *);        /* strcpy */

/* What the machines exchange about one player. */
struct CharaEntry {
    CharaState chara;
    unsigned char bc8, bc9, bca, bcb;
    char name[32];              /* 0xcc */
    unsigned char bec, bed, bee, bef, bf0;
    int if4, if8;
    float ffc;
    unsigned char b100, b101;
    int i104;
    char s108[16];
    Float2 f118;
};

extern "C" void FUN_0008ea40(CharaEntry *);                 /* default name and flags */

/* The player's own copy of it. */
struct LocalPlayer {
    CharaState chara;
    unsigned char bc8;
    char name[35];              /* 0xc9 */
    float fec;
    unsigned char bf0, bf1;
};

extern "C" CharaEntry FUN_0029650c(const LocalPlayer *player)
{
    CharaEntry entry;
    FUN_0008ea40(&entry);
    entry.chara = player->chara;
    entry.bc8 = player->bc8;
    FUN_000149a8(entry.name, player->name);
    entry.ffc = player->fec;
    entry.b100 = player->bf0;
    entry.b101 = player->bf1;
    return entry;
}
