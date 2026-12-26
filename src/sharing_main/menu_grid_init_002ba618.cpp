/* HSTMATCH module=hstp_trans_main.prx start=0x002ba618 end=0x002ba7fc symbol=FUN_002ba618 lang=c++ */
/* Clone of src/eboot/menu_grid_init_002aae5c.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8); exact match verified; names and types await human review. */
#pragma inline_depth(8)
/* Lays out the menu: makes the missing page slots and gives every cell of the 5 x 26 grid its text buffer. */
void *operator new(unsigned size);
struct Label_000934c8 {
    char pad[0xe0];
};
extern "C" Label_000934c8 *FUN_000934c8(Label_000934c8 *label);
extern "C" void FUN_000938e0(Label_000934c8 *label, int limit);
struct Slot {
    Label_000934c8 *label; /* 0x00 */
    int f04;
    int f08;
    int f0c;
    int entry;             /* 0x10 */
    int index;             /* 0x14 */
    unsigned char many;    /* 0x18 */
    unsigned char active;  /* 0x19 */
    unsigned char done;    /* 0x1a */
    int f1c;
};
inline Label_000934c8 *MakeLabel()
{
    Label_000934c8 *label = (Label_000934c8 *)operator new(sizeof(Label_000934c8));
    if (label != 0)
        label = FUN_000934c8(label);
    return label;
}
inline Slot *InitSlot(Slot *const slot)
{
    slot->label = 0;
    slot->f04 = 0;
    slot->f08 = 0;
    slot->f0c = 0;
    slot->entry = 0;
    slot->active = 0;
    slot->done = 1;
    slot->index = 0;
    slot->many = 0;
    slot->f1c = 0;
    slot->label = MakeLabel();
    FUN_000938e0(slot->label, -1);
    return slot;
}
inline Slot *MakeSlot()
{
    Slot *slot = (Slot *)operator new(sizeof(Slot));
    if (slot != 0)
        slot = InitSlot(slot);
    return slot;
}
struct Text {
    char pad[0xf8];
    char *string;          /* 0xf8 */
    char padfc[0x138 - 0xfc];
    int owned;             /* 0x138 */
};
extern "C" {
extern char DAT_003a9b2c[];
void FUN_000143b0(char *to, const char *from);
void FUN_00113a50(Text *text);
}
struct Grid {
    char pad[0xd8];
    int columns;           /* 0xd8 */
    int rows;              /* 0xdc */
};
struct Cell {
    char flag;
    char string[63];
};
struct Menu {
    char pad[0xdb0];
    Text *header[26];      /* 0x0db0 */
    Text *text[5][26];     /* 0x0e18 */
    char pad1020[0x1038 - 0x1020];
    Grid *grid;            /* 0x1038 */
    Cell cell[5][26];      /* 0x103c */
    char pad30bc[0x30c8 - 0x30bc];
    int first;             /* 0x30c8 */
    int cursor;            /* 0x30cc */
    int columns;           /* 0x30d0 */
    char pad30d4[0x3104 - 0x30d4];
    Slot *slot[4];         /* 0x3104 */

    void Bind(int row, int column)
    {
        FUN_000143b0(cell[row][column].string, DAT_003a9b2c);
        Text *t = text[row][column];
        t->string = cell[row][column].string;
        t->owned = 1;
        FUN_00113a50(t);
    }
};
extern "C" void FUN_002ba7fc(Menu *menu);
extern "C" void FUN_002b88d0(Menu *menu, int mode, int flag);

extern "C" void FUN_002ba618(Menu *self)
{
    self->first = 0;
    self->cursor = 0;
    self->columns = 13;
    Grid *grid = self->grid;
    grid->columns = 13;
    grid->rows = 5;
    FUN_002ba7fc(self);
    for (int i = 0; i < 4; i++) {
        if (self->slot[i] == 0)
            self->slot[i] = MakeSlot();
    }
    for (int row = 0; row < 5; row++) {
        for (int column = 0; column < 26; column++) {
            if (self->text[row][column] != 0) {
                self->Bind(row, column);
            } else if (row == 0 && self->header[column] != 0) {
                self->text[row][column] = self->header[column];
                self->Bind(row, column);
            }
        }
    }
    FUN_002b88d0(self, 0, 0);
}
