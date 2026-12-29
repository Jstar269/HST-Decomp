/* HSTMATCH module=hstp_trans_main.prx start=0x0003cb18 end=0x0003cb28 symbol=FUN_0003cb18 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the result of the callee is returned, as the callers use it; exact match verified; names and types await human review. */

struct BlockQueue;

extern unsigned int *FUN_0003d9c0(struct BlockQueue *queue, int kind, int arg);

struct Unk_0003cb18 {
    char pad0[0x81c];
    struct BlockQueue *queue;       /* 0x81c */
};

unsigned int *FUN_0003cb18(struct Unk_0003cb18 *self)
{
  return FUN_0003d9c0(self->queue, 0, 0);
}
