/* HSTMATCH module=EBOOT.BIN start=0x000480f4 end=0x00048258 symbol=FUN_000480f4 lang=c99 */
/* Reconstruction by an AI agent: port of gpu_init_00048250.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern void FUN_0000449c(), FUN_000045d8(), FUN_00004c3c(), FUN_0000503c(), FUN_000050b0(), FUN_00005104(), FUN_000051b8();
extern void FUN_0000527c(), FUN_000052b8(), FUN_00005258(), FUN_0000521c(), FUN_000051f4(), FUN_0000515c(), FUN_00005180();
extern void FUN_00005170(), FUN_00005190(), FUN_00004f60(int, int), FUN_00005b34(), FUN_00048258(), FUN_00061e8c();
extern unsigned FUN_00004f44();

extern void FUN_000480a4();

extern unsigned char DAT_002d0224;
extern int DAT_0032b24c;
extern unsigned char DAT_0030ffc0;
void FUN_000480f4(void)
{
    FUN_0000449c();
    FUN_000045d8(0, &DAT_0030ffc0, 0x1000);
    FUN_00004c3c(1, 0, 0x200);
    FUN_0000503c(0x1e0, 0x110, 0x44000, 0x200);
    FUN_000050b0(0x88000, 0x200);
    FUN_00005104(6);
    DAT_0032b24c = 1;
    FUN_000051b8(0x710, 0x778);
    FUN_0000527c(0, 0, 0x1e0, 0x110);
    FUN_00005104(2);
    FUN_00005104(10);
    FUN_00005104(8);
    FUN_000052b8(0, 2, 3, 0, 0);
    FUN_00005104(4);
    FUN_00005258(7);
    FUN_00005104(1);
    FUN_0000521c(6, 0, 0xff);
    FUN_00005104(0);
    FUN_000051f4(1);
    FUN_0000515c(0);
    FUN_00005180(0);
    FUN_00005170(0);
    FUN_00005190(0x17);
    FUN_00004f44();

    FUN_00004f60(0, 0);

    FUN_00005b34(0, FUN_000480a4, 0);
    DAT_002d0224 = 1;
    FUN_00048258();
    FUN_00061e8c();
}
