/* HSTMATCH module=hstp_trans_main.prx start=0x00199098 end=0x001991d4 symbol=FUN_00199098 lang=c99 data=0x00388518 */
/* Clone of src/eboot/menu_setup_0018c8b8.c (hstclone.py tag c21sn1s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the widget slots and their flag; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x00388518-0x0038852f) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
typedef struct MenuWidget {
    char pad00[0x12d];
    char unk12d;
} MenuWidget;

typedef struct Menu {
    char pad0[0x54];
    MenuWidget *root;           /* 0x54 */
    MenuWidget **slotB;         /* 0x58 */
    MenuWidget *panelC;         /* 0x5c */
    MenuWidget *root2;          /* 0x60 */
    MenuWidget ***slotD;        /* 0x64 */
} Menu;

extern int DAT_0038832c;
extern char DAT_002d28cc[];
extern char DAT_002d2938[];
extern char DAT_002d2974[];
extern char DAT_002d29bc[];
extern void FUN_00106984(MenuWidget *, char *, int *, int);
extern void FUN_001070cc(MenuWidget *, char *, int);
extern void FUN_00108290(MenuWidget *);
extern void FUN_001066f0(MenuWidget *, MenuWidget *);
extern void FUN_001098a0(Menu *);

/* Loads the common menu resources for both roots and parents the other widgets to the first. */
void FUN_00199098(Menu *self)
{
    MenuWidget *root;
    MenuWidget **slotB;
    MenuWidget *panelC;
    MenuWidget ***slotD;
    MenuWidget *root2;
    root = self->root;
    slotB = self->slotB;
    panelC = self->panelC;
    slotD = self->slotD;
    root2 = self->root2;
    FUN_00106984(root, "data/menu/menu_common/", &DAT_0038832c, 4);
    FUN_001070cc(root, DAT_002d28cc, 9);
    FUN_00108290(root);
    FUN_001066f0(*slotB, root);
    FUN_001070cc(*slotB, DAT_002d2938, 5);
    (*slotB)->unk12d = 0;
    FUN_001066f0(panelC, root);
    FUN_001070cc(panelC, DAT_002d2974, 6);
    FUN_001066f0(**slotD, root);
    FUN_001070cc(**slotD, DAT_002d29bc, 10);
    FUN_00106984(root2, "data/menu/menu_common/", &DAT_0038832c, 4);
    FUN_001070cc(root2, DAT_002d28cc, 9);
    FUN_001098a0(self);
}
