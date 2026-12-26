/* HSTMATCH module=hstp_trans_main.prx start=0x0019ff80 end=0x001a00e8 symbol=FUN_0019ff80 lang=c++ */
/* Clone of src/eboot/load_record_table_00193770.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (wip near miss loader_0019ff80 as hint); exact match verified; matching notes: ok is set only on the success path (a size mismatch returns 0 and still frees the buffer), and the array-new helper FUN_000008d8 takes the element ctor ADDRESS as a `void *` second parameter (`&DAT_0008ede8`); names and types await human review. */
extern int DAT_003eaa70;
extern int DAT_00388afc;
extern unsigned char DAT_00388c00;
extern char DAT_0008ede8;
extern "C" int FUN_0004cd8c(int, void *, int, int);
extern "C" void FUN_00011090(void *, void *, int);
extern "C" void *FUN_00000bcc(unsigned int);
extern "C" int FUN_00000a90(int);
extern "C" int FUN_000008d8(int, void *, int, int, int);
extern "C" void FUN_000104e0(int);

extern "C" int FUN_0019ff80(void) {
    int size;
    int count;
    int ok = 0;
    if (DAT_003eaa70 == 0) {
        int h = FUN_0004cd8c(DAT_00388afc, &size, 16, 1);
        if (h != 0) {
            FUN_00011090(&count, (void *)h, 4);
            if (size == count * 156 + 4) {
                int *p = (int *)FUN_00000bcc(8);
                if (p != 0) {
                    p[0] = 0;
                    p[1] = 0;
                }
                DAT_003eaa70 = (int)p;
                if (p != 0) {
                    int n = count;
                    int mem = FUN_00000a90(n * 156 + 16);
                    mem = FUN_000008d8(mem, &DAT_0008ede8, 0, 156, n);
                    ((int *)DAT_003eaa70)[1] = mem;
                    ((int *)DAT_003eaa70)[0] = count;
                    FUN_00011090((void *)((int *)DAT_003eaa70)[1], (void *)(h + 4), count * 156);
                    if (DAT_00388c00 != 0) {
                        DAT_00388c00 = 0;
                    }
                    ok = 1;
                }
            }
            if (h != 0) {
                FUN_000104e0(h);
            }
        }
    }
    return ok;
}
