/* HSTMATCH module=EBOOT.BIN start=0x002a805c end=0x002a8668 symbol=FUN_002a805c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/pc_load_thread.h"

extern "C" {
extern char DAT_0030ebf4[];
extern const char DAT_00300a90[];       /* "" */
extern const char DAT_00301ca4[];       /* "StopThread, for(pc)\n" */
extern const char DAT_00301cbc[];       /* "Npc_%03d_00" */
extern const char DAT_00301cc8[];       /* "StopThread, for(partsbefore %d)\n" */
extern const char DAT_00301cec[];       /* "game/400_pc/%s/%s%03d%s.xb" */
extern const char DAT_00301d08[];       /* "StopThread, for(partsload %d)\n" */
extern const char DAT_00301d28[];       /* "StopThread, for(partsafter %d)\n" */
extern const char DAT_00301d48[];       /* "game/400_pc/body_type/body_type_%03d.xb" */
extern const char DAT_00301d70[];       /* "StopThread, for(InitLinkParts)\n" */
extern const char DAT_00301d90[];       /* "StopThread, for(LoadAnimation)\n" */
extern const char DAT_00301db0[];       /* "menu/pc/face/anim%03d.xb" */
extern const char DAT_00301dcc[];       /* "StopThread, for(motionload)\n" */
extern const char DAT_00301dec[];       /* "data/chara/model/face/%02d/" */
extern const char DAT_00301e08[];       /* "StopThread, for(RegisterMotionBody)\n" */
extern const char DAT_00301e30[];       /* "SuccessThread\n" */
void *FUN_00000bcc(unsigned size);
void FUN_00011090(void *, const void *, unsigned);
void FUN_000143b0(char *, const char *, ...);
void FUN_0001ca58(void *, const char *, ...);
void FUN_0001cb88(void *);
Motion *FUN_00055dd0(void *);
void FUN_00055eac(Motion *, const char *path, int);
void FUN_0005743c(FaceAnim *, int index, Motion *, int);
void FUN_000575fc(FaceAnim *, int index, unsigned char left);
void FUN_00092630(PcModel *, unsigned char);
int FUN_00092720(PcModel *, int kind, int value, int variant, int);
unsigned char FUN_00092790(PcModel *, int kind, int value, int variant, int);
void FUN_00092c38(PcModel *, int kind);
void FUN_00092d10(PcModel *, int bodyType);
void FUN_00092e50(PcModel *, int index, const char *path, const char *dir, int, int);
void FUN_000931ec(PcModel *, int, const char *pair, unsigned char left);
void FUN_000b42b4(MotionList *, Motion *const *, MotionTag);
PcRecord *FUN_00193024(const char *name);
PcRecord *FUN_00193474(int id);
bool FUN_001fe0dc(void);
int FUN_002041e8(int slot);
const char *FUN_00204220(int slot);
const char *FUN_00204258(int index);
void FUN_0020443c(char *out, int face, const char *name, int index);
void FUN_002044b4(char *out, int face, const char *name, int index);
void FUN_002a8668(const char *format, ...);
}

static inline void PushBack(MotionList *v, Motion *const &x, MotionTag)
{
    if (v->size < v->cap) {
        v->size++;
        v->data[v->size - 1] = x;
    } else
        FUN_000b42b4(v, &x, MotionTag());
}

/* Body of the load thread: fills the model with the character's six parts, its body type and its face animations. The
   stop request is polled between the steps; `done` is set on every way out. */
extern "C" void FUN_002a805c(PcLoadThread *self, unsigned char *done, int *kindOut, int, unsigned char loadFaces,
                             const int *wanted, unsigned char flagA, unsigned char flagB, unsigned char left,
                             unsigned char link, int id)
{
    PcModel *model = self->model;
    int parts[PC_PARTS];
    PcRecord *rec;
    unsigned char faceLoaded;

    FUN_00011090(parts, wanted, sizeof(parts));
    *done = 0;
    faceLoaded = 0;
    if (FUN_001fe0dc()) {
        FUN_002a8668(DAT_00301ca4);
        *done = 1;
        return;
    }
    if (id >= 1000) {
        char key[16];
        FUN_000143b0(key, DAT_00301cbc, id - 1000);
        rec = FUN_00193024(key);
        parts[0] = rec->face;
        *kindOut = rec->sex == 1 ? 2 : 4;
    } else {
        rec = FUN_00193474(id);
        parts[0] = rec->face;
        *kindOut = 0;
    }
    int variant = rec->variant;
    int bodyType = rec->bodyType;
    for (int i = 0; i < PC_PARTS; i++) {
        int kind = FUN_002041e8(i);
        int value = parts[i];
        if (value == PC_PART_KEEP)
            continue;
        if (value >= 0) {
            if (kind == 5)
                value = value / 10;
            if ((unsigned)(kind - 3) < 2 && value == 0)
                FUN_00092c38(model, kind);
            if (FUN_00092720(model, kind, value, variant, 0) == 0) {
                if (FUN_001fe0dc()) {
                    FUN_002a8668(DAT_00301cc8, i);
                    *done = 1;
                    return;
                }
                const char *name = FUN_00204220(i);
                FUN_0001ca58(DAT_0030ebf4, DAT_00301cec, name, name, value, DAT_00300a90);
                if (FUN_001fe0dc()) {
                    FUN_0001cb88(DAT_0030ebf4);
                    FUN_002a8668(DAT_00301d08, i);
                    *done = 1;
                    return;
                }
                unsigned char result = FUN_00092790(model, kind, value, variant, 0);
                if (kind == 2) {
                } else if (kind == 0) {
                    faceLoaded = result;
                }
                FUN_0001cb88(DAT_0030ebf4);
            }
        } else {
            FUN_00092c38(model, kind);
        }
        if (FUN_001fe0dc()) {
            FUN_002a8668(DAT_00301d28, i);
            *done = 1;
            return;
        }
        if (kind == 2 && bodyType != model->bodyType) {
            FUN_0001ca58(DAT_0030ebf4, DAT_00301d48, bodyType);
            FUN_00092d10(model, bodyType);
            FUN_0001cb88(DAT_0030ebf4);
        }
    }
    FUN_00092630(model, link);
    if (FUN_001fe0dc()) {
        FUN_002a8668(DAT_00301d70);
        *done = 1;
        return;
    }
    char pair[2] = {0};
    int side = left;
    pair[0] = flagA;
    pair[1] = flagB;
    FUN_000931ec(model, 1, pair, side);
    if (FUN_001fe0dc()) {
        FUN_002a8668(DAT_00301d90);
        *done = 1;
        return;
    }
    if (faceLoaded) {
        int face = wanted[0];
        int menuFace;
        if (id >= 15)
            menuFace = 99;
        else
            menuFace = face;
        FUN_0001ca58(DAT_0030ebf4, DAT_00301db0, menuFace);
        FaceAnim *extra = model->extraAnim;
        if (loadFaces) {
            for (int i = 0; i < PC_PARTS; i++) {
                char name[64];
                char path[256];
                FUN_000143b0(name, FUN_00204258(i), menuFace);
                FUN_0020443c(path, menuFace, name, i);
                void *mem = FUN_00000bcc(sizeof(Motion));
                if (mem)
                    mem = FUN_00055dd0(mem);
                Motion *motion = (Motion *)mem;
                FUN_00055eac(motion, path, 0);
                FUN_0005743c(model->anim, i, motion, 0);
                if (extra != 0)
                    FUN_0005743c(extra, i, motion, 0);
                PushBack(&self->motions, motion, MotionTag());
            }
        }
        int i;
        unsigned char sideByte;
        FaceAnim *anim = model->anim;
        if (anim != 0) {
            sideByte = side;
            for (i = 0; i < PC_PARTS; i++)
                FUN_000575fc(anim, i, sideByte);
        }
        if (FUN_001fe0dc()) {
            FUN_002a8668(DAT_00301dcc);
            FUN_0001cb88(DAT_0030ebf4);
            *done = 1;
            return;
        }
        if (model->motionsOn != 0) {
            for (int i = 0; i < PC_PARTS; i++) {
                char name[64];
                char path[256];
                char dir[256];
                FUN_000143b0(name, FUN_00204258(i), face);
                FUN_002044b4(path, face, name, i);
                FUN_000143b0(dir, DAT_00301dec, face);
                FUN_00092e50(model, i, path, dir, 0, 0);
            }
        }
        FUN_0001cb88(DAT_0030ebf4);
    }
    if (FUN_001fe0dc()) {
        FUN_002a8668(DAT_00301e08);
        *done = 1;
        return;
    }
    FUN_002a8668(DAT_00301e30);
    *done = 1;
}
