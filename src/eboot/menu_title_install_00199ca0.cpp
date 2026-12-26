/* HSTMATCH module=EBOOT.BIN start=0x00199ca0 end=0x00199e0c symbol=FUN_00199ca0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, object layout from init_matrix_from_global_00199b48.c; exact match verified; names and types await human review. */
#include "hst/vec4_math.h"

struct Pane {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void SetPriority(float priority);
};

struct Element {
    char pad00[0x20];
    Pane *pane;             /* 0x20 */
};
struct Group;

/* The background of the install title page. */
struct TitleInstall {
    void *vtable;
    char pad04[0x54 - 4];
    Pane *finger;           /* 0x54 */
    Group *group;           /* 0x58 */
    int unk5c;              /* 0x5c */
    Mat4 matrix;            /* 0x60 */
};

extern "C" {
extern const char DAT_002e1a20[];   /* "data/menu/title/install00.lay" */
extern const char DAT_002e1a40[];   /* "sukkiri3" */
extern const char DAT_002e1a4c[];   /* "yubi20" */
extern Mat4 DAT_002bc410;   /* identity */
void FUN_00104118(TitleInstall *, const char *file, int);
void FUN_00103540(TitleInstall *, float priority);
Group *FUN_001039d8(TitleInstall *, const char *name, int index);
Element *FUN_001026b8(Group *, const char *name);
void FUN_00103628(TitleInstall *, int show);
}

/* Loads the layout, finds the finger and puts it at its first place. */
extern "C" void FUN_00199ca0(TitleInstall *self)
{
    FUN_00104118(self, DAT_002e1a20, 0);
    FUN_00103540(self, 3000.0f);
    self->group = FUN_001039d8(self, DAT_002e1a40, 0);
    self->finger = FUN_001026b8(self->group, DAT_002e1a4c)->pane;
    self->finger->SetPriority(3001.0f);
    self->matrix = DAT_002bc410;
    self->matrix.r3.x = -240.0f;
    self->matrix.r3.y = -136.0f;
    self->unk5c = 0;
    FUN_00103628(self, 1);
}
