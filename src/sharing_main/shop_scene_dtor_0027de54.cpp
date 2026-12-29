/* HSTMATCH module=hstp_trans_main.prx start=0x0027de54 end=0x0027e264 symbol=__dt__10C_0027de54Fv lang=c++ */
/* Reconstruction by an AI agent: port of shop_scene_dtor_0026ce14.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real destructor with two base classes; the members are destroyed by the compiler; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#include "hst/layout_pane.h"

struct Item { virtual ~Item(); };
struct Node { Node *prev; Node *next; };
struct NodeRef { Node *node; };
extern "C" void FUN_0028b5d8(NodeRef *, void *, NodeRef *, NodeRef *);
/* Intrusive list; its destructor erases every node. */
struct ListBase {
    int size;
    Node head;
    ~ListBase()
    {
        NodeRef out;
        NodeRef first;
        NodeRef last;
        last.node = &head;
        first.node = head.next;
        FUN_0028b5d8(&out, this, &first, &last);
    }
};
struct ListImp : ListBase {};
struct Links : ListImp {};

/* Two kinds of list whose innermost class has an out-of-line destructor. */
struct B_0027a530 {
    char data[12];
    ~B_0027a530();
};
struct MemberList : B_0027a530 {};
struct ItemList : MemberList {};
struct B_0027a5e0 {
    char data[12];
    ~B_0027a5e0();
};
struct PageListBase : B_0027a5e0 {};
struct PageList : PageListBase {};

/* Member objects with out-of-line destructors. */
struct M_0005ba00 {
    char data[0x790];
    ~M_0005ba00();
};
struct M_00293ae0 {
    char data[0xec];
    ~M_00293ae0();
};

/* Base class of everything that is drawn. */
struct B_0001f06c {
    B_0001f06c();
    virtual ~B_0001f06c();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    char pad04[0x38];
};

struct C_0027de54 : B_0001f06c, B_00102e38 {
    virtual void Update();      /* defined with the other members */
    virtual ~C_0027de54();

    ItemList list90;
    ItemList list9c;
    ItemList lista8;
    ItemList listb4;
    ItemList listc0;
    ItemList listcc;
    PageList listd8;
    Links cleanup;          /* 0xe4 */
    Item *itemf0;
    Item *itemf4;
    char unkf8[4];
    Item *itemfc;
    Item *item100;
    char unk104[0x190 - 0x104];
    M_0005ba00 member190;
    M_00293ae0 member920;
    Item *itema0c;
    char unka10[0x2c];
    Item *itema3c;
};
struct Row { float x, y, z, w; };
struct Mat4 { Row a, b, c, d; Mat4() {} };
struct ViewBase {
    char unk00[0x30];
};
struct View : ViewBase, Mat4 {
};
struct ViewHolder { View *view; };
struct Camera {
    ViewHolder *holder;
    void setMatrix(const Mat4 &m) { Mat4 *d = holder->view; *d = m; }
    void setX(float x) { holder->view->d.x = x; }
    void setY(float y) { holder->view->d.y = y; }
    void setPosition(float x, float y) { holder->view->d.x = x; holder->view->d.y = y; }
    float getX() { return holder->view->d.x; }
    float getY() { return holder->view->d.y; }
};
struct Manager {
    char unk00[4];
    Camera camera;
    char unk08[0x74 - 8];
    float x;
    float y;
    void setScale(float sx, float sy) { x = sx; y = sy; }
};
extern "C" {
extern int DAT_003daec4, DAT_003e1a08, DAT_003eaad8;
extern Manager *DAT_003ea8ec;
extern const Mat4 DAT_002cc260;
void FUN_0006433c(int, float);
void FUN_001c1010(int *);
int FUN_0008f170(int);
void FUN_00108e6c(int, float);
}
/* Destructor of the shop scene: frees the layouts and puts the view matrix and the screen scale back. */
C_0027de54::~C_0027de54()
{
    FUN_0006433c(DAT_003daec4, 203000.0f);
    if (itemf0) { delete itemf0; itemf0 = 0; }
    if (itemfc) { delete itemfc; itemfc = 0; }
    if (itema0c) { delete itema0c; itema0c = 0; }
    if (item100) { delete item100; item100 = 0; }
    if (itemf4) { delete itemf4; itemf4 = 0; }
    if (itema3c) { delete itema3c; itema3c = 0; }
    FUN_001c1010(&DAT_003eaad8);
    int obj = FUN_0008f170(DAT_003e1a08);
    if (obj != 0)
        FUN_00108e6c(obj, 100000.0f);
    Camera *camera = &DAT_003ea8ec->camera;
    camera->setMatrix(DAT_002cc260);
    camera->setX(240.0f);
    DAT_003ea8ec->camera.setY(136.0f);
    Manager *manager = DAT_003ea8ec;
    manager->camera.setPosition(manager->camera.getX(), manager->camera.getY());
    DAT_003ea8ec->setScale(1.0f, 1.0f);
}
