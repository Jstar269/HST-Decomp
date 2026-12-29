/* HSTMATCH module=hstp_trans_main.prx start=0x00291074 end=0x002910e4 symbol=FUN_00291074 lang=c++ */
/* Clone of src/eboot/destroy_tail_0027fc00.cpp (hstclone.py tag c1222a): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the callers of this function pass the empty tag as its third argument; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct TailElement00291074 {
    virtual void destroy(short mode);
    unsigned char unknown_04[36];
};

struct TailStorage00291074 {
    TailElement00291074 *data;
    unsigned size;
};

struct False {};

extern "C" void FUN_00291074(TailStorage00291074 *storage, unsigned count, False)
{
    TailElement00291074 *end = storage->data + storage->size;
    storage->size -= count;
    for (; count != 0; --count) {
        --end;
        end->destroy(-1);
    }
}
