/* HSTMATCH module=hstp_trans_main.prx start=0x00066ea4 end=0x00066eb4 symbol=FUN_00066ea4 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1gs) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */

struct Unk_00066ea4 {
    char pad0[0x4];
    float unk4;
};
int FUN_00066ea4(struct Unk_00066ea4 *param_1)
{
  return (int)param_1->unk4;
}
