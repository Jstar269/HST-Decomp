/* HSTMATCH module=hstp_trans_main.prx start=0x0016be80 end=0x0016c3c8 symbol=FUN_0016be80 lang=c++ data=0x00385d38 helpers=FUN_001469e0@0x001469e0-0x00146eb4 */
/* Reconstruction by an AI agent: port of debug_camera_print_0015f8f4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x001469e0 in front, placed by helpers=, leaves the registers a0 to a3 reserved as in the retail file. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
/* Prints the debug camera on the debug console: the speed, the list of targets of the open menu node, the lock and
   the numbers of the camera (position, target, objects, angle, distance and clip planes). */
#pragma inline_depth(8)
#define HST_SHARING_MAIN
#define VEC4_MEMBERWISE_COPY
#include "hst/vec4_math.h"
#include "hst/ground_dim.h"

/* Node of the target menu: a branch has children, a leaf is an object that the camera can look at. */
struct TargetNode {
    virtual void unk0() = 0;
    virtual void unk1() = 0;
    virtual const char *GetName() = 0;
    virtual bool IsBranch() = 0;
    virtual bool unk4() = 0;
    virtual void LookAt(Vec4 *position, Vec4 *target) = 0;
    virtual Vec4 GetPosition() = 0;

    TargetNode *parent;     /* 0x04 */
    int unk8;               /* 0x08 */
    unsigned cursor;        /* 0x0c */
    bool open;              /* 0x10 */
    TargetNode **children;  /* 0x14 */
    unsigned count;         /* 0x18 */

    TargetNode *At(unsigned i) { return children[i]; }
    TargetNode *GetChild(unsigned i) { return i < count ? children[i] : 0; }
};

struct DebugCamera {
    char pad00[0x30];
    Vec4 direction;         /* 0x30 */
    Vec4 position;          /* 0x40 */
    float distance;         /* 0x50 */
    char pad54[0x80 - 0x54];
    float fov;              /* 0x80 */
    float nearPlane;        /* 0x84 */
    float farPlane;         /* 0x88 */
    char pad8c[0x9c - 0x8c];
    float speed;            /* 0x9c */
    char pada0[0xa4 - 0xa0];
    bool locked;            /* 0xa4 */
    bool moving;            /* 0xa5 */
    bool visible;           /* 0xa6 */
    TargetNode *root;       /* 0xa8 */
    TargetNode *objects[2]; /* 0xac */

    TargetNode *GetOpenNode()
    {
        TargetNode *open = 0;
        for (TargetNode *node = root; node->IsBranch(); node = node->GetChild(node->cursor)) {
            open = node;
            if (node->open)
                break;
        }
        return open;
    }
    Vec4 GetTarget() const { return position + direction * distance; }
};

#ifdef HST_SHARING_MAIN
#define ConsolePrint FUN_000481dc
#define Vec4Dot FUN_00022500
#define SquareRoot FUN_00022e6c
#define DEBUG_CONSOLE DAT_003b8f08
#else
#define ConsolePrint FUN_00047d58
#define Vec4Dot FUN_000224d8
#define SquareRoot FUN_00022e44
#define DEBUG_CONSOLE DAT_0030fc10
#endif

struct Console;

extern "C" {
extern Console DEBUG_CONSOLE;
void ConsolePrint(Console *, const char *format, ...);
float Vec4Dot(const Vec4 *, const Vec4 *);
float SquareRoot(float);
float sqrtf(float);
}

inline float Length(const Vec4 &v) { return SquareRoot(Vec4Dot(&v, &v)); }
inline float FlatLength(const Vec4 &v)
{
    float z = v.z;
    float x = v.x;
    return sqrtf(x * x + z * z);
}

extern "C" void FUN_001469e0(DimGround *self)
{
    DimStep(self);
}

extern "C" void FUN_0016be80(DebugCamera *self)
{
    if (self->visible) {
        int lines = 0;
        ConsolePrint(&DEBUG_CONSOLE, "Debug Camera");
        ConsolePrint(&DEBUG_CONSOLE, " Move Speed -> %5.2f", self->speed);
        TargetNode *open = self->GetOpenNode();
        lines += 4;
        ConsolePrint(&DEBUG_CONSOLE, "- Target -");
        int count = open->count;
        for (int i = 0; i < count; i++) {
            lines++;
            const char *mark = open->At(i)->IsBranch() ? ">>" : "";
            ConsolePrint(&DEBUG_CONSOLE, "  %s %s", open->At(i)->GetName(), mark);
        }
        ConsolePrint(&DEBUG_CONSOLE, ">");
        if (self->locked || self->moving) {
            ConsolePrint(&DEBUG_CONSOLE, "Lock");
            if (self->moving)
                ConsolePrint(&DEBUG_CONSOLE, "Move");
        }
        Vec4 position = self->position;
        Vec4 target = self->GetTarget();
        float px = position.x, py = position.y, pz = position.z;
        float tx = target.x, ty = target.y, tz = target.z;
        float length = Length(position - target);
        ConsolePrint(&DEBUG_CONSOLE, "- Info -");
        ConsolePrint(&DEBUG_CONSOLE, "  Cam(%6.2f, %6.2f, %6.2f)", px, py, pz);
        lines += 4;
        ConsolePrint(&DEBUG_CONSOLE, "  Tgt(%6.2f, %6.2f, %6.2f)", tx, ty, tz);
        for (unsigned i = 0; i < 2; i++) {
            if (self->objects[i] != 0) {
                Vec4 p = self->objects[i]->GetPosition();
                lines++;
                ConsolePrint(&DEBUG_CONSOLE, "   %6s(%6.2f, %6.2f, %6.2f)", self->objects[i]->GetName(), p.x, p.y, p.z);
            }
        }
        ConsolePrint(&DEBUG_CONSOLE, "   FOV = %6.2f", self->fov);
        ConsolePrint(&DEBUG_CONSOLE, "   Dist = %6.2f, (XZ:%6.2f)", length, FlatLength(position - target));
        ConsolePrint(&DEBUG_CONSOLE, "   Near:%.2f, Far:%.1f", self->nearPlane, self->farPlane);
    }
}
