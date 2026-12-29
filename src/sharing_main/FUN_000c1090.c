/* HSTMATCH module=hstp_trans_main.prx start=0x000c1090 end=0x000c1098 symbol=FUN_000c1090 lang=c99 */
/* Clone of src/eboot/FUN_000bdb14.c (hstclone.py tag x2): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the eight parameters and the result of the callers are there again; the object is the AdhocNet of hst/adhoc_net.h; exact match verified; names and types await human review. */
#include "hst/adhoc_net.h"

extern int FUN_00131ad4(AdhocObj *session, int socket, const void *to, int port, const void *data, int size, int timeout,
                        int flag);

int FUN_000c1090(AdhocNet *self, int socket, const void *to, int port, const void *data, int size, int timeout, int flag)
{
  return FUN_00131ad4(self->unk26c, socket, to, port, data, size, timeout, flag);
}
