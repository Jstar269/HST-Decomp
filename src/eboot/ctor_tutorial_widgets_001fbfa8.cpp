/* HSTMATCH module=EBOOT.BIN start=0x001fbfa8 end=0x001fc170 symbol=__ct__12TutorialPaneFv lang=c++ data=0x002eefd8 */
/* Reconstruction by an AI agent from the disassembly (structure taken from the sibling constructors ctor_two_tables_000f13e8.cpp and ctor_two_tables_000ee6d4.cpp); readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor with plain arrays; exact match verified; names and types await human review. Data: its string literals (2 strings, 0x002eefd8-0x002ef019) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/layout_pane.h"

enum { TUTORIAL_PAGES = 3, TUTORIAL_LAYERS = 3, TUTORIAL_ELEMENTS = 8, MOVIE_SIZE = 0x48 };

/* The tutorial pane: a picture for every page over the elements of the layout. */
struct TutorialPane : B_00102e38 {
    TutorialPane();
    virtual ~TutorialPane();

    Pane *layer[TUTORIAL_LAYERS];           /* 0x54 */
    Element *element[TUTORIAL_ELEMENTS];    /* 0x60 */
    Movie *page[TUTORIAL_PAGES];            /* 0x80 one per tutorial_%03d */
    int unk8c;                              /* 0x8c */
    bool unk90;                             /* 0x90 */
};

extern "C" {
extern float DAT_002eedb8;
extern const char *DAT_002eef20[TUTORIAL_LAYERS];
extern ElementDef DAT_002eef78[TUTORIAL_ELEMENTS];
void FUN_00104118(TutorialPane *, const char *, int);
void FUN_00103540(TutorialPane *, float);
int FUN_000143b0(char *, const char *, ...);
void *FUN_00000bcc(int);
Movie *FUN_00050fc0(void *);
void FUN_000511c4(Movie *, const char *, int);
void FUN_00051398(Movie *, float);
void FUN_000ffb3c(Element *, int);
Pane *FUN_001039d8(TutorialPane *, const char *, int);
Element *FUN_001026b8(Pane *, const char *);
}

/* Loads the tutorial layout, builds the pictures of the three pages and finds the layers and elements. */
TutorialPane::TutorialPane()
{
    char name[256];

    FUN_00104118(this, "data/menu/tutorial/tutorial.lay", 0);
    FUN_00103540(this, DAT_002eedb8);
    page[0] = 0;
    page[1] = 0;
    page[2] = 0;
    for (int i = 0; i < TUTORIAL_PAGES; i++) {
        FUN_000143b0(name, "data/menu/tutorial/tutorial_%03d", i + 1);
        void *mem = FUN_00000bcc(MOVIE_SIZE);
        Movie *movie = (Movie *)mem;
        if (mem != 0)
            movie = FUN_00050fc0(mem);
        page[i] = movie;
        FUN_000511c4(movie, name, 0);
        FUN_00051398(page[i], 100.0f + DAT_002eedb8);
    }
    for (int i = 0; i < TUTORIAL_LAYERS; i++) {
        (layer[i] = FUN_001039d8(this, DAT_002eef20[i], 0))->SetPriority(-2);
    }
    for (int i = 0; i < TUTORIAL_ELEMENTS; i++) {
        ElementDef *def = &DAT_002eef78[i];
        Element *found = FUN_001026b8(layer[def->layer], def->name);
        element[i] = found;
        if (found != 0)
            def->frame = found->frame;
    }
    FUN_000ffb3c(element[6], 1);
    FUN_000ffb3c(element[2], 1);
    FUN_000ffb3c(element[5], 1);
    unk8c = 0;
    unk90 = true;
}
