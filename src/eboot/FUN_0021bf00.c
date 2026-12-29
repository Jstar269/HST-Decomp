/* HSTMATCH module=EBOOT.BIN start=0x0021bf00 end=0x0021bf24 symbol=FUN_0021bf00 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */

struct Unk_0021bf00 {
    char pad0[0xe0];
    float unke0;
    float unke4;
};
/* Stores a screen position (x, y) minus a fixed offset into the object. */
void FUN_0021bf00(float x,float y,struct Unk_0021bf00 *obj)
{
  obj->unke0 = x - 150.0f;
  obj->unke4 = y - 200.0f;
}
