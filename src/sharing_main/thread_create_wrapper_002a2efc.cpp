/* HSTMATCH module=hstp_trans_main.prx start=0x002a2efc end=0x002a2fe0 symbol=FUN_002a2efc lang=c++ */
/* Clone of src/eboot/thread_create_wrapper_002918f0.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/thread_task.h"

struct V { float v[3]; };

extern "C" char DAT_003a8910[];
extern "C" char DAT_003a88e8[];
extern "C" void LAB_002a2fe0();

extern "C" int FUN_002c76c0(int, void *, int, int, int, int);
extern "C" int FUN_002c7678(int, int, void *);
extern "C" void FUN_002c7748(int);
extern "C" void FUN_002a130c(char *, int);

/* Creates the thread, then starts it with a pointer to the task as its argument.
   Returns 1 on success; on failure logs, releases the handle and returns 0. */
extern "C" int FUN_002a2efc(ThreadTask *self, int key, int unk4, V *pos, int priority, int stack_size, int attr) {
    int r;
    V tmp = *pos;
    ThreadTask *start_arg;
    self->unk4 = unk4;
    self->pos[0] = tmp.v[0];
    self->pos[1] = tmp.v[1];
    self->pos[2] = tmp.v[2];
    self->key = key;
    r = FUN_002c76c0(key, (void *)&LAB_002a2fe0, priority, stack_size, attr, 0);
    self->thread = r;
    if (r < 0) {
        FUN_002a130c(DAT_003a8910, r);
    } else {
        start_arg = self;
        if (FUN_002c7678(self->thread, 4, &start_arg) < 0) {
            FUN_002a130c(DAT_003a88e8, self->thread);
        } else {
            return 1;
        }
    }
    if (self->thread > 0) {
        FUN_002c7748(self->thread);
        self->thread = -1;
    }
    return 0;
}
