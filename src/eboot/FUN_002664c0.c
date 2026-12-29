/* HSTMATCH module=EBOOT.BIN start=0x002664c0 end=0x002664cc symbol=FUN_002664c0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */

extern void FUN_0005f1e8();

struct Unk_002664c0 {
    char pad0[0x70];
    int *unk70;
};
void FUN_002664c0(struct Unk_002664c0 *param_1)
{
  FUN_0005f1e8(param_1->unk70,0);
}
