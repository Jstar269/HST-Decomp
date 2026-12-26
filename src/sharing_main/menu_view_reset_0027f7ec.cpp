/* HSTMATCH module=hstp_trans_main.prx start=0x0027f7ec end=0x0027fa44 symbol=FUN_0027f7ec lang=c++ */
/* Reconstruction by an AI agent: port of menu_view_reset_0026e7ac.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define HST_SHARING_MAIN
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
extern Dialog *DAT_003ea8ec;
extern const Mat4 DAT_002cc260;     /* identity */
extern char DAT_003eaad8[];
int FUN_001204dc(Dialog *);         /* answered? */
int FUN_001205f0(Dialog *);         /* the answer */
void FUN_00108f54(Dialog *, int show);
void FUN_001bfc3c(void *, int);
void FUN_00280d2c(Menu *);
}

enum { SCREEN_CENTER_X = 240, SCREEN_CENTER_Y = 136 };

inline void PlaceDialog(float x, float y)
{
    NodeHolder *&root = DAT_003ea8ec->root;
    NodeMatrix *matrix = root->node;
    matrix->m = DAT_002cc260;
    root->node->m.r3.x = x;
    DAT_003ea8ec->root->node->m.r3.y = y;
    DAT_003ea8ec->SetOrigin(DAT_003ea8ec->root->node->m.r3.x, DAT_003ea8ec->root->node->m.r3.y);
    DAT_003ea8ec->SetScale(1.0f);
}

/* Handles the answer to the menu's dialog and puts the dialog back to the middle of the screen. */
extern "C" void FUN_0027f7ec(Menu *self)
{
    if (self->dialogDone) {
        self->dialogOpen = 0;
        self->dialogDone = 0;
    }
    if (FUN_001204dc(DAT_003ea8ec) != 0 && self->dialogOpen) {
        if (FUN_001205f0(DAT_003ea8ec) == 0) {
            FUN_00108f54(DAT_003ea8ec, 1);
            self->unk110 = 1;
            self->panel->Show(0);
            self->dialogDone = 1;
            FUN_001bfc3c(DAT_003eaad8, 9);
            FUN_00280d2c(self);
            self->unk8d4 = 2;
            self->unk8cc = 1;
            self->unk986 = 1;
            self->unk988 = 0;
        } else {
            FUN_00108f54(DAT_003ea8ec, 1);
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
