/* HSTMATCH module=EBOOT.BIN start=0x001c725c end=0x001c772c symbol=FUN_001c725c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/menu_state.h"
struct Player {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void setPosition(Vec4 *);
    virtual void setRotation(Vec4 *);
};
struct Scene {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void refresh();
    char pad[4892];
    struct Script { int unk0; void *commands; } script;
};
struct Child {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void refresh();
};
template <class T> struct It {
  T *p_;
  It(T *p) : p_(p) {}
  T &operator*() const { return *p_; }
  It &operator++() { ++p_; return *this; }
};
template <class T> inline bool operator==(const It<T> &a, const It<T> &b) { return a.p_ == b.p_; }
template <class T> inline bool operator!=(const It<T> &a, const It<T> &b) { return !(a == b); }

struct Alloc {};
template <class T> struct Vec {
  T *data_;
  unsigned size_;
  It<T> begin() const { return It<T>(data_); }
  It<T> end() { return It<T>(data_ + size_); }
  void shrink(int n, Alloc) { size_ -= n; }
  unsigned Size() const { return size_; }
};


struct Group { char pad[24]; void *data; };
struct Room {
    char pad[64];
    Vec<Child *> children;
    char pad48[16];
    Vec<void *> ents;
    char pad60[108];
    int area, room, unkd4, unkd8, target;
    unsigned char unke0, unke1, unke2;
    char gap[21];
    unsigned char ready;
    char gap2[27];
    char unk114;
    char gap3[71];
    Group *group;
    void *sound;
};
struct Save { char pad[43852]; unsigned char restore; };
extern "C" {
extern void *DAT_0034a2e0, *DAT_0033b580;
extern Scene *DAT_0033b574;
extern Player *DAT_0034a118;
extern char DAT_0034179c[], DAT_0030ab9c[], DAT_0030ebf4[], DAT_002ea714[], DAT_002ea740[], DAT_002ea444[], DAT_002ea468[], DAT_002ea48c[], DAT_002ea4b4[];
extern float DAT_002ea710;
Save *FUN_0022a930();
void FUN_00225ac0(void *);
void FUN_00225d74(void *, int);
void FUN_001ca8f0(Room *);
void FUN_001b4848(float, void *);
void FUN_001b2430(void *);
void FUN_001c772c(Room *, int, int, int, bool);
void FUN_002879e0(void *, int, float, int, int, int);
void *FUN_00010184(int, int);
void FUN_0001bfb4(void *, void *, int);
void FUN_0001ca58(char *, char *, ...);
void FUN_0014c3ac(void *, int, unsigned char);
void FUN_002869cc(void *, char *, int);
int FUN_001caee4(Room *, int, Vec4 *, Vec4 *);
void FUN_001ca1bc(Room *);
void FUN_001ca238(Room *);
void FUN_0001cb88(void *);
void *FUN_0001cbfc();
int FUN_0001cc54();
void FUN_000104e0(void *);
void FUN_0001cad0(char *, int, char *);
void FUN_001fcf64(void *, int);
void FUN_002afb80(void *, int);
void FUN_002afce0(int);
void FUN_001b8fac(void *);
void FUN_001b8fe0(void *);
void FUN_001ca4a0(Room *);
void FUN_001c816c(Room *);
void FUN_001b3f24(void *);
void FUN_001cc830(Room *);
void FUN_0012f3f0(void *);
void FUN_001c6cfc(float, void *, int);
void FUN_0022c1ac(int);
}
extern "C" void FUN_001c725c(Room *p, int area, int room)
{
    p->unkd4 = -1;
    p->unkd8 = -1;
    unsigned char restore = FUN_0022a930()->restore;
    FUN_00225ac0(DAT_0034a2e0);
    FUN_00225d74(DAT_0034a2e0, 1);
    if (!FUN_0022a930()->restore) FUN_001ca8f0(p);
    FUN_001b4848(0.1f, DAT_0034179c);
    FUN_001b2430(DAT_0034179c);
    p->unke1 = 1;
    int prev = p->room;
    bool changed = area != p->area;
    p->area = area;
    p->room = room;
    FUN_001c772c(p, p->area, room, prev, changed);
    if (p->unke2) {
        p->unke2 = 0;
        FUN_002879e0(&DAT_0033b574->script, 0, 1.0f, 30, 1, 1);
    }
    bool placed = false;
    void *buf = FUN_00010184(64, 0x180000);
    FUN_0001bfb4(DAT_0030ab9c, buf, 0x180000);
    FUN_0001ca58(DAT_0030ebf4, DAT_002ea714, area + 1, room + 1);
    for (int i = 0; i < 10; ++i) FUN_0014c3ac(DAT_0033b574->script.commands, i, 0);
    FUN_002869cc(&DAT_0033b574->script, DAT_002ea740, 1);
    typedef Vec4 AlignedVec __attribute__((aligned(16)));
    AlignedVec pos, rot;
    if (FUN_001caee4(p, -(prev + 1), &pos, &rot)) {
        DAT_0034a118->setPosition(&pos);
        DAT_0034a118->setRotation(&rot);
        placed = true;
    }
    if (FUN_0022a930()->restore) {
        FUN_001ca1bc(p);
        FUN_001ca238(p);
        FUN_0022a930()->restore = 0;
    }
    FUN_0001cb88(DAT_0030ebf4);
    void *region = FUN_0001cbfc();
    FUN_0001bfb4(DAT_0030ab9c, region, FUN_0001cc54());
    FUN_000104e0(buf);
    FUN_0001cad0(DAT_0030ebf4, 1, DAT_002ea444);
    FUN_001fcf64(p->group->data, 0);
    FUN_0001cb88(DAT_0030ebf4);
    FUN_0001cad0(DAT_0030ebf4, 1, DAT_002ea468);
    FUN_002afb80(p->group->data, 0);
    FUN_002afce0(1);
    FUN_0001cb88(DAT_0030ebf4);
    FUN_0001ca58(DAT_0030ebf4, DAT_002ea48c);
    FUN_001b8fac(p->sound);
    FUN_0001cb88(DAT_0030ebf4);
    FUN_0001ca58(DAT_0030ebf4, DAT_002ea4b4);
    FUN_001b8fe0(p->sound);
    FUN_0001cb88(DAT_0030ebf4);
    FUN_001ca4a0(p);
    p->ents.shrink(p->ents.size_, Alloc());
    DAT_0033b574->refresh();
    FUN_001c816c(p);
    FUN_001b3f24(DAT_0034179c);
    if (p->target >= 0) {
        AlignedVec target, angle;
        if (FUN_001caee4(p, p->target, &target, &angle)) {
            DAT_0034a118->setPosition(&target);
            DAT_0034a118->setRotation(&angle);
        }
        p->target = -1;
    }
    bool active = p->unk114 != 0;
    if (active) FUN_001cc830(p);
    for (It<Child *> it = p->children.begin(); it != p->children.end(); ++it)
        (*it)->refresh();
    if (DAT_0033b580) FUN_0012f3f0(DAT_0033b580);
    if (!restore && placed && !active && !p->unke0) FUN_001c6cfc(DAT_002ea710, p, 0);
    p->ready = 1;
    FUN_0022c1ac(p->area);
}
