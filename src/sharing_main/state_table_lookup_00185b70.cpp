/* HSTMATCH module=hstp_trans_main.prx start=0x00185b70 end=0x00185c10 symbol=FUN_00185b70 lang=c++ */
/* Clone of src/eboot/state_table_lookup_0017947c.cpp (hstclone.py tag c20s): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (tool not recorded); exact match verified; names and types await human review. */
struct Obj {
    char pad0[0x1e4];
    int **tab0;
    char pad1e8[0x1fc - 0x1e8];
    int **tab1;
    char pad200[0x208 - 0x200];
    int **tab2;
    char pad20c[0x5b8 - 0x20c];
    int state;
};
extern "C" int FUN_00185b70(Obj *o, int a, int n)
{
    int idx = a + n * 4;
    int r = 0;
    switch (o->state) {
    case 0:
        r = *o->tab0[idx];
        break;
    case 1:
        r = *o->tab1[idx];
        break;
    case 2:
        r = *o->tab2[idx];
        break;
    case 3:
        r = *o->tab2[idx];
        break;
    case 4:
        break;
    }
    return r;
}
