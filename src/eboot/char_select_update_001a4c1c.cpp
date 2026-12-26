/* HSTMATCH module=EBOOT.BIN start=0x001a4c1c end=0x001a57d0 symbol=FUN_001a4c1c lang=c++ rodata=0x002c2e68 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Per-frame update of the character-select screen: run the base state machine, follow the other console's choice
   (its character record is copied into the slot and its model requested), publish the host's choices to the match
   settings, then handle the pad and count the frames spent in the interactive states. */
#include "hst/char_select_screen.h"

struct Game { char pad00[0x178]; unsigned char host; };
struct Settings { char pad00[0x1038]; short prize; };
struct Match { Settings *settings; };

extern "C" {
extern Game *DAT_00338ac4;
extern int DAT_0034a678;        /* current scene */
extern Match DAT_00341ccc;
extern int DAT_002e1b48;        /* prize limits */
extern int DAT_002e1b4c;
extern PadState *DAT_002cfc8c;
extern char DAT_0034179c[];

void FUN_001a1828(CharSelectScreen *);
SelectPeer *FUN_001feec4(void);
void FUN_0019dc20(CharaSlot *, int, int, int, int, int, int, int, unsigned, int, char *);
void FUN_001ba9b4(ItemOwner *, int, CharaSlot **);
void FUN_001ba8a8(ItemOwner *, int, CharaSlot **);
void FUN_001afa80(SelectSub *, int);
void FUN_001afa18(SelectSub *);
void FUN_001bace8(ItemOwner *, int);
void FUN_001a3fe8(CharSelectScreen *);
void FUN_001aef94(SelectSub *);
void FUN_001aee54(SelectSub *, int);
int FUN_001a4a70(CharSelectScreen *, int);
int FUN_0016b070(int);
int FUN_0016b0c0(int);
void FUN_001c159c(Match *, int, int, int, int, unsigned, int, int);
int FUN_0016b534(void);
void FUN_0016baa0(int, unsigned char);
int FUN_00049094(int);
int FUN_0001ea64(PadState *, unsigned *, unsigned, int, unsigned);
int FUN_001a2370(CharSelectScreen *);
int FUN_001b1c44(void *, int);
void FUN_001a2450(CharSelectScreen *);
void FUN_001aecf4(SelectSub *);
void FUN_001badb0(ItemOwner *);
void FUN_001a96b0(void *);
void FUN_001fef04(int, int, int);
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
    settings->prize = Clamp(prize, DAT_002e1b48, DAT_002e1b4c);
}

extern "C" void FUN_001a4c1c(CharSelectScreen *self)
{
    FUN_001a1828(self);
    if (self->online) {
        SelectPeer *peer = FUN_001feec4();
        if (peer->scene == DAT_0034a678 && (DAT_0034a678 == 41 || DAT_0034a678 == 48)) {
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
                    if (DAT_00338ac4->host) {
                        if (peer->state != 26 && peer->state != 24 && peer->state != 18 && !self->models->unk10[1]) {
                            CharaRec *rec = &peer->rec;
                            self->recs[1] = *rec;
                            FillSlot(&self->slots[1], &self->recs[1], peer->level, 1);
                            FUN_0019dc20(&self->slots[1], rec->a00[0], rec->a00[1], rec->a00[2], rec->a00[3],
                                         rec->a00[4], rec->a00[5], rec->b64, rec->b66, self->costume, peer->name);
                            FUN_001ba9b4(self->models, 1, &self->slots);
                            self->modelPending = 1;
                        }
                    } else {
                        if (!self->models->unk10[0]) {
                            CharaRec *rec = &peer->rec;
                            self->recs[0] = *rec;
                            FillSlot(&self->slots[0], &self->recs[0], peer->level, 0);
                            FUN_0019dc20(&self->slots[0], rec->a00[0], rec->a00[1], rec->a00[2], rec->a00[3],
                                         rec->a00[4], rec->a00[5], rec->b64, rec->b66, self->costume, peer->name);
                            FUN_001ba8a8(self->models, 0, &self->slots);
                            FUN_001afa80(&self->sub, 0);
                            self->ready = 1;
                        }
                    }
                }
                break;
            }
        } else if (DAT_0034a678 != 42 && DAT_0034a678 != 49 && self->state != 24 && self->state != 23
                   && self->state != 22 && self->state != 21) {
            if (DAT_00338ac4->host) {
                if (self->models->unk10[1]) {
                    FUN_001bace8(self->models, 1);
                    FUN_001afa80(&self->sub, 1);
                }
            } else {
                if (self->models->unk10[0]) {
                    FUN_001bace8(self->models, 0);
                    FUN_001afa80(&self->sub, 0);
                    self->ready = 2;
                }
            }
        }
        if (!DAT_00338ac4->host) {
            peer = FUN_001feec4();
            if (peer->scene == DAT_0034a678
                && (peer->state == 14 || peer->state == 17 || peer->state == 13 || peer->state == 23))
                self->peerWaits = 1;
            else
                self->peerWaits = 0;
            FUN_001a3fe8(self);
            FUN_001aef94(&self->sub);
            FUN_001aee54(&self->sub, 1);
        } else {
            Match &match = DAT_00341ccc;
            if (self->prizeListed)
                SetPrize(match, *self->prizes[self->prizeRow]);
            else
                SetPrize(match, self->prize);
            int first = FUN_001a4a70(self, 0);
            int second = FUN_001a4a70(self, 1);
            int a = FUN_0016b070(self->unk2e4);
            int b = FUN_0016b0c0(self->unk2ec);
            FUN_001c159c(&match, self->unk318, self->unk31c, first, second, self->unk2f4.index, a, b);
            int court = *self->courts[self->courtRow];
            bool any = court == -1;
            if (any)
                court = FUN_0016b534();
            FUN_0016baa0(court, any);
        }
        if (FUN_00049094(0) && self->modelPending) {
            if (DAT_00338ac4->host) {
                self->models->unk14[1] = 1;
                FUN_001afa18(&self->sub);
                FUN_001afa80(&self->sub, 1);
                self->modelPending = 0;
            } else {
                self->models->unk14[0] = 1;
                FUN_001afa18(&self->sub);
                FUN_001afa80(&self->sub, 0);
                self->modelPending = 0;
            }
        }
    }
    if (self->mode >= 2) {
        if (self->online) {
            if (DAT_00338ac4->host) {
                FUN_001a2450(self);
            } else {
                switch (self->state) {
                case 2:
                FUN_0001ea64(DAT_002cfc8c, &self->heldLeft, 0x80, 2, 9);
                FUN_0001ea64(DAT_002cfc8c, &self->heldRight, 0x20, 2, 9);
                FUN_0001ea64(DAT_002cfc8c, &self->heldUp, 0x10, 2, 9);
                FUN_0001ea64(DAT_002cfc8c, &self->heldDown, 0x40, 2, 9);
                if (DAT_002cfc8c->byte88.st0 == 0) {
                    if (FUN_001a2370(self))
                        FUN_001b1c44(DAT_0034179c, 3);
                } else if (DAT_002cfc8c->byte8b.st3 == 0) {
                    FUN_001b1c44(DAT_0034179c, 6);
                    self->altView ^= 1;
                    FUN_001afa18(&self->sub);
                }
                    break;
                }
            }
        } else {
            FUN_001a2450(self);
        }
    }
    FUN_001aecf4(&self->sub);
    FUN_001badb0(self->models);
    FUN_001a96b0(self->fade);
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
        FUN_001fef04(self->state, self->ready, self->frames);
    }
}
