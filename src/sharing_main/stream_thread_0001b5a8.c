/* HSTMATCH module=hstp_trans_main.prx start=0x0001b5a8 end=0x0001b6b4 symbol=FUN_0001b5a8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s21, Claude Opus 5.6, medium); exact match verified; names and types await human review. */
extern int DAT_00374f8c;
extern int DAT_003b7e9c;
extern unsigned char DAT_003b7ea4;
extern unsigned int DAT_003b7ea8;
extern char *DAT_003b7eac;
extern const char DAT_00374f90[], DAT_00374fbc[], DAT_00374fc4[];
extern void FUN_0001b6b4(const char *file, const char *expression, const char *text, int line);
extern int FUN_002c7500(int file, void *data, unsigned int size);
extern int FUN_002c7518(int file);

/* reads the rest of the file in blocks of at most 128 KiB */
void FUN_0001b5a8(void)
{
    while (DAT_003b7ea8 != 0 && DAT_003b7ea4 == 0) {
        unsigned int size = DAT_003b7ea8;
        int done;

        size = size <= 0x20000 ? size : 0x20000;
        done = FUN_002c7500(DAT_00374f8c, DAT_003b7eac + DAT_003b7e9c, size);
        if (done == size) {
            DAT_003b7ea8 -= done;
            DAT_003b7e9c += done;
        } else {
            FUN_0001b6b4(DAT_00374f90, DAT_00374fbc, DAT_00374fc4, 181);
            for (;;)
                ;
        }
    }
    FUN_002c7518(DAT_00374f8c);
    DAT_00374f8c = -1;
    if (DAT_003b7ea4 == 0)
        DAT_003b7e9c = 0x7fffffff;
}
