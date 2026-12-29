/* HSTMATCH module=EBOOT.BIN start=0x001f41e8 end=0x001f44ec symbol=FUN_001f41e8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Codex, gpt-6.3-astra): shared the actor slots and matrices used for pelvis rotation; exact match verified; names and types await human review. */
#include "hst/slot_group.h"

extern SlotVector DAT_002bc430;
extern SlotVector DAT_002bc440;
extern unsigned char DAT_003417b8;
extern char DAT_002ee4c8[];
extern char DAT_002ee8d0[];
extern "C" {
float FUN_000657e4(void *, char *, ...);
void FUN_0004d2d4(float, SlotMatrix *, SlotMatrix *);
SlotMatrix *FUN_00093818(GroupSlot *);
void FUN_00093434(GroupSlot *, SlotMatrix *);
void FUN_001f37e4(SlotGroup *, GroupSlot *, int, int, int, int);
void FUN_0005548c(SlotMatrix *, SlotNode *, char *);
void FUN_001ed87c(GroupChild *, SlotVector *, SlotVector *);
}

/* Rotate each slot's matrix by the table angle, store it, and report the selected slot's pelvis and node positions to the target. */
extern "C" void FUN_001f41e8(SlotGroup *group)
{
    SlotVector pelvis_pos __attribute__((aligned(16)));
    pelvis_pos.x = DAT_002bc440.x;
    pelvis_pos.y = DAT_002bc440.y;
    pelvis_pos.z = DAT_002bc440.z;
    pelvis_pos.w = DAT_002bc440.w;
    SlotVector node_pos __attribute__((aligned(16)));
    node_pos.x = DAT_002bc430.x;
    node_pos.y = DAT_002bc430.y;
    node_pos.z = DAT_002bc430.z;
    node_pos.w = DAT_002bc430.w;
    float angle;
    if (DAT_003417b8 == 1) {
        angle = FUN_000657e4(group->child->table, DAT_002ee4c8, 2);
    } else {
        angle = FUN_000657e4(group->child->table, DAT_002ee4c8, 1);
    }
    int i = 0;
    do {
        SlotNode *node = group->slot[i] ? group->slot[i]->attached : 0;
        if (node != 0) {
            SlotMatrix *cur_mat = FUN_00093818(group->slot[i]);
            SlotMatrix rot_mat __attribute__((aligned(16)));
            rot_mat.r0.x = cur_mat->r0.x; rot_mat.r0.y = cur_mat->r0.y; rot_mat.r0.z = cur_mat->r0.z; rot_mat.r0.w = cur_mat->r0.w;
            rot_mat.r1.x = cur_mat->r1.x; rot_mat.r1.y = cur_mat->r1.y; rot_mat.r1.z = cur_mat->r1.z; rot_mat.r1.w = cur_mat->r1.w;
            rot_mat.r2.x = cur_mat->r2.x; rot_mat.r2.y = cur_mat->r2.y; rot_mat.r2.z = cur_mat->r2.z; rot_mat.r2.w = cur_mat->r2.w;
            rot_mat.r3.x = cur_mat->r3.x; rot_mat.r3.y = cur_mat->r3.y; rot_mat.r3.z = cur_mat->r3.z; rot_mat.r3.w = cur_mat->r3.w;
            FUN_0004d2d4(-angle * 0.017453292f /* degrees to radians */, &rot_mat, &rot_mat);
            FUN_00093434(group->slot[i], &rot_mat);
            group->slot[i]->m1();
            group->mat[i] = *FUN_00093818(group->slot[i]);
            FUN_001f37e4(group, group->slot[i], group->param[i], i, 5, 0);
            if (group->selected == i) {
                SlotMatrix pelvis_mat __attribute__((aligned(16)));
                FUN_0005548c(&pelvis_mat, node, DAT_002ee8d0);
                pelvis_pos.x = pelvis_mat.r3.x;
                pelvis_pos.y = pelvis_mat.r3.y;
                pelvis_pos.z = pelvis_mat.r3.z;
                pelvis_pos.w = pelvis_mat.r3.w;
                node_pos.x = node->pos.x;
                node_pos.y = node->pos.y;
                node_pos.z = node->pos.z;
                node_pos.w = node->pos.w;
            }
        }
        i++;
    } while (i < SLOT_GROUP_COUNT);
    FUN_001ed87c(group->child, &pelvis_pos, &node_pos);
}
