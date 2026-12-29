/* HSTMATCH module=EBOOT.BIN start=0x0018c8b8 end=0x0018c9f4 symbol=FUN_0018c8b8 lang=c99 data=0x002e0e3c */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the widget slots and their flag; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x002e0e3c-0x002e0e53) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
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

extern int DAT_002e0c50;
extern char DAT_002c23cc[];
extern char DAT_002c2438[];
extern char DAT_002c2474[];
extern char DAT_002c24bc[];
extern void FUN_00101048(MenuWidget *, char *, int *, int);
extern void FUN_001016f4(MenuWidget *, char *, int);
extern void FUN_00102824(MenuWidget *);
extern void FUN_00100de8(MenuWidget *, MenuWidget *);
extern void FUN_00103f74(Menu *);

/* Loads the common menu resources for both roots and parents the other widgets to the first. */
void FUN_0018c8b8(Menu *self)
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
    FUN_00101048(root, "data/menu/menu_common/", &DAT_002e0c50, 4);
    FUN_001016f4(root, DAT_002c23cc, 9);
    FUN_00102824(root);
    FUN_00100de8(*slotB, root);
    FUN_001016f4(*slotB, DAT_002c2438, 5);
    (*slotB)->unk12d = 0;
    FUN_00100de8(panelC, root);
    FUN_001016f4(panelC, DAT_002c2474, 6);
    FUN_00100de8(**slotD, root);
    FUN_001016f4(**slotD, DAT_002c24bc, 10);
    FUN_00101048(root2, "data/menu/menu_common/", &DAT_002e0c50, 4);
    FUN_001016f4(root2, DAT_002c23cc, 9);
    FUN_00103f74(self);
}
