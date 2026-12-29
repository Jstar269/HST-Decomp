/* HSTMATCH module=hstp_trans_main.prx start=0x002902e0 end=0x00290350 symbol=FUN_002902e0 lang=c++ */
/* Clone of src/eboot/destroy_tail_0027fc00.cpp (hstclone.py tag c1222a): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the callers of this function pass the empty tag as its third argument; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct TailElement002902e0 {
    virtual void destroy(short mode);
    unsigned char unknown_04[36];
};

struct TailStorage002902e0 {
    TailElement002902e0 *data;
    unsigned size;
};

struct False {};

extern "C" void FUN_002902e0(TailStorage002902e0 *storage, unsigned count, False)
{
    TailElement002902e0 *end = storage->data + storage->size;
    storage->size -= count;
    for (; count != 0; --count) {
        --end;
        end->destroy(-1);
    }
}
