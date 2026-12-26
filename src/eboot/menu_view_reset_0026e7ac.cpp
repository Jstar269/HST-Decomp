/* HSTMATCH module=EBOOT.BIN start=0x0026e7ac end=0x0026ea04 symbol=FUN_0026e7ac lang=c++ */
/* Reconstruction by an AI agent from the disassembly, view part as in set_view_origin_001e9cb8.cpp; exact match verified; names and types await human review. */
#include "hst/vec4_math.h"

struct NodeHead { char pad00[0x30]; };
struct NodeMatrix { Mat4 m; };
struct Node : NodeHead, NodeMatrix {};
struct NodeHolder { Node *node; };

struct Dialog {
    char pad00[4];
    NodeHolder *root;           /* 0x04 */
    char pad08[0x74 - 8];
    float scaleX;               /* 0x74 */
    float scaleY;               /* 0x78 */

    void SetOrigin(float x, float y)
    {
        root->node->m.r3.x = x;
        root->node->m.r3.y = y;
    }
    void SetScale(float s)
    {
        scaleX = s;
        scaleY = s;
    }
};

struct Panel {
    virtual void s0();
    virtual void Show(int show);
};

struct ListState { char unk0; char unk1; };
struct ListHolder { ListState *state; };

struct Menu {
    char pad000[0xd8];
    ListHolder *list;           /* 0x0d8 */
    char pad0dc[0x110 - 0xdc];
    unsigned char unk110;
    char pad111[0x450 - 0x111];
    int unk450;
    char pad454[0x474 - 0x454];
    Panel *panel;               /* 0x474 */
    char pad478[0x8c1 - 0x478];
    unsigned char dialogOpen;   /* 0x8c1 */
    unsigned char dialogDone;   /* 0x8c2 */
    char pad8c3[0x8cc - 0x8c3];
    unsigned char unk8cc;
    char pad8cd[0x8d4 - 0x8cd];
    int unk8d4;
    char pad8d8[0x986 - 0x8d8];
    unsigned char unk986;
    char pad987;
    int unk988;
};

extern "C" {
extern Dialog *DAT_003415ac;
extern const Mat4 DAT_002bc410;     /* identity */
extern char DAT_0034179c[];
int FUN_001155c0(Dialog *);         /* answered? */
int FUN_001156d4(Dialog *);         /* the answer */
void FUN_00103628(Dialog *, int show);
void FUN_001b1c44(void *, int);
void FUN_0026fcec(Menu *);
}

enum { SCREEN_CENTER_X = 240, SCREEN_CENTER_Y = 136 };

inline void PlaceDialog(float x, float y)
{
    NodeHolder *&root = DAT_003415ac->root;
    NodeMatrix *matrix = root->node;
    matrix->m = DAT_002bc410;
    root->node->m.r3.x = x;
    DAT_003415ac->root->node->m.r3.y = y;
    DAT_003415ac->SetOrigin(DAT_003415ac->root->node->m.r3.x, DAT_003415ac->root->node->m.r3.y);
    DAT_003415ac->SetScale(1.0f);
}

/* Handles the answer to the menu's dialog and puts the dialog back to the middle of the screen. */
extern "C" void FUN_0026e7ac(Menu *self)
{
    if (self->dialogDone) {
        self->dialogOpen = 0;
        self->dialogDone = 0;
    }
    if (FUN_001155c0(DAT_003415ac) != 0 && self->dialogOpen) {
        if (FUN_001156d4(DAT_003415ac) == 0) {
            FUN_00103628(DAT_003415ac, 1);
            self->unk110 = 1;
            self->panel->Show(0);
            self->dialogDone = 1;
            FUN_001b1c44(DAT_0034179c, 9);
            FUN_0026fcec(self);
            self->unk8d4 = 2;
            self->unk8cc = 1;
            self->unk986 = 1;
            self->unk988 = 0;
        } else {
            FUN_00103628(DAT_003415ac, 1);
            self->panel->Show(0);
            self->dialogDone = 1;
            self->unk110 = 1;
            self->unk8d4 = 2;
            self->unk8cc = 1;
            self->unk450 = 0;
            self->list->state->unk1 = 0;
        }
        PlaceDialog(SCREEN_CENTER_X, SCREEN_CENTER_Y);
    }
}
