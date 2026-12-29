/* HSTMATCH module=hstp_trans_main.prx start=0x0020dbac end=0x0020dc70 symbol=FUN_0020dbac lang=c99 */
/* Clone of src/eboot/check_id_match_001ff3dc.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/adhoc_net.h"
#include "hst/record_bank.h"

extern RecordRoot *DAT_003e1a08;
extern AdhocNet *DAT_003e1e04;
extern int FUN_000c1e54(void *arg);

/* Return 1 when the active bank is in use and id is non-zero and equals both of its ids at 0x3b0 and 0x3b4. */
int FUN_0020dbac(int id) {
    int res = 0;
    if (DAT_003e1a08 != 0) {
        if (DAT_003e1e04 != 0) {
            if (FUN_000c1e54(DAT_003e1e04) != 0) {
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
                if (bank->unk12d != 0 && id != 0 && id == bank->unk3b0 && id == bank->unk3b4) {
                    res = 1;
                }
            }
        }
    }
    return res;
}
