/* HSTMATCH module=EBOOT.BIN start=0x00199b40 end=0x00199b48 symbol=FUN_00199b40 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */

extern void FUN_0019953c();

struct Unk_00199b40 {
    char pad0[0x3c];
    int unk3c;
};
void FUN_00199b40(struct Unk_00199b40 *param_1)
{
  FUN_0019953c(param_1->unk3c);
}
