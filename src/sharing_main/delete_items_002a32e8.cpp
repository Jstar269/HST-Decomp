/* HSTMATCH module=hstp_trans_main.prx start=0x002a32e8 end=0x002a334c symbol=FUN_002a32e8 lang=c++ */
/* Clone of src/eboot/delete_items_00291cdc.cpp (hstclone.py tag u5fr1s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): walk the seven item pointers, and by an AI agent (Claude Code, claude-opus-5-6): index the array in the loop; exact match verified; names and types await human review. */
struct VC_0 { virtual ~VC_0(); };

struct Obj {
    char pad_00[0x18];
    VC_0 *items[7];
};

extern "C" void FUN_002a32e8(struct Obj *param_1)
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
