/* HSTMATCH module=hstp_trans_main.prx start=0x0020dc70 end=0x0020dd24 symbol=FUN_0020dc70 lang=c99 */
/* Clone of src/eboot/check_record_state_001ff4a0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Sibling of check_id_match_001ff3dc.c: tests the two global managers, calls FUN_000c1e54 with the
   second one and then looks at the record the first one points at (base pointer at +0x40, selected by
   the flag byte at +0x178 of the second global: +0x1aa0 for the flag clear, +0x1ef8 for it set).
   The record answers with a byte at +0x12d and two ints at +0x3c0/+0x3c4, both of which must be 11.
   The bank comes from an inlined lookup that tests the two globals again and gives 0 without them. */
#include "hst/adhoc_net.h"
#include "hst/record_bank.h"

/* The state value both ints of a finished bank must hold. */
#define RECORD_STATE_DONE 11

extern RecordRoot *DAT_003e1a08;
extern AdhocNet *DAT_003e1e04;
extern int FUN_000c1e54(void *arg);

/* The bank in use: the second one while the service's flag is set; 0 without a root or a service. */
static inline RecordBank *CurrentBank(void)
{
    RecordBank *bank = 0;
    if (DAT_003e1a08 != 0) {
        if (DAT_003e1e04 != 0) {
            RecordOwner *owner = DAT_003e1a08->owner;
            if (DAT_003e1e04->unk178 != 0) {
                bank = &owner->banks[1];
            } else {
                bank = &owner->banks[0];
            }
        }
    }
    return bank;
}

int FUN_0020dc70(void)
{
    int res = 0;
    if (DAT_003e1a08 != 0) {
        if (DAT_003e1e04 != 0) {
            if (FUN_000c1e54(DAT_003e1e04) != 0) {
                RecordBank *bank = CurrentBank();
                if (bank->unk12d != 0 && bank->unk3c0 == RECORD_STATE_DONE && bank->unk3c4 == RECORD_STATE_DONE) {
                    res = 1;
                }
            }
        }
    }
    return res;
}
