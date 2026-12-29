/* HSTMATCH module=hstp_trans_main.prx start=0x001c6834 end=0x001c68e8 symbol=FUN_001c6834 lang=c99 */
/* Clone of src/eboot/FUN_001b8b48.c (hstclone.py tag s10172123g5r1s): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; the arguments have names; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the address of a member is tested for null twice. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/state_obj.h"

extern char DAT_003eaad8[];
extern int FUN_001c0010(void *sound, int handle);
extern int FUN_001c0ce8(void *sound, int id);

/* Arguments handed to the registration helper. */
struct RegisterArgs {
    int id;
    int count;
    int *slot_a;                /* address of the stored handle */
    int *slot_b;
};
extern void FUN_001c72f4(int *result, void *list, void **position, struct RegisterArgs *item);

/* Stores a freshly created handle in the object, or registers through the helper when count > 0 or the old handle is live. */
void FUN_001c6834(StateObj *self, int id, int count)
{
    struct RegisterArgs args;
    int result_out;
    void *position;
    if (count <= 0 &&
        (&self->handle64 == 0 ||
         FUN_001c0010(DAT_003eaad8, self->handle64) == 0)) {
        int handle = FUN_001c0ce8(DAT_003eaad8, id);
        if (&self->handle64 != 0) {
            self->handle64 = handle;
        }
    } else {
        args.id = id;
        args.count = count;
        args.slot_a = &self->handle64;
        args.slot_b = &self->handle64;
        position = self->list3c.head;
        FUN_001c72f4(&result_out, self->list3c.tag, &position, &args);
    }
}
