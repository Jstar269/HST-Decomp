/* HSTMATCH module=hstp_trans_main.prx start=0x00000b30 end=0x00000bcc symbol=__nw__FUiRCQ23std9nothrow_t lang=c++ cc=mwcc205 */
/* Reconstruction by an AI agent from the disassembly (Claude Sonnet 5.6; started from the draft of lane p4); exact match verified; built with an older build of the compiler (cc=, docs/MWCC-NOTES.md); names and types await human review. */
/* operator new(size_t, const std::nothrow_t &): the form that returns a null pointer instead of throwing. It asks the
   heap until it gets a block, calling the new handler between the tries; without a handler, or when the handler
   throws bad_alloc, it gives up. The empty exception specification makes the compiler add the landing pad with the
   call of __unexpected. */
#include "hst/std_new.h"

extern std::new_handler DAT_003b3304; /* the new handler */

void *operator new(size_t size, const std::nothrow_t &) throw()
{
    void *block;

    if (size == 0) {
        size = 1;
    }
    while ((block = FUN_000104b0(size)) == 0) {
        if (DAT_003b3304 != 0) {
            try {
                DAT_003b3304();
            } catch (std::bad_alloc &) {
                return 0;
            }
        } else {
            return 0;
        }
    }
    return block;
}
