/* HSTMATCH module=hstp_trans_main.prx start=0x0004f404 end=0x0004f5f0 symbol=FUN_0004f404 lang=c++ */
/* Clone of src/eboot/heap_block_free_0004ecbc.cpp: addresses substituted, assertions of this module added by an AI agent; exact match verified; names and types await human review. */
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
extern Block *DAT_003d4574; /* first block */
extern int DAT_003d4578; /* start of the area */
extern int DAT_003d457c; /* end of the area */
void FUN_00000a00(void *block); /* operator delete */
void FUN_000104e0(int address); /* free */
}
static inline bool InArea(int address)
{
    bool inside = false;
    if (!(DAT_003d4578 > address) && DAT_003d457c > address)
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
            DAT_003d4574 = block->next;
        FUN_00000a00(block);
    }
}

extern "C" {
void FUN_0004efe0(const char *, ...);
extern const char DAT_0037638c[], DAT_003763c8[]; /* the message and the file of an assertion */
extern const char DAT_003764e0[], DAT_00376504[], DAT_00376528[];
}
#define ASSERT(condition, text, line) \
    if (!(condition)) { FUN_0004efe0(DAT_0037638c, text, DAT_003763c8, line); for (;;) {} }

extern "C" void FUN_0004f404(int address)
{
    if (InArea(address)) {
        bool found = false;
        for (Block *block = DAT_003d4574; block; block = block->next) {
            if (block->start == address) {
                block->is_free = 1;
                Block *previous = block->previous;
                if (previous) {
                    ASSERT(previous->end == block->start, DAT_003764e0, 853);
                    if (previous->is_free) {
                        previous->end = block->end;
                        Remove(block);
                        block = previous;
                    }
                }
                Block *next = block->next;
                if (next) {
                    ASSERT(block->end == next->start, DAT_00376504, 867);
                    if (next->is_free) {
                        block->end = next->end;
                        Remove(next);
                    }
                }
                found = true;
                break;
            }
        }
        ASSERT(found, DAT_00376528, 882);
    } else {
        FUN_000104e0(address);
    }
}
