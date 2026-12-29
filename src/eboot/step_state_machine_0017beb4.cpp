/* HSTMATCH module=EBOOT.BIN start=0x0017beb4 end=0x0017c204 symbol=FUN_0017beb4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (started from the near-miss drafts of lanes sn6 and agy1224p6); corrected by an AI agent (Claude Code, claude-opus-5-6): the slot entry of hst/slot_mgr.h with its enum state and character in place of private types, volatile members and reads through references; the state is read from the entry and both arms start the parts themselves; exact match verified; names and types await human review. */
/* Takes over the state a slot entry was asked for, restarts the motion of its model and of the two parts that move with it,
   and returns the state reached, or 0 when nothing changed. */
#include "hst/slot_mgr.h"

/* The entry's model as its virtual interface (see slot_trigger_0017d7ac.cpp). */
struct StepModel {
    virtual void s0();
    virtual void s1();
};

struct CharaRow {
    char pad00[0x24];
    unsigned char unk24;        /* 0x24 selects the motion */
};

struct ItemStates {
    char pad0000[0x1025];
    unsigned char state[eMT_CHARA_NUM]; /* 0x1025 */

    int Get(int chara)
    {
        if (chara >= 0 && chara < eMT_CHARA_NUM)
            return state[chara];
        return 1;
    }
};

extern "C" {
int FUN_001fe974(int, int);
int FUN_0017c304(int, int);
void FUN_00093524(float, void *model);
void FUN_00092078(float, void *model, int motion, int, int);
void FUN_000937f0(void *model, float time, int which);
void FUN_002054b0(float time, SlotObj *, int motion, int);
ItemStates *FUN_0016bb88();
void FUN_000575fc(SlotObj *, int motion, int variant);
void FUN_0016c030(MtChara chara);
CharaRow *FUN_00193474(int chara);
}

extern "C" int FUN_0017beb4(SlotEntry *self, int slot, int oldSlot, SlotEntry *old, int p5, int p6)
{
    int reached = 0;
    if (self->unk4 != SLOT_STATE_NONE) {
        switch (self->unk4) {
        case SLOT_STATE_1:
        case SLOT_STATE_2:
        case SLOT_STATE_3:
        case SLOT_STATE_5:
            self->TakeRequest();
            reached = self->state;
            if (FUN_001fe974(p5, slot) == 0) {
                MtChara chara = self->obj->id;
                CharaRow *row = FUN_00193474(chara);
                int motion;
                if (row->unk24 == 0)
                    motion = 4;
                else
                    motion = 2;
                if (FUN_0017c304(p6, motion) != 0) {
                    float time = -1.0f;
                    FUN_00093524(1.0f, self->sub);
                    FUN_00092078(-1.0f, self->sub, motion, 1, 0);
                    /* the same state as in the slot before: go on where that one is */
                    if (slot != oldSlot) {
                        if (self->state == old->state) {
                            if (old->body != 0)
                                time = old->body->time;
                            else
                                time = 0.0f;
                            FUN_000937f0(self->sub, time, -1);
                        }
                    }
                    FUN_002054b0(time, self->unk74, motion, 1);
                    SlotObj *body = self->body;
                    SlotObj *second = self->unk74;
                    int variant = 0;
                    if (FUN_0016bb88()->Get(chara) == 2)
                        variant = 1;
                    if (body)
                        FUN_000575fc(body, motion, variant);
                    if (second)
                        FUN_000575fc(second, motion, variant);
                    ((StepModel *)self->sub)->s1();
                }
            }
            break;
        case SLOT_STATE_4:
            if (FUN_001fe974(p5, slot) == 0) {
                if (FUN_0017c304(p6, 1) != 0) {
                    int variant;
                    MtChara chara;
                    SlotObj *body;
                    SlotObj *second;

                    chara = self->obj->id;
                    FUN_00093524(1.0f, self->sub);
                    FUN_00092078(-1.0f, self->sub, 1, 0, 0);
                    FUN_002054b0(-1.0f, self->unk74, 1, 0);
                    body = self->body;
                    second = self->unk74;
                    variant = 0;
                    if (FUN_0016bb88()->Get(chara) == 2)
                        variant = 1;
                    if (body)
                        FUN_000575fc(body, 1, variant);
                    if (second)
                        FUN_000575fc(second, 1, variant);
                    ((StepModel *)self->sub)->s1();
                }
                self->TakeRequest();
                if (self->obj != 0)
                    FUN_0016c030(self->obj->id);
                reached = self->state;
            }
            break;
        default:
            self->TakeRequest();
            reached = self->state;
            break;
        }
    }
    return reached;
}
