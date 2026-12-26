/* HSTMATCH module=hstp_trans_main.prx start=0x00199318 end=0x00199570 symbol=FUN_00199318 lang=c++ */
/* Clone of src/eboot/trans_error_code_0018cb38.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */
extern "C" void FUN_00199570(const char *fmt, ...);
extern "C" char DAT_003888b0[];
extern "C" char DAT_003888e4[];

/* Number of the save error a system code stands for (0 none or unknown). */
static inline int Translate(unsigned int code)
{
    int r = 0;
    switch (code) {
    case 0: /* no error */
        return r;
    case 0x80110301:
    case 0x80110381:
    case 0x80110341:
    case 0x801103c1:
    case 1:
    case 2:
        r = 1;
        break;
    case 0x80110302:
    case 0x80110382:
    case 0x80110342:
    case 0x801103c2:
        r = 2;
        break;
    case 0x80110383:
        r = 3;
        break;
    case 0x80110384:
    case 0x80110344:
        r = 4;
        break;
    case 0x80110305:
    case 0x80110385:
    case 0x80110345:
    case 0x801103c5:
        r = 5;
        break;
    case 0x80110306:
    case 0x80110386:
    case 0x801103c6:
        r = 6;
        break;
    case 0x80110307:
    case 0x80110347:
    case 0x801103c7:
        r = 7;
        break;
    case 0x80110308:
    case 0x80110388:
    case 0x80110348:
    case 0x801103c8:
        r = 8;
        break;
    case 0x8011030b:
    case 0x8011038b:
    case 0x8011034b:
    case 0x801103cb:
        r = 9;
        break;
    case 0x80110309:
        r = 10;
        break;
    default:
        FUN_00199570(DAT_003888b0, code);
        break;
    }
    return r;
}

/* SaveTask::TransErrorCode(): translates a system error code and logs it. */
extern "C" int FUN_00199318(unsigned int code)
{
    int r = Translate(code);
    FUN_00199570(DAT_003888e4, code, r);
    return r;
}
