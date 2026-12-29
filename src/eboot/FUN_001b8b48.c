/* HSTMATCH module=EBOOT.BIN start=0x001b8b48 end=0x001b8bfc symbol=FUN_001b8b48 lang=c99 */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; the arguments have names; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the address of a member is tested for null twice. */
#include "hst/state_obj.h"

extern char DAT_0034179c[];
extern int FUN_001b1f7c(void *sound, int handle);
extern int FUN_001b2bb8(void *sound, int id);

/* Arguments handed to the registration helper. */
struct RegisterArgs {
    int id;
    int count;
    int *slot_a;                /* address of the stored handle */
    int *slot_b;
};
extern void FUN_001b9608(int *result, void *list, void **position, struct RegisterArgs *item);

/* Stores a freshly created handle in the object, or registers through the helper when count > 0 or the old handle is live. */
void FUN_001b8b48(StateObj *self, int id, int count)
{
    struct RegisterArgs args;
    int result_out;
    void *position;
    if (count <= 0 &&
        (&self->handle64 == 0 ||
         FUN_001b1f7c(DAT_0034179c, self->handle64) == 0)) {
        int handle = FUN_001b2bb8(DAT_0034179c, id);
        if (&self->handle64 != 0) {
            self->handle64 = handle;
        }
    } else {
        args.id = id;
        args.count = count;
        args.slot_a = &self->handle64;
        args.slot_b = &self->handle64;
        position = self->list3c.head;
        FUN_001b9608(&result_out, self->list3c.tag, &position, &args);
    }
}
