/* HSTMATCH module=EBOOT.BIN start=0x0003caf0 end=0x0003cb00 symbol=FUN_0003caf0 lang=c99 */
/* Clone of src/sharing_main/FUN_0003cb18.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the result of the callee is returned, as the callers use it; exact match verified; names and types await human review. */

struct BlockQueue;

extern unsigned int *FUN_0003d998(struct BlockQueue *queue, int kind, int arg);

struct Unk_0003caf0 {
    char pad0[0x81c];
    struct BlockQueue *queue;       /* 0x81c */
};

unsigned int *FUN_0003caf0(struct Unk_0003caf0 *self)
{
  return FUN_0003d998(self->queue, 0, 0);
}
