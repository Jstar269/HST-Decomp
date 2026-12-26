/* HSTMATCH module=hstp_trans_main.prx start=0x001d56bc end=0x001d5b8c symbol=FUN_001d56bc lang=c++ */
/* Clone of src/eboot/load_lobby_room_001c725c.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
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
extern void *DAT_003f3610, *DAT_003e48c0;
extern Scene *DAT_003e48b4;
extern Player *DAT_003f3450;
extern char DAT_003eaad8[], DAT_003b3e6c[], DAT_003b7ebc[], DAT_0039245c[], DAT_00392488[], DAT_00392158[], DAT_0039217c[], DAT_003921a0[], DAT_003921c8[];
extern float DAT_00392458;
Save *FUN_00239ea4();
void FUN_00235034(void *);
void FUN_002352e8(void *, int);
void FUN_001d8ec4(Room *);
void FUN_001c28a4(float, void *);
void FUN_001c04c4(void *);
void FUN_001d5b8c(Room *, int, int, int, bool);
void FUN_00299114(void *, int, float, int, int, int);
void *FUN_00010184(int, int);
void FUN_0001bb2c(void *, void *, int);
void FUN_0001c5f4(char *, char *, ...);
void FUN_00157ec0(void *, int, unsigned char);
void FUN_002980f8(void *, char *, int);
int FUN_001d94ec(Room *, int, Vec4 *, Vec4 *);
void FUN_001d86b0(Room *);
void FUN_001d8764(Room *);
void FUN_0001c73c(void *);
void *FUN_0001c848();
int FUN_0001c8a0();
void FUN_000104e0(void *);
void FUN_0001c684(char *, int, char *);
void FUN_0020b6b0(void *, int);
void FUN_002bf5d0(void *, int);
void FUN_002bf730(int);
void FUN_001c6c98(void *);
void FUN_001c6ccc(void *);
void FUN_001d8a10(Room *);
void FUN_001d6600(Room *);
void FUN_001c21b0(void *);
void FUN_001daf64(Room *);
void FUN_0013a948(void *);
void FUN_001d5124(float, void *, int);
void FUN_0023bc60(int);
}
extern "C" void FUN_001d56bc(Room *p, int area, int room)
{
    p->unkd4 = -1;
    p->unkd8 = -1;
    unsigned char restore = FUN_00239ea4()->restore;
    FUN_00235034(DAT_003f3610);
    FUN_002352e8(DAT_003f3610, 1);
    if (!FUN_00239ea4()->restore) FUN_001d8ec4(p);
    FUN_001c28a4(0.1f, DAT_003eaad8);
    FUN_001c04c4(DAT_003eaad8);
    p->unke1 = 1;
    int prev = p->room;
    bool changed = area != p->area;
    p->area = area;
    p->room = room;
    FUN_001d5b8c(p, p->area, room, prev, changed);
    if (p->unke2) {
        p->unke2 = 0;
        FUN_00299114(&DAT_003e48b4->script, 0, 1.0f, 30, 1, 1);
    }
    bool placed = false;
    void *buf = FUN_00010184(64, 0x180000);
    FUN_0001bb2c(DAT_003b3e6c, buf, 0x180000);
    FUN_0001c5f4(DAT_003b7ebc, DAT_0039245c, area + 1, room + 1);
    for (int i = 0; i < 10; ++i) FUN_00157ec0(DAT_003e48b4->script.commands, i, 0);
    FUN_002980f8(&DAT_003e48b4->script, DAT_00392488, 1);
    typedef Vec4 AlignedVec __attribute__((aligned(16)));
    AlignedVec pos, rot;
    if (FUN_001d94ec(p, -(prev + 1), &pos, &rot)) {
        DAT_003f3450->setPosition(&pos);
        DAT_003f3450->setRotation(&rot);
        placed = true;
    }
    if (FUN_00239ea4()->restore) {
        FUN_001d86b0(p);
        FUN_001d8764(p);
        FUN_00239ea4()->restore = 0;
    }
    FUN_0001c73c(DAT_003b7ebc);
    void *region = FUN_0001c848();
    FUN_0001bb2c(DAT_003b3e6c, region, FUN_0001c8a0());
    FUN_000104e0(buf);
    FUN_0001c684(DAT_003b7ebc, 1, DAT_00392158);
    FUN_0020b6b0(p->group->data, 0);
    FUN_0001c73c(DAT_003b7ebc);
    FUN_0001c684(DAT_003b7ebc, 1, DAT_0039217c);
    FUN_002bf5d0(p->group->data, 0);
    FUN_002bf730(1);
    FUN_0001c73c(DAT_003b7ebc);
    FUN_0001c5f4(DAT_003b7ebc, DAT_003921a0);
    FUN_001c6c98(p->sound);
    FUN_0001c73c(DAT_003b7ebc);
    FUN_0001c5f4(DAT_003b7ebc, DAT_003921c8);
    FUN_001c6ccc(p->sound);
    FUN_0001c73c(DAT_003b7ebc);
    FUN_001d8a10(p);
    p->ents.shrink(p->ents.size_, Alloc());
    DAT_003e48b4->refresh();
    FUN_001d6600(p);
    FUN_001c21b0(DAT_003eaad8);
    if (p->target >= 0) {
        AlignedVec target, angle;
        if (FUN_001d94ec(p, p->target, &target, &angle)) {
            DAT_003f3450->setPosition(&target);
            DAT_003f3450->setRotation(&angle);
        }
        p->target = -1;
    }
    bool active = p->unk114 != 0;
    if (active) FUN_001daf64(p);
    for (It<Child *> it = p->children.begin(); it != p->children.end(); ++it)
        (*it)->refresh();
    if (DAT_003e48c0) FUN_0013a948(DAT_003e48c0);
    if (!restore && placed && !active && !p->unke0) FUN_001d5124(DAT_00392458, p, 0);
    p->ready = 1;
    FUN_0023bc60(p->area);
}
