/* HSTMATCH module=EBOOT.BIN start=0x0004ecbc end=0x0004ee14 symbol=FUN_0004ecbc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane dsn8); exact match verified; names and types await human review. */
/* Frees a block of the fixed memory area: marks it as free and joins it with free neighbours. An address outside
   the area goes to the ordinary free. */
#pragma inline_depth(8)
struct Block {
    Block *previous;        /* 0x00 */
    Block *next;            /* 0x04 */
    unsigned char is_free;  /* 0x08 */
    char pad09[3];
    unsigned start;         /* 0x0c */
    unsigned end;           /* 0x10 */
};
extern "C" {
extern Block *DAT_0032b234; /* first block */
extern int DAT_0032b238; /* start of the area */
extern int DAT_0032b23c; /* end of the area */
void FUN_00000a00(void *block); /* operator delete */
void FUN_000104e0(int address); /* free */
}
static inline bool InArea(int address)
{
    bool inside = false;
    if (!(DAT_0032b238 > address) && DAT_0032b23c > address)
        inside = true;
    return inside;
}
static inline void Remove(Block *block)
{
    if (block) {
        if (block->next)
            block->next->previous = block->previous;
        if (block->previous)
            block->previous->next = block->next;
        else
            DAT_0032b234 = block->next;
        FUN_00000a00(block);
    }
}

extern "C" void FUN_0004ecbc(int address)
{
    if (InArea(address)) {
        for (Block *block = DAT_0032b234; block; block = block->next) {
            if (block->start == address) {
                block->is_free = 1;
                Block *previous = block->previous;
                if (previous && previous->is_free) {
                    previous->end = block->end;
                    Remove(block);
                    block = previous;
                }
                Block *next = block->next;
                if (next && next->is_free) {
                    block->end = next->end;
                    Remove(next);
                }
                break;
            }
        }
    } else {
        FUN_000104e0(address);
    }
}
