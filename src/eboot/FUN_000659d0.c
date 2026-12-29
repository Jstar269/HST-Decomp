/* HSTMATCH module=EBOOT.BIN start=0x000659d0 end=0x000659dc symbol=FUN_000659d0 lang=c99 */
/* Clone of src/sharing_main/FUN_00066e24.c (hstclone.py tag u1ae): addresses substituted; exact match verified; names and types await human review. */

struct Unk_000659d0 {
    char pad0[0x4];
    int unk4;
};
float FUN_000659d0(struct Unk_000659d0 *param_1)
{
  return (float)param_1->unk4;
}
