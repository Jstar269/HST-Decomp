/* HSTMATCH module=EBOOT.BIN start=0x0003cb08 end=0x0003cb18 symbol=FUN_0003cb08 lang=c99 */
/* Clone of src/sharing_main/FUN_0003cb18.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the result of the callee is returned, as in that source; exact match verified; names and types await human review. */

struct BlockQueue;

extern unsigned int *FUN_0003d228(struct BlockQueue *queue, int kind, int arg);

struct Unk_0003cb08 {
    char pad0[0x81c];
    struct BlockQueue *queue;       /* 0x81c */
};

unsigned int *FUN_0003cb08(struct Unk_0003cb08 *self)
{
  return FUN_0003d228(self->queue, 0, 0);
}
