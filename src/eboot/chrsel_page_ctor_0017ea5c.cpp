/* HSTMATCH module=EBOOT.BIN start=0x0017ea5c end=0x0017fe4c symbol=__ct__10ChrSelPageFv lang=c++ data=0x002e0830 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Constructor of the character select page: clears its slots, finds the scene it belongs to and creates the four small
   pictures ("PreR") that show the player's own characters. */
#include "hst/chrsel_page.h"

/* Scene of the page's own nodes (hst/node_item.h). */
struct PageScene {
    char pad00[0x54];
};

extern "C" {
extern void *DAT_003386c8;
extern void *DAT_0034a114;
int FUN_000143b0(char *, const char *, ...);
PageScene *FUN_00102e38(void *);
void *FUN_0004e780(int *, int *, int, int, int, int);
PagePicture *FUN_00051050(void *, const char *, void *, int);
void FUN_00051398(PagePicture *, float);
void *FUN_0008d970(void *, int);
void *FUN_001cd7f8(void *);
}

enum { PICTURE_BYTES = 0x48, PICTURE_SIZE = 64 };

void *operator new(unsigned);

static inline PageScene *NewScene(void)
{
    PageScene *scene = (PageScene *)operator new(sizeof(PageScene));
    if (scene != 0)
        scene = FUN_00102e38(scene);
    return scene;
}

static inline PagePicture *NewPicture(const char *name, void *pixels)
{
    PagePicture *picture = (PagePicture *)operator new(PICTURE_BYTES);
    if (picture != 0)
        picture = FUN_00051050(picture, name, pixels, 0);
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
    if (DAT_003386c8 != 0)
        owner = FUN_0008d970(DAT_003386c8, 0);
    else if (DAT_0034a114 != 0)
        owner = FUN_001cd7f8(DAT_0034a114);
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
        void *pixels = FUN_0004e780(&width, &height, 1, 0, PICTURE_SIZE, PICTURE_SIZE);
        picture[i] = NewPicture(name, pixels);
        FUN_00051398(picture[i], 2200.0f);
    }
}
