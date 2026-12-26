/* HSTMATCH module=hstp_trans_main.prx start=0x001db6a8 end=0x001db7c8 symbol=FUN_001db6a8 lang=c99 */
/* Clone of src/eboot/menu_select_001ccf40.c (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (external matching lane); exact match verified; names and types await human review. */
/* Ghidra pseudocode (wip near miss near_miss_001db6a8, lane u6fr1-0) corrected by an AI agent: `sub` declared first and assigned late, `iVar2 = -1` declared after the first calls, case 8 stores iVar2 before c4/c8, `iVar2 >= 0`; exact match verified; names and types await human review. */

extern int DAT_00391f44;
extern char DAT_003f3438;
extern void FUN_001d06dc(void *);
extern void FUN_001dbf68(void *, int, int);
extern void FUN_0023c530(int);
extern void FUN_0023ce38(void *, int);
extern void *FUN_0023ce60(void);
extern void FUN_0028ae60(int);
extern void FUN_002bf77c(void);

struct Sub {
    char pad0[248];
    int f_f8;
    int f_fc;
    int f_100;
    char f_104;
};

struct Obj {
    char pad0[196];
    int f_c4;
    int f_c8;
    int f_cc;
    char padc0[348 - 208];
    struct Sub *sub;
};

void FUN_001db6a8(struct Obj *param_1)
{
    struct Sub *sub;
    FUN_0023c530(param_1->f_cc);
    FUN_0028ae60((param_1->f_cc + 1) * 10);
    DAT_003f3438 = 1;
    int iVar2 = -1;

    switch (param_1->f_cc + 1) {
    case 8:
        iVar2 = 0;
        param_1->f_c4 = 5;
        param_1->f_c8 = 0;
        break;
    case 9:
        param_1->f_c4 = 5;
        iVar2 = 1;
        param_1->f_c8 = 0;
        break;
    }

    if (iVar2 != -1) {
        FUN_0023ce38(FUN_0023ce60(), iVar2);
    }
    sub = param_1->sub;

    if (iVar2 >= 0) {
        sub->f_f8 = iVar2;
        sub->f_fc = DAT_00391f44;
        sub->f_100 = 11;
        sub->f_104 = iVar2 >= 0;
        FUN_002bf77c();
        FUN_001dbf68(sub, 12, 1);
    } else {
        FUN_001dbf68(sub, 11, 1);
    }
    FUN_001d06dc(sub);
}
// near miss from lane u6fr1-0 (unreviewed)
