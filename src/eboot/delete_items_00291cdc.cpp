/* HSTMATCH module=EBOOT.BIN start=0x00291cdc end=0x00291d40 symbol=FUN_00291cdc lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a5); corrected by an AI agent (Codex, gpt-6.3-astra): walk the seven item pointers, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
struct VC_0 { virtual ~VC_0(); };

struct Obj {
    char pad_00[0x18];
    VC_0 *items[7];
};

extern "C" void FUN_00291cdc(struct Obj *param_1)
{
    int i;
    for (i = 0; i < 7; i++) {
        VC_0 *item = param_1->items[i];
        if (item != 0) {
            delete item;
            param_1->items[i] = 0;
        }
    }
}
