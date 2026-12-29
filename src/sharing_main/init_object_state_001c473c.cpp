/* HSTMATCH module=hstp_trans_main.prx start=0x001c473c end=0x001c481c symbol=FUN_001c473c lang=c++ */
/* Clone of src/eboot/init_object_state_001b6a7c.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/state_obj.h"

extern char DAT_003eaad8;

extern "C" void FUN_001c23fc(void *, int);
extern "C" void FUN_001c6440(void *, int);
extern "C" void FUN_001c64d4(void *, int, int);
extern "C" void FUN_001c71e4(int *, void *, int *, int *);
extern "C" void FUN_000632d4(int, float);

/* Initial state: runs the start step (sound manager call, then the object's own), calls the list helper
   on the list block, sets three entries to 0.1f and marks the handles as unused. */
extern "C" void FUN_001c473c(StateObj *self) {
    int out;
    int tail;
    int head;
    FUN_001c23fc(&DAT_003eaad8, 37);
    if (self->unk84 < 2) {
        FUN_001c6440(self, 1);
        self->unk84 = 1;
    }
    else {
        FUN_001c64d4(self, 1, 1);
        self->unk84 = 1;
    }
    head = (int)self->list3c.head;
    tail = self->list3c.tail;
    FUN_001c71e4(&out, self->list3c.tag, &tail, &head);
    FUN_000632d4(2, 0.1f);
    FUN_000632d4(4, 0.1f);
    FUN_000632d4(8, 0.1f);
    self->handle54 = HANDLE_NONE;
    self->handle50 = HANDLE_NONE;
    self->handle64 = HANDLE_NONE;
    self->unk7b = 0;
}
