/* HSTMATCH module=hstp_trans_main.prx start=0x000bf5b0 end=0x000bf720 symbol=FUN_000bf5b0 lang=c++ helpers=FUN_000bd6f0@0x000bd6f0-0x000bd71c */
/* Clone of src/eboot/add_child_000bc13c.cpp (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly, with the same-file helper placed by helpers=; exact match verified; names and types await human review. */

#include "hst/child_event.h"

extern const char DAT_0037bc74[];

extern "C" {
static void FUN_000bd6f0(...)
{
}
void FUN_002c76c8(void *, int, int);
void FUN_002c76b0(void *, int);
void *FUN_000104b0(int);
void *memcpy(void *, const void *, unsigned int);
void FUN_000c205c(ChildEventVector *, ChildEventRecord **, ChildEventTag);

void FUN_000bf5b0(ChildEventContext *self, int param_2, const ChildEventName *param_3, int param_4, const void *param_5) {
    FUN_000bd6f0(DAT_0037bc74, param_2);
    FUN_002c76c8(self->mutex, 1, 0);
    if (self->unk4c == 0) {
        self->unk4c = new ChildEventVector();
    }
    ChildEventRecord *node = new ChildEventRecord();
    node->unk08 = param_2;
    node->name = *param_3;

    node->dataLen = param_4;
    if (param_4 > 0) {
        node->data = FUN_000104b0(param_4);
        memcpy(node->data, param_5, param_4);
    }

    ChildEventVector *vec = self->unk4c;
    if (vec->size < vec->capacity) {
        *vec->append_slot() = node;
    } else {
        FUN_000c205c(vec, &node, ChildEventTag());
    }
    FUN_002c76b0(self->mutex, 1);
}
}

