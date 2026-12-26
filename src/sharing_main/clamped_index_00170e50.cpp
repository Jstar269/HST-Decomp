/* HSTMATCH module=hstp_trans_main.prx start=0x00170e50 end=0x00170ef0 symbol=FUN_00170e50 lang=c++ */
/* Clone of src/eboot/clamped_index_00164c60.cpp (hstclone.py tag c30): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); exact match verified; names and types await human review. */
/* Map the normalised position from 0x1646a0 (inverted, 1 - t) onto an index of the table behind 0x3ea850
   (count at +4) and clamp it to [global minimum 0x38796c, count - 2]. The clamp must take lo/hi by const
   reference (inline): that gives retail's second, separate load of the minimum for the return value.
   Names provisional. */
extern "C" float FUN_00170b24(void);
struct Table_00170e50 { void *data; unsigned count; };
extern "C" Table_00170e50 *DAT_003ea850;
extern "C" int DAT_0038796c;
inline unsigned Clamp_00170e50(int v, const int &lo, const unsigned &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}
extern "C" unsigned FUN_00170e50(void)
{
    float t = 1.0f - FUN_00170b24();
    unsigned n = DAT_003ea850->count;
    int idx = (int)(t * (float)(n - 1));
    return Clamp_00170e50(idx, DAT_0038796c, n - 2);
}
