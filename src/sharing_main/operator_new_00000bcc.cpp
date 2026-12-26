/* HSTMATCH module=hstp_trans_main.prx start=0x00000bcc end=0x00000c7c symbol=__nw__FUi lang=c++ cc=mwcc205 data=0x00374174 */
/* Reconstruction by an AI agent from the disassembly (Claude Sonnet 5.6; started from the draft of lane p4 and the forms of lane huge3); exact match verified; built with an older build of the compiler (cc=, docs/MWCC-NOTES.md); names and types await human review. */
/* operator new(size_t): asks the heap until it gets a block, calling the new handler between the tries. Without a
   handler it throws bad_alloc when the flag says so and returns a null pointer otherwise. */
#include "hst/std_new.h"

extern std::new_handler DAT_003b3304; /* the new handler */
extern char DAT_00374173;             /* set when operator new may throw */

void *operator new(size_t size) throw(std::bad_alloc)
{
    void *block;

    if (size == 0) {
        size = 1;
    }
    while ((block = FUN_000104b0(size)) == 0) {
        if (DAT_003b3304 != 0) {
            DAT_003b3304();
        } else if (DAT_00374173 != 0) {
            throw std::bad_alloc();
        } else {
            return 0;
        }
    }
    return block;
}
