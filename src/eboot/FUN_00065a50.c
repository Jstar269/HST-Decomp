/* HSTMATCH module=EBOOT.BIN start=0x00065a50 end=0x00065a60 symbol=FUN_00065a50 lang=c99 */
/* Clone of src/sharing_main/FUN_00066ea4.c (hstclone.py tag u1ae): addresses substituted; exact match verified; names and types await human review. */

struct Unk_00065a50 {
    char pad0[0x4];
    float unk4;
};
int FUN_00065a50(struct Unk_00065a50 *param_1)
{
  return (int)param_1->unk4;
}
