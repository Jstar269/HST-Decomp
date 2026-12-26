/* HSTMATCH module=hstp_trans_main.prx start=0x001bb56c end=0x001bbec0 symbol=__ct__10C_001bb56cFv lang=c++ */
/* Reconstruction by an AI agent: port of screen_group_ctor_001ade94.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Constructor of the group that owns the four menu screens: creates the main screen, the list screen, the result
   screen and the small dialog. The list screen and the dialog have inline constructors. */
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
inline void *operator new(unsigned int, void *at) { return at; }
extern "C" Helper *FUN_0010873c(Helper *helper);

static inline Helper *NewHelper()
{
    Helper *created = new Helper;
    if (created != 0)
        created = FUN_0010873c(created);
    return created;
}

struct MenuScreen {
    char data[0x404];
};

struct ResultScreen {
    char data[0x920];
};

struct ListScreen {
    Helper *helper;         /* 0x000 */
    Handle handles[10];     /* 0x004 */
    ItemSlot items[104];    /* 0x02c */
    TextSlot texts[50];     /* 0x84c */
    bool shown;             /* 0xaa4 */
    ListScreen()
    {
        helper = NewHelper();
        shown = false;
    }
};

struct DialogScreen {
    Helper *helper;         /* 0x00 */
    Handle handles[1];      /* 0x04 */
    ItemSlot items[1];      /* 0x08 */
    TextSlot texts[1];      /* 0x1c */
    DialogScreen() { helper = NewHelper(); }
};

extern "C" MenuScreen *FUN_001b6e14(MenuScreen *screen);
extern "C" ResultScreen *FUN_001b99f0(ResultScreen *screen);

struct C_001bb56c {
    virtual void Open();
    MenuScreen *menu;       /* 0x04 */
    ListScreen *list;       /* 0x08 */
    ResultScreen *result;   /* 0x0c */
    DialogScreen *dialog;   /* 0x10 */
    int unk14[2];
    int unk1c;              /* 0x1c */
    C_001bb56c();
};

C_001bb56c::C_001bb56c()
{
    MenuScreen *newMenu = new MenuScreen;
    if (newMenu != 0)
        newMenu = FUN_001b6e14(newMenu);
    menu = newMenu;
    void *listMemory = operator new(sizeof(ListScreen));
    list = new (listMemory) ListScreen;
    ResultScreen *newResult = new ResultScreen;
    if (newResult != 0)
        newResult = FUN_001b99f0(newResult);
    result = newResult;
    void *dialogMemory = operator new(sizeof(DialogScreen));
    dialog = new (dialogMemory) DialogScreen;
    unk1c = 0;
}
