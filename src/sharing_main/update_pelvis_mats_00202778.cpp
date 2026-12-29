/* HSTMATCH module=hstp_trans_main.prx start=0x00202778 end=0x00202a7c symbol=FUN_00202778 lang=c++ */
/* Clone of src/eboot/update_pelvis_mats_001f41e8.cpp (hstclone.py tag c21sn6s), corrected by an AI agent (Codex, gpt-6.3-astra): shared the actor slots and matrices used for pelvis rotation; exact match verified; names and types await human review. */
#include "hst/slot_group.h"

extern SlotVector DAT_002cc280;
extern SlotVector DAT_002cc290;
extern unsigned char DAT_003eaaf0;
extern char DAT_00396454[];
extern char DAT_003968d0[];
extern "C" {
float FUN_00066bb0(void *, char *, ...);
void FUN_0004d64c(float, SlotMatrix *, SlotMatrix *);
SlotMatrix *FUN_0009573c(GroupSlot *);
void FUN_00095358(GroupSlot *, SlotMatrix *);
void FUN_00201ca4(SlotGroup *, GroupSlot *, int, int, int, int);
void FUN_00056008(SlotMatrix *, SlotNode *, char *);
void FUN_001fbc44(GroupChild *, SlotVector *, SlotVector *);
}

extern "C" void FUN_00202778(SlotGroup *self)
{
    SlotVector q __attribute__((aligned(16)));
    q.x = DAT_002cc290.x;
    q.y = DAT_002cc290.y;
    q.z = DAT_002cc290.z;
    q.w = DAT_002cc290.w;
    SlotVector p __attribute__((aligned(16)));
    p.x = DAT_002cc280.x;
    p.y = DAT_002cc280.y;
    p.z = DAT_002cc280.z;
    p.w = DAT_002cc280.w;
    float ang;
    if (DAT_003eaaf0 == 1) {
        ang = FUN_00066bb0(self->child->table, DAT_00396454, 2);
    } else {
        ang = FUN_00066bb0(self->child->table, DAT_00396454, 1);
    }
    int i = 0;
    do {
        SlotNode *n = self->slot[i] ? self->slot[i]->attached : 0;
        if (n != 0) {
            SlotMatrix *src = FUN_0009573c(self->slot[i]);
            SlotMatrix t __attribute__((aligned(16)));
            t.r0.x = src->r0.x; t.r0.y = src->r0.y; t.r0.z = src->r0.z; t.r0.w = src->r0.w;
            t.r1.x = src->r1.x; t.r1.y = src->r1.y; t.r1.z = src->r1.z; t.r1.w = src->r1.w;
            t.r2.x = src->r2.x; t.r2.y = src->r2.y; t.r2.z = src->r2.z; t.r2.w = src->r2.w;
            t.r3.x = src->r3.x; t.r3.y = src->r3.y; t.r3.z = src->r3.z; t.r3.w = src->r3.w;
            FUN_0004d64c(-ang * 0.017453292f, &t, &t);
            FUN_00095358(self->slot[i], &t);
            self->slot[i]->m1();
            self->mat[i] = *FUN_0009573c(self->slot[i]);
            FUN_00201ca4(self, self->slot[i], self->param[i], i, 5, 0);
            if (self->selected == i) {
                SlotMatrix pel __attribute__((aligned(16)));
                FUN_00056008(&pel, n, DAT_003968d0);
                q.x = pel.r3.x;
                q.y = pel.r3.y;
                q.z = pel.r3.z;
                q.w = pel.r3.w;
                p.x = n->pos.x;
                p.y = n->pos.y;
                p.z = n->pos.z;
                p.w = n->pos.w;
            }
        }
        i++;
    } while (i < 4);
    FUN_001fbc44(self->child, &q, &p);
}
