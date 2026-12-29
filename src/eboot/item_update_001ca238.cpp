/* HSTMATCH module=EBOOT.BIN start=0x001ca238 end=0x001ca480 symbol=FUN_001ca238 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): typed saved objects, vector sums by value and the player's second base class; exact match verified; names and types await human review. */
#include "hst/event_owner.h"

struct Vec4 {
    float x, y, z, w;
};

enum { SAVED_PLAYER = 2, SAVED_OBJECT = 3 };

/* State of one lobby object in the saved game (written by lobby_snapshot_001c9e1c.cpp). */
struct SavedObject {
    int kind;                   /* 0x00 */
    int slot;                   /* 0x04 index into the table of the owner */
    char pad08[4];
    short count;                /* 0x0c */
    unsigned char unke;
    char padf;
    Vec4 pos;                   /* 0x10 */
    Vec4 dir;                   /* 0x20 */
};

struct SaveData {
    char pad0000[0xa210];
    SavedObject objects[48];    /* 0xa210 */
    char padab10[0xab28 - 0xab10];
    int objectCount;            /* 0xab28 */
    char padab2c[0xab4d - 0xab2c];
    unsigned char unkab4d;
    SavedObject *Objects() { return objects; }
};

struct LobbyObject {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void SetPos(const Vec4 &pos);
    virtual const Vec4 &GetPos();
    virtual void LookAt(const Vec4 &target);
    char pad04[0x57 - 4];
    unsigned char unk57;
};

struct PlayerBody {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void SetPos(const Vec4 &pos);
    virtual void LookAt(const Vec4 &target);
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36();
    virtual void m37();
    virtual void m38();
    virtual void m39();
    char pad04[0xe0 - 4];
};

struct Actor {
    virtual const Vec4 *Position();
    virtual int Kind();
};

struct LobbyPlayer : PlayerBody, Actor {
};

extern "C" {
extern LobbyPlayer *DAT_0034a118;
void FUN_00022418(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_001caa90(EventOwner *);
LobbyObject *FUN_001cd30c(EventOwner *);
SaveData *FUN_0022a930();
void FUN_00288e50(LobbyObject *, int);
void FUN_0028bb2c(void *, Actor *, float radius);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022418(&r, &a, &b);
    return r;
}

/* Puts every saved object, the player among them, back in its place, then turns the player to the current object. */
extern "C" void FUN_001ca238(EventOwner *self)
{
    for (int i = 0; i < FUN_0022a930()->objectCount; i++) {
        SavedObject *saved = &FUN_0022a930()->Objects()[i];
        if (saved->kind == SAVED_OBJECT) {
            LobbyObject *obj = (LobbyObject *)self->table[saved->slot];
            if (obj != 0) {
                obj->SetPos(saved->pos);
                obj->LookAt(saved->pos + saved->dir);
                obj->unk57 = saved->unke;
                FUN_00288e50(obj, saved->count);
            }
        } else if (saved->kind == SAVED_PLAYER) {
            DAT_0034a118->SetPos(saved->pos);
            DAT_0034a118->LookAt(saved->pos + saved->dir);
        }
    }
    if (FUN_0022a930()->unkab4d != 0) {
        FUN_001caa90(self);
        LobbyObject *obj = FUN_001cd30c(self);
        if (obj != 0) {
            DAT_0034a118->LookAt(obj->GetPos());
            DAT_0034a118->m39();
        }
    } else {
        self->unkf3 = 0;
    }
    if (self->unk17c != 0)
        FUN_0028bb2c(self->unk17c, DAT_0034a118, 0.75f);
}
