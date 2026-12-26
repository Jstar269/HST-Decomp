/* HSTMATCH module=hstp_trans_main.prx start=0x002b77ec end=0x002b7e24 symbol=FUN_002b77ec lang=c++ */
/* Reconstruction by an AI agent: port of pc_load_thread_run_002a805c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/pc_load_thread.h"

extern "C" {
extern const char DAT_003aad64[];       /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003aad90[];       /* "pPc" */
extern const char DAT_003aad94[];       /* "VSHistory.cpp" */
extern char DAT_003b7ebc[];
extern const char DAT_003a9b2c[];       /* "" */
extern const char DAT_003aad40[];       /* "StopThread, for(pc)\n" */
extern const char DAT_003aad58[];       /* "Npc_%03d_00" */
extern const char DAT_003aada4[];       /* "StopThread, for(partsbefore %d)\n" */
extern const char DAT_003aadc8[];       /* "game/400_pc/%s/%s%03d%s.xb" */
extern const char DAT_003aade4[];       /* "StopThread, for(partsload %d)\n" */
extern const char DAT_003aae04[];       /* "StopThread, for(partsafter %d)\n" */
extern const char DAT_003aae24[];       /* "game/400_pc/body_type/body_type_%03d.xb" */
extern const char DAT_003aae4c[];       /* "StopThread, for(InitLinkParts)\n" */
extern const char DAT_003aae6c[];       /* "StopThread, for(LoadAnimation)\n" */
extern const char DAT_003aae8c[];       /* "menu/pc/face/anim%03d.xb" */
extern const char DAT_003aaea8[];       /* "StopThread, for(motionload)\n" */
extern const char DAT_003aaec8[];       /* "data/chara/model/face/%02d/" */
extern const char DAT_003aaee4[];       /* "StopThread, for(RegisterMotionBody)\n" */
extern const char DAT_003aaf0c[];       /* "SuccessThread\n" */
void *FUN_00000bcc(unsigned size);
void FUN_00011090(void *, const void *, unsigned);
void FUN_000143b0(char *, const char *, ...);
void FUN_0001c5f4(void *, const char *, ...);
void FUN_0001c73c(void *);
Motion *FUN_0005697c(void *);
void FUN_00056a58(Motion *, const char *path, int);
void FUN_00058090(FaceAnim *, int index, Motion *, int);
void FUN_00058250(FaceAnim *, int index, unsigned char left);
void FUN_000942c8(PcModel *, unsigned char);
int FUN_000943b8(PcModel *, int kind, int value, int variant, int);
unsigned char FUN_000944c0(PcModel *, int kind, int value, int variant, int);
void FUN_00094a98(PcModel *, int kind);
void FUN_00094ba4(PcModel *, int bodyType);
void FUN_00094ce4(PcModel *, int index, const char *path, const char *dir, int, int);
void FUN_00095080(PcModel *, int, const char *pair, unsigned char left);
void FUN_000b75a4(MotionList *, Motion *const *, MotionTag);
PcRecord *FUN_0019f834(const char *name);
PcRecord *FUN_0019fc84(int id);
bool FUN_0020c8ac(void);
int FUN_00212a50(int slot);
const char *FUN_00212a88(int slot);
const char *FUN_00212ac0(int index);
void FUN_00212ca4(char *out, int face, const char *name, int index);
void FUN_00212d1c(char *out, int face, const char *name, int index);
void FUN_002b7e24(const char *format, ...);
}

static inline void PushBack(MotionList *v, Motion *const &x, MotionTag)
{
    if (v->size < v->cap) {
        v->size++;
        v->data[v->size - 1] = x;
    } else
        FUN_000b75a4(v, &x, MotionTag());
}

/* Body of the load thread: fills the model with the character's six parts, its body type and its face animations. The
   stop request is polled between the steps; `done` is set on every way out. */
extern "C" void FUN_002b77ec(PcLoadThread *self, unsigned char *done, int *kindOut, int, unsigned char loadFaces,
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
    if (FUN_0020c8ac()) {
        FUN_002b7e24(DAT_003aad40);
        *done = 1;
        return;
    }
    if (id >= 1000) {
        char key[16];
        FUN_000143b0(key, DAT_003aad58, id - 1000);
        rec = FUN_0019f834(key);
        parts[0] = rec->face;
        *kindOut = rec->sex == 1 ? 2 : 4;
    } else {
        rec = FUN_0019fc84(id);
        parts[0] = rec->face;
        *kindOut = 0;
    }
    if (!rec) {
        FUN_002b7e24(DAT_003aad64, DAT_003aad90, DAT_003aad94, 2372);
        for (;;) {
        }
    }
    int variant = rec->variant;
    int bodyType = rec->bodyType;
    for (int i = 0; i < PC_PARTS; i++) {
        int kind = FUN_00212a50(i);
        int value = parts[i];
        if (value == PC_PART_KEEP)
            continue;
        if (value >= 0) {
            if (kind == 5)
                value = value / 10;
            if ((unsigned)(kind - 3) < 2 && value == 0)
                FUN_00094a98(model, kind);
            if (FUN_000943b8(model, kind, value, variant, 0) == 0) {
                if (FUN_0020c8ac()) {
                    FUN_002b7e24(DAT_003aada4, i);
                    *done = 1;
                    return;
                }
                const char *name = FUN_00212a88(i);
                FUN_0001c5f4(DAT_003b7ebc, DAT_003aadc8, name, name, value, DAT_003a9b2c);
                if (FUN_0020c8ac()) {
                    FUN_0001c73c(DAT_003b7ebc);
                    FUN_002b7e24(DAT_003aade4, i);
                    *done = 1;
                    return;
                }
                unsigned char result = FUN_000944c0(model, kind, value, variant, 0);
                if (kind == 2) {
                } else if (kind == 0) {
                    faceLoaded = result;
                }
                FUN_0001c73c(DAT_003b7ebc);
            }
        } else {
            FUN_00094a98(model, kind);
        }
        if (FUN_0020c8ac()) {
            FUN_002b7e24(DAT_003aae04, i);
            *done = 1;
            return;
        }
        if (kind == 2 && bodyType != model->bodyType) {
            FUN_0001c5f4(DAT_003b7ebc, DAT_003aae24, bodyType);
            FUN_00094ba4(model, bodyType);
            FUN_0001c73c(DAT_003b7ebc);
        }
    }
    FUN_000942c8(model, link);
    if (FUN_0020c8ac()) {
        FUN_002b7e24(DAT_003aae4c);
        *done = 1;
        return;
    }
    char pair[2] = {0};
    int side = left;
    pair[0] = flagA;
    pair[1] = flagB;
    FUN_00095080(model, 1, pair, side);
    if (FUN_0020c8ac()) {
        FUN_002b7e24(DAT_003aae6c);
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
        FUN_0001c5f4(DAT_003b7ebc, DAT_003aae8c, menuFace);
        FaceAnim *extra = model->extraAnim;
        if (loadFaces) {
            for (int i = 0; i < PC_PARTS; i++) {
                char name[64];
                char path[256];
                FUN_000143b0(name, FUN_00212ac0(i), menuFace);
                FUN_00212ca4(path, menuFace, name, i);
                void *mem = FUN_00000bcc(sizeof(Motion));
                if (mem)
                    mem = FUN_0005697c(mem);
                Motion *motion = (Motion *)mem;
                FUN_00056a58(motion, path, 0);
                FUN_00058090(model->anim, i, motion, 0);
                if (extra != 0)
                    FUN_00058090(extra, i, motion, 0);
                PushBack(&self->motions, motion, MotionTag());
            }
        }
        int i;
        unsigned char sideByte;
        FaceAnim *anim = model->anim;
        if (anim != 0) {
            sideByte = side;
            for (i = 0; i < PC_PARTS; i++)
                FUN_00058250(anim, i, sideByte);
        }
        if (FUN_0020c8ac()) {
            FUN_002b7e24(DAT_003aaea8);
            FUN_0001c73c(DAT_003b7ebc);
            *done = 1;
            return;
        }
        if (model->motionsOn != 0) {
            for (int i = 0; i < PC_PARTS; i++) {
                char name[64];
                char path[256];
                char dir[256];
                FUN_000143b0(name, FUN_00212ac0(i), face);
                FUN_00212d1c(path, face, name, i);
                FUN_000143b0(dir, DAT_003aaec8, face);
                FUN_00094ce4(model, i, path, dir, 0, 0);
            }
        }
        FUN_0001c73c(DAT_003b7ebc);
    }
    if (FUN_0020c8ac()) {
        FUN_002b7e24(DAT_003aaee4);
        *done = 1;
        return;
    }
    FUN_002b7e24(DAT_003aaf0c);
    *done = 1;
}
