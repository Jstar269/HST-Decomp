/* HSTMATCH module=hstp_trans_main.prx start=0x001b21e8 end=0x001b2d9c symbol=FUN_001b21e8 lang=c++ rodata=0x002d3374 */
/* Reconstruction by an AI agent: port of char_select_update_001a4c1c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Per-frame update of the character-select screen: run the base state machine, follow the other console's choice
   (its character record is copied into the slot and its model requested), publish the host's choices to the match
   settings, then handle the pad and count the frames spent in the interactive states. */
#include "hst/char_select_screen.h"

struct Game { char pad00[0x178]; unsigned char host; };
struct Settings { char pad00[0x1038]; short prize; };
struct Match { Settings *settings; };

extern "C" {
extern Game *DAT_003e1e04;
extern int DAT_003f39a8;        /* current scene */
extern Match DAT_003eb004;
extern int DAT_0038938c;        /* prize limits */
extern int DAT_00389390;
extern PadState *DAT_003751d4;
extern char DAT_003eaad8[];

void FUN_001aedf4(CharSelectScreen *);
SelectPeer *FUN_0020d694(void);
void FUN_001ab158(CharaSlot *, int, int, int, int, int, int, int, unsigned, int, char *);
void FUN_001c86fc(ItemOwner *, int, CharaSlot **);
void FUN_001c85f0(ItemOwner *, int, CharaSlot **);
void FUN_001bd158(SelectSub *, int);
void FUN_001bd0f0(SelectSub *);
void FUN_001c8a30(ItemOwner *, int);
void FUN_001b15b4(CharSelectScreen *);
void FUN_001bc66c(SelectSub *);
void FUN_001bc52c(SelectSub *, int);
int FUN_001b203c(CharSelectScreen *, int);
int FUN_00177234(int);
int FUN_00177284(int);
void FUN_001cf7b0(Match *, int, int, int, int, unsigned, int, int);
int FUN_001776f8(void);
void FUN_00177c64(int, unsigned char);
int FUN_00048e38(int);
int FUN_0001e6b0(PadState *, unsigned *, unsigned, int, unsigned);
int FUN_001af93c(CharSelectScreen *);
int FUN_001bfc3c(void *, int);
void FUN_001afa1c(CharSelectScreen *);
void FUN_001bc3cc(SelectSub *);
void FUN_001c8af8(ItemOwner *);
void FUN_001b6c7c(void *);
void FUN_0020d6d4(int, int, int);
}

inline int Clamp(int v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

inline void FillSlot(CharaSlot *slot, CharaRec *rec, int level, int side)
{
    slot->used = 1;
    slot->rec = rec;
    slot->level = level;
    slot->unk08 = 0;
    slot->side = side;
    slot->unk0a = 0;
}

inline void SetPrize(Match &match, unsigned short prize)
{
    Settings *settings = match.settings;
    settings->prize = Clamp(prize, DAT_0038938c, DAT_00389390);
}

extern "C" void FUN_001b21e8(CharSelectScreen *self)
{
    FUN_001aedf4(self);
    if (self->online) {
        SelectPeer *peer = FUN_0020d694();
        if (peer->scene == DAT_003f39a8 && (DAT_003f39a8 == 41 || DAT_003f39a8 == 48)) {
            switch (self->state) {
            case 18:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
            case 26:
                break;
            default:
                if (peer->state < 27) {
                    if (DAT_003e1e04->host) {
                        if (peer->state != 26 && peer->state != 24 && peer->state != 18 && !self->models->unk10[1]) {
                            CharaRec *rec = &peer->rec;
                            self->recs[1] = *rec;
                            FillSlot(&self->slots[1], &self->recs[1], peer->level, 1);
                            FUN_001ab158(&self->slots[1], rec->a00[0], rec->a00[1], rec->a00[2], rec->a00[3],
                                         rec->a00[4], rec->a00[5], rec->b64, rec->b66, self->costume, peer->name);
                            FUN_001c86fc(self->models, 1, &self->slots);
                            self->modelPending = 1;
                        }
                    } else {
                        if (!self->models->unk10[0]) {
                            CharaRec *rec = &peer->rec;
                            self->recs[0] = *rec;
                            FillSlot(&self->slots[0], &self->recs[0], peer->level, 0);
                            FUN_001ab158(&self->slots[0], rec->a00[0], rec->a00[1], rec->a00[2], rec->a00[3],
                                         rec->a00[4], rec->a00[5], rec->b64, rec->b66, self->costume, peer->name);
                            FUN_001c85f0(self->models, 0, &self->slots);
                            FUN_001bd158(&self->sub, 0);
                            self->ready = 1;
                        }
                    }
                }
                break;
            }
        } else if (DAT_003f39a8 != 42 && DAT_003f39a8 != 49 && self->state != 24 && self->state != 23
                   && self->state != 22 && self->state != 21) {
            if (DAT_003e1e04->host) {
                if (self->models->unk10[1]) {
                    FUN_001c8a30(self->models, 1);
                    FUN_001bd158(&self->sub, 1);
                }
            } else {
                if (self->models->unk10[0]) {
                    FUN_001c8a30(self->models, 0);
                    FUN_001bd158(&self->sub, 0);
                    self->ready = 2;
                }
            }
        }
        if (!DAT_003e1e04->host) {
            peer = FUN_0020d694();
            if (peer->scene == DAT_003f39a8
                && (peer->state == 14 || peer->state == 17 || peer->state == 13 || peer->state == 23))
                self->peerWaits = 1;
            else
                self->peerWaits = 0;
            FUN_001b15b4(self);
            FUN_001bc66c(&self->sub);
            FUN_001bc52c(&self->sub, 1);
        } else {
            Match &match = DAT_003eb004;
            if (self->prizeListed)
                SetPrize(match, *self->prizes[self->prizeRow]);
            else
                SetPrize(match, self->prize);
            int first = FUN_001b203c(self, 0);
            int second = FUN_001b203c(self, 1);
            int a = FUN_00177234(self->unk2e4);
            int b = FUN_00177284(self->unk2ec);
            FUN_001cf7b0(&match, self->unk318, self->unk31c, first, second, self->unk2f4.index, a, b);
            int court = *self->courts[self->courtRow];
            bool any = court == -1;
            if (any)
                court = FUN_001776f8();
            FUN_00177c64(court, any);
        }
        if (FUN_00048e38(0) && self->modelPending) {
            if (DAT_003e1e04->host) {
                self->models->unk14[1] = 1;
                FUN_001bd0f0(&self->sub);
                FUN_001bd158(&self->sub, 1);
                self->modelPending = 0;
            } else {
                self->models->unk14[0] = 1;
                FUN_001bd0f0(&self->sub);
                FUN_001bd158(&self->sub, 0);
                self->modelPending = 0;
            }
        }
    }
    if (self->mode >= 2) {
        if (self->online) {
            if (DAT_003e1e04->host) {
                FUN_001afa1c(self);
            } else {
                switch (self->state) {
                case 2:
                FUN_0001e6b0(DAT_003751d4, &self->heldLeft, 0x80, 2, 9);
                FUN_0001e6b0(DAT_003751d4, &self->heldRight, 0x20, 2, 9);
                FUN_0001e6b0(DAT_003751d4, &self->heldUp, 0x10, 2, 9);
                FUN_0001e6b0(DAT_003751d4, &self->heldDown, 0x40, 2, 9);
                if (DAT_003751d4->byte88.st0 == 0) {
                    if (FUN_001af93c(self))
                        FUN_001bfc3c(DAT_003eaad8, 3);
                } else if (DAT_003751d4->byte8b.st3 == 0) {
                    FUN_001bfc3c(DAT_003eaad8, 6);
                    self->altView ^= 1;
                    FUN_001bd0f0(&self->sub);
                }
                    break;
                }
            }
        } else {
            FUN_001afa1c(self);
        }
    }
    FUN_001bc3cc(&self->sub);
    FUN_001c8af8(self->models);
    FUN_001b6c7c(self->fade);
    if (self->online) {
        switch (self->state) {
        case 0:
        case 1:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
            break;
        default:
            int frames = ++self->frames;
            if (frames > 0x60000000)
                self->frames = frames >> 4;
            break;
        }
        FUN_0020d6d4(self->state, self->ready, self->frames);
    }
}
