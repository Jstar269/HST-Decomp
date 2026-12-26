/* HSTMATCH module=hstp_trans_main.prx start=0x001c9340 end=0x001c9440 symbol=FUN_001c9340 lang=c99 rodata=0x002d6770 */
/* Reconstruction by an AI agent: port of switch_dispatch_001bb5f8_run.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern int DAT_003eaae0;
extern const char DAT_00391910[];
extern const char DAT_0039193c[];
extern const char DAT_00391964[];
extern void FUN_001c9440(const char *, ...);
extern void FUN_002c7bf8(int, int);
void FUN_001c9388(int kind);

void FUN_001c9340(int x)
{
    int v = 0;

    switch (x) {
    case 1: v = 0; break;
    case 2: v = 2; break;
    case 3: v = 3; break;
    default: break;
    }
    FUN_001c9388(v);
}

void FUN_001c9388(int kind)
{
    int code;
    if (!(0 <= kind && kind < 12)) {
        FUN_001c9440(DAT_00391910, DAT_0039193c, DAT_00391964, 96);
        for (;;) {
        }
    }
    DAT_003eaae0 = kind;
    code = 1;
    switch (kind) {
    case 0:
    case 1:
        code = 1;
        break;
    case 2:
        code = 2;
        break;
    case 3:
        code = 3;
        break;
    case 4:
        code = 4;
        break;
    case 5:
        code = 5;
        break;
    case 6:
    case 7:
    case 8:
        break;
    case 9:
        code = 9;
        break;
    case 10:
        code = 10;
        break;
    }
    FUN_002c7bf8(code, 1);
}
