/* HSTMATCH module=EBOOT.BIN start=0x001a9848 end=0x001a9e34 symbol=__ct__10MenuScreenFv lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Constructor of a menu screen: every item slot of the four member arrays starts out empty, then the 84-byte
   helper object is created. */
struct Handle {
    void *ptr;
    Handle() : ptr(0) {}
};

struct ItemSlot {
    void *item;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    ItemSlot() : item(0), unk04(0), unk08(0), unk0c(0), unk10(0) {}
};

struct TextSlot {
    void *text;
    int unk04;
    int unk08;
    TextSlot() : text(0), unk04(0), unk08(0) {}
};

struct Helper {
    int data[21];
};

void *operator new(unsigned int);
extern "C" Helper *FUN_00102e38(Helper *helper);

struct MenuScreen {
    Helper *helper;         /* 0x000 */
    Handle handles[7];      /* 0x004 */
    ItemSlot items[47];     /* 0x020 */
    TextSlot texts[3];      /* 0x3cc */
    TextSlot captions[1];   /* 0x3f0 */
    char pad3fc[4];
    int unk400;             /* 0x400 */
    MenuScreen();
};

MenuScreen::MenuScreen()
{
    Helper *created = new Helper;
    if (created != 0)
        created = FUN_00102e38(created);
    helper = created;
    unk400 = 0;
}
