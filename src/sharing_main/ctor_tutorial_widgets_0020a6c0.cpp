/* HSTMATCH module=hstp_trans_main.prx start=0x0020a6c0 end=0x0020a888 symbol=__ct__12TutorialPaneFv lang=c++ data=0x00397014 */
/* Reconstruction by an AI agent from the disassembly (structure taken from the sibling constructors ctor_two_tables_000f13e8.cpp and ctor_two_tables_000ee6d4.cpp); readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor with plain arrays; exact match verified; names and types await human review. Data: its string literals (2 strings, 0x00397014-0x00397055) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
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
extern float DAT_00396df4;
extern const char *DAT_00396f5c[TUTORIAL_LAYERS];
extern ElementDef DAT_00396fb4[TUTORIAL_ELEMENTS];
void FUN_00109a44(TutorialPane *, const char *, int);
void FUN_00108e6c(TutorialPane *, float);
int FUN_000143b0(char *, const char *, ...);
void *FUN_00000bcc(int);
Movie *FUN_000518d4(void *);
void FUN_00051ad8(Movie *, const char *, int);
void FUN_00051d38(Movie *, float);
void FUN_00105470(Element *, int);
Pane *FUN_00109304(TutorialPane *, const char *, int);
Element *FUN_00108124(Pane *, const char *);
}

/* Loads the tutorial layout, builds the pictures of the three pages and finds the layers and elements. */
TutorialPane::TutorialPane()
{
    char name[256];

    FUN_00109a44(this, "data/menu/tutorial/tutorial.lay", 0);
    FUN_00108e6c(this, DAT_00396df4);
    page[0] = 0;
    page[1] = 0;
    page[2] = 0;
    for (int i = 0; i < TUTORIAL_PAGES; i++) {
        FUN_000143b0(name, "data/menu/tutorial/tutorial_%03d", i + 1);
        void *mem = FUN_00000bcc(MOVIE_SIZE);
        Movie *movie = (Movie *)mem;
        if (mem != 0)
            movie = FUN_000518d4(mem);
        page[i] = movie;
        FUN_00051ad8(movie, name, 0);
        FUN_00051d38(page[i], 100.0f + DAT_00396df4);
    }
    for (int i = 0; i < TUTORIAL_LAYERS; i++) {
        (layer[i] = FUN_00109304(this, DAT_00396f5c[i], 0))->SetPriority(-2);
    }
    for (int i = 0; i < TUTORIAL_ELEMENTS; i++) {
        ElementDef *def = &DAT_00396fb4[i];
        Element *found = FUN_00108124(layer[def->layer], def->name);
        element[i] = found;
        if (found != 0)
            def->frame = found->frame;
    }
    FUN_00105470(element[6], 1);
    FUN_00105470(element[2], 1);
    FUN_00105470(element[5], 1);
    unk8c = 0;
    unk90 = true;
}
