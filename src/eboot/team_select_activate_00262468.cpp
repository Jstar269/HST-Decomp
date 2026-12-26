/* HSTMATCH module=EBOOT.BIN start=0x00262468 end=0x00262888 symbol=FUN_00262468 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/team_select_screen.h"
#include "hst/text_bank_lookup.h"

#pragma inline_depth(8)

struct PadState;

struct AdhocHost {
    char pad000[0x178];
    unsigned char master;               /* 0x178 */
};

extern "C" {
extern PadState *DAT_002cfc8c;
extern char DAT_002fde20[];
extern AdhocHost *DAT_00338ac4;
extern SeqSource *DAT_003415a8;
extern int DAT_003415ac;
extern char DAT_0034179c[];
void FUN_0001dfe8(PadState *, int bits);
void FUN_0001e23c(PadState *, int bits, int on);
void FUN_0008d0cc(void *, const void *);
void FUN_0008d0e4(void *, const void *);
void FUN_0008d114(void *);
void FUN_0008d2ec(SeqChunk *);
void FUN_000ffb3c(TeamPart *, bool);
void FUN_00103540(float, TeamSelectScreen *);
void FUN_00103628(TeamSelectScreen *, int);
void FUN_001037c8(TeamSelectScreen *, int);
void FUN_0010d4a8(TeamTitle *);
void FUN_00114168(int dialog, int kind, const char *text, int, int);
TextBank *FUN_0018c9f4(int bank);
void FUN_001b3ce8(void *, int);
void FUN_00262888(const char *format, ...);
void FUN_002628b4(TeamSelectScreen *, int mode);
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
    FUN_0008d114(info->unk18);
    FUN_0008d2ec(&info->chunk[0]);
    info->chunk[0].unkcc = 0;
    FUN_0008d2ec(&info->chunk[1]);
    FUN_0008d2ec(&info->chunk[2]);
    info->chunk[1].unkcc = 0;
    info->chunk[2].unkcc = 0;
    FUN_0008d0e4(info->chunk[0].unk108, DAT_003415a8->unk04);
    FUN_0008d0cc(info->chunk[0].unk118, DAT_003415a8->unk18);
}

/* Opens the team-select screen: the host clears every sequence record, then the widgets are shown for the room's
   team pattern and the opening message is put up. */
extern "C" void FUN_00262468(TeamSelectScreen *self)
{
    bool master = true;
    if (DAT_00338ac4 != 0 && DAT_00338ac4->master == 0)
        master = false;
    if (master) {
        for (int i = 0; i < ROOM_PEERS; i++) {
            ClearSeq(&self->room->sent[i]);
            ClearSeq(&self->room->received[i]);
        }
    }
    FUN_00103540(1010.0f, self);
    FUN_001037c8(self, -1);
    FUN_0001dfe8(DAT_002cfc8c, 0x2000);
    FUN_0001e23c(DAT_002cfc8c, 0x2000, 1);
    if (self->cursor != 0)
        self->cursor->Refresh();
    self->active = 1;
    self->closing = 0;
    FUN_00103628(self, 0);
    self->Update();
    FUN_001037c8(self, 16);
    switch (self->room->teamPattern) {
    case 3:
    case 2:
        FUN_00262888(DAT_002fde20, self->room->teamPattern);
        break;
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
    FUN_001b3ce8(DAT_0034179c, 4);
    self->unk650->Show(0);
    self->unk654->Show(1);
    self->unk658->Show(1);
    self->unk680->Show(1);
    self->unk65c->Show(1);
    self->cursor->Show(0);
    self->cursor->Refresh();
    self->unk684->Show(1);
    FUN_000ffb3c(self->unk68c, 0);
    FUN_000ffb3c(self->unk690, 0);
    FUN_000ffb3c(self->unk694, 1);
    FUN_000ffb3c(self->unk698, 1);
    self->title->Show(0);
    TeamTitle *title = self->title;
    title->text = self->room->title;
    title->align = 1;
    FUN_0010d4a8(title);
    FUN_002628b4(self, 0);
    FUN_00114168(DAT_003415ac, 2, TextGet(FUN_0018c9f4(TEXT_BANK_MESSAGES), 16, 12), 0, 0);
    self->frames = 0;
}
