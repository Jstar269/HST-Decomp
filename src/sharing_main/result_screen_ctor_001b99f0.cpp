/* HSTMATCH module=hstp_trans_main.prx start=0x001b99f0 end=0x001b9fd8 symbol=__ct__12ResultScreenFv lang=c++ */
/* Reconstruction by an AI agent: port of result_screen_ctor_001ac388.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Constructor of a result screen: every item slot of the four member arrays starts out empty, then the 84-byte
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
extern "C" Helper *FUN_0010873c(Helper *helper);

struct ResultScreen {
    Helper *helper;         /* 0x000 */
    Handle handles[8];      /* 0x004 */
    ItemSlot items[106];    /* 0x024 */
    TextSlot texts[13];     /* 0x86c */
    TextSlot captions[1];   /* 0x908 */
    int unk914[3];          /* 0x914 */
    ResultScreen();
};

ResultScreen::ResultScreen()
{
    Helper *created = new Helper;
    if (created != 0)
        created = FUN_0010873c(created);
    helper = created;
}
