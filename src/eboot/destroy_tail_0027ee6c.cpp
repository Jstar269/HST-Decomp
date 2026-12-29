/* HSTMATCH module=EBOOT.BIN start=0x0027ee6c end=0x0027eedc symbol=FUN_0027ee6c lang=c++ */
/* Clone of src/sharing_main/destroy_tail_002902e0.cpp (hstclone.py tag c1222b): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the callers of this function pass the empty tag as its third argument; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct TailElement0027ee6c {
    virtual void destroy(short mode);
    unsigned char unknown_04[36];
};

struct TailStorage0027ee6c {
    TailElement0027ee6c *data;
    unsigned size;
};

struct False {};

extern "C" void FUN_0027ee6c(TailStorage0027ee6c *storage, unsigned count, False)
{
    TailElement0027ee6c *end = storage->data + storage->size;
    storage->size -= count;
    for (; count != 0; --count) {
        --end;
        end->destroy(-1);
    }
}
