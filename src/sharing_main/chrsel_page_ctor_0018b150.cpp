/* HSTMATCH module=hstp_trans_main.prx start=0x0018b150 end=0x0018c540 symbol=__ct__10ChrSelPageFv lang=c++ data=0x00387e68 */
/* Reconstruction by an AI agent: port of chrsel_page_ctor_0017ea5c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Constructor of the character select page: clears its slots, finds the scene it belongs to and creates the four small
   pictures ("PreR") that show the player's own characters. */
#define HST_SHARING_MAIN
#include "hst/chrsel_page.h"

/* Scene of the page's own nodes (hst/node_item.h). */
struct PageScene {
    char pad00[0x54];
};

extern "C" {
extern void *DAT_003e1a08;
extern void *DAT_003f344c;
int FUN_000143b0(char *, const char *, ...);
PageScene *FUN_0010873c(void *);
void *FUN_0004eaf8(int *, int *, int, int, int, int);
PagePicture *FUN_00051964(void *, const char *, void *, int);
void FUN_00051d38(PagePicture *, float);
void *FUN_0008f108(void *, int);
void *FUN_001dbed4(void *);
}

enum { PICTURE_BYTES = 0x48, PICTURE_SIZE = 64 };

void *operator new(unsigned);

static inline PageScene *NewScene(void)
{
    PageScene *scene = (PageScene *)operator new(sizeof(PageScene));
    if (scene != 0)
        scene = FUN_0010873c(scene);
    return scene;
}

static inline PagePicture *NewPicture(const char *name, void *pixels)
{
    PagePicture *picture = (PagePicture *)operator new(PICTURE_BYTES);
    if (picture != 0)
        picture = FUN_00051964(picture, name, pixels, 0);
    return picture;
}

ChrSelPage::ChrSelPage()
{
    scene = NewScene();
    dressLayout = 0;
    unk2864 = 0;
    unk1f44 = false;
    unk000c = false;
    unk000d = false;
    unk1f45 = false;
    unk1184 = 0;
    unk1250 = false;
    plates = 0;
    shades = 0;
    chipCount = 0;
    unk2a28 = 0;
    heads = 0;
    headsBefore = 0;
    bodies = 0;
    bodiesBefore = 0;
    accessories = 0;
    frames = 0;
    plateLayer = 0;
    shadeLayer = 0;
    headLayer = 0;
    bodyLayer = 0;
    accessoryLayer = 0;
    frameLayer = 0;
    owner = 0;
    if (DAT_003e1a08 != 0)
        owner = FUN_0008f108(DAT_003e1a08, 0);
    else if (DAT_003f344c != 0)
        owner = FUN_001dbed4(DAT_003f344c);
    unk0004 = 0;
    unk2a18 = 0;
    unk2a1c = 0;
    unk2a20 = 0;
    unk1740 = 0;

    int width = 0;
    int height = 0;
    for (int i = 0; i < PAGE_PICTURES; i++) {
        char name[64];
        FUN_000143b0(name, "PreR%02d", i);
        void *pixels = FUN_0004eaf8(&width, &height, 1, 0, PICTURE_SIZE, PICTURE_SIZE);
        picture[i] = NewPicture(name, pixels);
        FUN_00051d38(picture[i], 2200.0f);
    }
}
