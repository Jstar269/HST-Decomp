/* HSTMATCH module=hstp_trans_main.prx start=0x00097368 end=0x00097520 symbol=FUN_00097368 lang=c++ rodata=0x002ceb4c */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s1, Sonnet 5.6); exact match verified; names and types await human review. */
extern "C" void FUN_0009733c(const char *, ...);
extern "C" const char DAT_00378dec[], DAT_00378e18[], DAT_00378e3c[];
extern "C" const char DAT_00378e48[], DAT_00378e60[], DAT_00378e68[], DAT_00378e80[], DAT_00378e88[], DAT_00378ea0[];
extern "C" const char DAT_00378ea8[], DAT_00378ec0[], DAT_00378ec4[], DAT_00378ee0[], DAT_00378ee8[];
extern "C" const char DAT_00378ef0[], DAT_00378f10[], DAT_00378f30[], DAT_00378f4c[];
extern "C" int FUN_000143b0(char *, const char *, ...);
extern "C" void FUN_00097368(int kind, int value, char *body, char *title, int flag)
{
    if (!(kind >= 0 && kind < 6)) {
        FUN_0009733c(DAT_00378dec, DAT_00378e18, DAT_00378e3c, 150);
        for (;;) {}
    }
    const char *head = 0;
    const char *tail = 0;
    switch (kind) {
    case 2:
        head = DAT_00378e48;
        tail = DAT_00378e60;
        break;
    case 0:
        head = DAT_00378e68;
        tail = DAT_00378e80;
        break;
    case 1:
        head = DAT_00378e88;
        tail = DAT_00378ea0;
        break;
    case 3:
        head = DAT_00378ea8;
        tail = DAT_00378ec0;
        break;
    case 4:
        head = DAT_00378ea8;
        tail = DAT_00378ec0;
        break;
    case 5:
        head = DAT_00378ec4;
        tail = DAT_00378ee0;
        break;
    }
    FUN_000143b0(title, DAT_00378ee8, head, value);
    if (flag) {
        switch (kind) {
        case 2:
            head = DAT_00378ef0;
            break;
        case 1:
            head = DAT_00378f10;
            break;
        case 3:
        case 4:
            head = DAT_00378f30;
            break;
        }
    }
    FUN_000143b0(body, DAT_00378f4c, head, value, tail, value);
}
