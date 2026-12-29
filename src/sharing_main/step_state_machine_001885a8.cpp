/* HSTMATCH module=hstp_trans_main.prx start=0x001885a8 end=0x001888f8 symbol=FUN_001885a8 lang=c++ */
/* Reconstruction by an AI agent: port of step_state_machine_0017beb4.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the slot entry of hst/slot_mgr.h with its enum state and character in place of private types, volatile members and reads through references; the state is read from the entry and both arms start the parts themselves; exact match verified; names and types await human review. */
/* Takes over the state a slot entry was asked for, restarts the motion of its model and of the two parts that move with it,
   and returns the state reached, or 0 when nothing changed. */
#include "hst/slot_mgr.h"

/* The entry's model as its virtual interface (see slot_trigger_0017d7ac.cpp of the other module). */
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
int FUN_0020d144(int, int);
int FUN_001889f8(int, int);
void FUN_00095448(float, void *model);
void FUN_00093d10(float, void *model, int motion, int, int);
void FUN_00095714(void *model, float time, int which);
void FUN_00213d18(float time, SlotObj *, int motion, int);
ItemStates *FUN_00177d4c();
void FUN_00058250(SlotObj *, int motion, int variant);
void FUN_001782a8(MtChara chara);
CharaRow *FUN_0019fc84(int chara);
}

extern "C" int FUN_001885a8(SlotEntry *self, int slot, int oldSlot, SlotEntry *old, int p5, int p6)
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
            if (FUN_0020d144(p5, slot) == 0) {
                MtChara chara = self->obj->id;
                CharaRow *row = FUN_0019fc84(chara);
                int motion;
                if (row->unk24 == 0)
                    motion = 4;
                else
                    motion = 2;
                if (FUN_001889f8(p6, motion) != 0) {
                    float time = -1.0f;
                    FUN_00095448(1.0f, self->sub);
                    FUN_00093d10(-1.0f, self->sub, motion, 1, 0);
                    /* the same state as in the slot before: go on where that one is */
                    if (slot != oldSlot) {
                        if (self->state == old->state) {
                            if (old->body != 0)
                                time = old->body->time;
                            else
                                time = 0.0f;
                            FUN_00095714(self->sub, time, -1);
                        }
                    }
                    FUN_00213d18(time, self->unk74, motion, 1);
                    SlotObj *body = self->body;
                    SlotObj *second = self->unk74;
                    int variant = 0;
                    if (FUN_00177d4c()->Get(chara) == 2)
                        variant = 1;
                    if (body)
                        FUN_00058250(body, motion, variant);
                    if (second)
                        FUN_00058250(second, motion, variant);
                    ((StepModel *)self->sub)->s1();
                }
            }
            break;
        case SLOT_STATE_4:
            if (FUN_0020d144(p5, slot) == 0) {
                if (FUN_001889f8(p6, 1) != 0) {
                    int variant;
                    MtChara chara;
                    SlotObj *body;
                    SlotObj *second;

                    chara = self->obj->id;
                    FUN_00095448(1.0f, self->sub);
                    FUN_00093d10(-1.0f, self->sub, 1, 0, 0);
                    FUN_00213d18(-1.0f, self->unk74, 1, 0);
                    body = self->body;
                    second = self->unk74;
                    variant = 0;
                    if (FUN_00177d4c()->Get(chara) == 2)
                        variant = 1;
                    if (body)
                        FUN_00058250(body, 1, variant);
                    if (second)
                        FUN_00058250(second, 1, variant);
                    ((StepModel *)self->sub)->s1();
                }
                self->TakeRequest();
                if (self->obj != 0)
                    FUN_001782a8(self->obj->id);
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
