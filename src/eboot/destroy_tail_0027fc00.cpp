/* HSTMATCH module=EBOOT.BIN start=0x0027fc00 end=0x0027fc70 symbol=FUN_0027fc00 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: trailing empty tag inferred from frame size. */

struct TailElement0027fc00 {
    virtual void destroy(short mode);
    unsigned char unknown_04[36];
};

struct TailStorage0027fc00 {
    TailElement0027fc00 *data;
    unsigned size;
};

struct False {};

extern "C" void FUN_0027fc00(TailStorage0027fc00 *storage, unsigned count, False)
{
    TailElement0027fc00 *end = storage->data + storage->size;
    storage->size -= count;
    for (; count != 0; --count) {
        --end;
        end->destroy(-1);
    }
}
