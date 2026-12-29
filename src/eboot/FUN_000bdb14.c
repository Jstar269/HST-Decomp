/* HSTMATCH module=EBOOT.BIN start=0x000bdb14 end=0x000bdb1c symbol=FUN_000bdb14 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the eight parameters and the result of the callers are there again; the object is the AdhocNet of hst/adhoc_net.h; exact match verified; names and types await human review. */
#include "hst/adhoc_net.h"

extern int FUN_00126864(AdhocObj *session, int socket, const void *to, int port, const void *data, int size, int timeout,
                        int flag);

int FUN_000bdb14(AdhocNet *self, int socket, const void *to, int port, const void *data, int size, int timeout, int flag)
{
  return FUN_00126864(self->unk26c, socket, to, port, data, size, timeout, flag);
}
