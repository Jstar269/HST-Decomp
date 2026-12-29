/* HSTMATCH module=hstp_trans_main.prx start=0x0026fe28 end=0x0026feec symbol=FUN_0026fe28 lang=c99 */
/* Clone of src/eboot/setup_pair_mode_views_0025f000.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (external matching lane); exact match verified; names and types await human review. */
/* Derived from a generated candidate (tag: a7) */
extern unsigned char DAT_003eaaf6;

typedef struct PairScreen {
    char pad0[0x64];
    unsigned char enabled;   /* 0x64 */
    unsigned char altFlag;   /* 0x65 */
    char pad66[0x7c - 0x66];
    void *viewA;             /* 0x7c */
    void *viewB;             /* 0x80 */
    char pad84[4];
    void *viewC;             /* 0x88 */
    void *viewD;             /* 0x8c */
} PairScreen;

extern void FUN_00105470(void *, int);

void FUN_0026fe28(PairScreen *screen, int visible)
{
    if (screen->enabled != 0 && (screen->altFlag == 0 || DAT_003eaaf6 != 0)) {
        FUN_00105470(screen->viewA, 1);
        FUN_00105470(screen->viewB, 1);
        FUN_00105470(screen->viewC, 1);
        FUN_00105470(screen->viewD, 1);
    } else {
        if (screen->altFlag != 0) {
            FUN_00105470(screen->viewA, 0);
            FUN_00105470(screen->viewB, 0);
        }
        FUN_00105470(screen->viewC, visible);
        FUN_00105470(screen->viewD, visible);
    }
}
