/* HSTMATCH module=EBOOT.BIN start=0x000bc13c end=0x000bc2ac symbol=FUN_000bc13c lang=c++ helpers=FUN_000ba3ac@0x000ba3ac-0x000ba3d8 */
/* Reconstruction by an AI agent from the disassembly, with the same-file helper placed by helpers=; exact match verified; names and types await human review. */

#include "hst/child_event.h"

extern const char DAT_002d5368[];

extern "C" {
static void FUN_000ba3ac(...)
{
}
void FUN_002b7928(void *, int, int);
void FUN_002b7910(void *, int);
void *FUN_000104b0(int);
void *memcpy(void *, const void *, unsigned int);
void FUN_000be9bc(ChildEventVector *, ChildEventRecord **, ChildEventTag);

void FUN_000bc13c(ChildEventContext *self, int param_2, const ChildEventName *param_3, int param_4, const void *param_5) {
    FUN_000ba3ac(DAT_002d5368, param_2);
    FUN_002b7928(self->mutex, 1, 0);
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
        FUN_000be9bc(vec, &node, ChildEventTag());
    }
    FUN_002b7910(self->mutex, 1);
}
}

