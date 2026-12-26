/* HSTMATCH module=hstp_trans_main.prx start=0x00273290 end=0x002736d0 symbol=FUN_00273290 lang=c++ */
/* Reconstruction by an AI agent: port of team_select_activate_00262468.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define HST_TEXT_BANK_SHARING
#include "hst/team_select_screen.h"
#include "hst/text_bank_lookup.h"

#pragma inline_depth(8)

struct PadState;

struct AdhocHost {
    char pad000[0x178];
    unsigned char master;               /* 0x178 */
};

extern "C" {
extern const char DAT_003a6a7c[];       /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003a6aa8[];       /* "false" */
extern const char DAT_003a6ab0[];       /* "adhoc_team.cpp" */
extern PadState *DAT_003751d4;
extern char DAT_003a6a30[];
extern AdhocHost *DAT_003e1e04;
extern SeqSource *DAT_003ea8e8;
extern int DAT_003ea8ec;
extern char DAT_003eaad8[];
void FUN_0001dc34(PadState *, int bits);
void FUN_0001de88(PadState *, int bits, int on);
void FUN_0008e818(void *, const void *);
void FUN_0008e830(void *, const void *);
void FUN_0008e860(void *);
void FUN_0008ea40(SeqChunk *);
void FUN_00105470(TeamPart *, bool);
void FUN_00108e6c(float, TeamSelectScreen *);
void FUN_00108f54(TeamSelectScreen *, int);
void FUN_001090f4(TeamSelectScreen *, int);
void FUN_00113a50(TeamTitle *);
void FUN_0011e940(int dialog, int kind, const char *text, int, int);
TextBank *FUN_001991d4(int bank);
void FUN_001c1f44(void *, int);
void FUN_002736d0(const char *format, ...);
void FUN_002736fc(TeamSelectScreen *, int mode);
}

static inline void ClearIds(SeqInfo *info)
{
    unsigned i = 0;
    int *id = info->ids;
    do {
        i++;
        *id++ = -1;
    } while (i < 4);
    info->ids[4] = -1;
}

static inline void ClearSeq(SeqInfo *info)
{
    ClearIds(info);
    info->unk14 = 0;
    FUN_0008e860(info->unk18);
    FUN_0008ea40(&info->chunk[0]);
    info->chunk[0].unkcc = 0;
    FUN_0008ea40(&info->chunk[1]);
    FUN_0008ea40(&info->chunk[2]);
    info->chunk[1].unkcc = 0;
    info->chunk[2].unkcc = 0;
    FUN_0008e830(info->chunk[0].unk108, DAT_003ea8e8->unk04);
    FUN_0008e818(info->chunk[0].unk118, DAT_003ea8e8->unk18);
}

/* Opens the team-select screen: the host clears every sequence record, then the widgets are shown for the room's
   team pattern and the opening message is put up. */
extern "C" void FUN_00273290(TeamSelectScreen *self)
{
    bool master = true;
    if (DAT_003e1e04 != 0 && DAT_003e1e04->master == 0)
        master = false;
    if (master) {
        for (int i = 0; i < ROOM_PEERS; i++) {
            ClearSeq(&self->room->sent[i]);
            ClearSeq(&self->room->received[i]);
        }
    }
    FUN_00108e6c(1010.0f, self);
    FUN_001090f4(self, -1);
    FUN_0001dc34(DAT_003751d4, 0x2000);
    FUN_0001de88(DAT_003751d4, 0x2000, 1);
    if (self->cursor != 0)
        self->cursor->Refresh();
    self->active = 1;
    self->closing = 0;
    FUN_00108f54(self, 0);
    self->Update();
    FUN_001090f4(self, 16);
    switch (self->room->teamPattern) {
    case 3:
    case 2:
        FUN_002736d0(DAT_003a6a30, self->room->teamPattern);
        FUN_002736d0(DAT_003a6a7c, DAT_003a6aa8, DAT_003a6ab0, 196);
        for (;;) {
        }
    case 1:
        self->seatOpen[0] = true;
        self->seatOpen[1] = true;
        self->seatOpen[2] = true;
        self->seatOpen[3] = false;
        break;
    case 0:
        self->seatOpen[0] = true;
        self->seatOpen[1] = true;
        self->seatOpen[2] = true;
        self->seatOpen[3] = true;
        break;
    }
    FUN_001c1f44(DAT_003eaad8, 4);
    self->unk650->Show(0);
    self->unk654->Show(1);
    self->unk658->Show(1);
    self->unk680->Show(1);
    self->unk65c->Show(1);
    self->cursor->Show(0);
    self->cursor->Refresh();
    self->unk684->Show(1);
    FUN_00105470(self->unk68c, 0);
    FUN_00105470(self->unk690, 0);
    FUN_00105470(self->unk694, 1);
    FUN_00105470(self->unk698, 1);
    self->title->Show(0);
    TeamTitle *title = self->title;
    title->text = self->room->title;
    title->align = 1;
    FUN_00113a50(title);
    FUN_002736fc(self, 0);
    FUN_0011e940(DAT_003ea8ec, 2, TextGet(FUN_001991d4(TEXT_BANK_MESSAGES), 16, 12), 0, 0);
    self->frames = 0;
}
