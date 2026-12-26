/* HSTMATCH module=hstp_trans_main.prx start=0x00187da4 end=0x00188354 symbol=FUN_00187da4 lang=c++ */
/* Reconstruction by an AI agent: port of preview_outfit_load_0017b6b0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Loads the outfit of the preview character in `slot`: takes over a preloaded model when one is ready, loads the six
   part archives that changed, the body type, the face motions and the face pictures. Sets *done when nothing
   cancelled the load. */
enum { PART_COUNT = 6, PART_FACE = 0, PART_WEAR = 2, PART_RACKET = 5, PART_NONE = 0x7fffffff };

struct Motion {
    int data[4];
};

struct Tag {};

struct MotionVec {
    Motion **data;
    unsigned size;
    unsigned capacity;
};

struct CharModel {
    char pad00[0x50];
    int hasFacePictures;    /* 0x50 */
    char pad54[0x68 - 0x54];
    int bodyType;           /* 0x68 */
};

struct PreviewItem {
    char pad00[0x10];
    CharModel model;        /* 0x10 */
};

struct Preview {
    char pad00[8];
    PreviewItem **items;    /* 0x08 */
    char pad0c[0x14 - 0xc];
    MotionVec motions;      /* 0x14 */
};

struct Character {
    char pad00[0xc];
    unsigned char bodyType; /* 0x0c */
    unsigned char variant;  /* 0x0d */
};

struct Game {
    char pad00[0x4e];
    bool takeA;             /* 0x4e */
    bool takeB;             /* 0x4f */
    char pad50[0x54 - 0x50];
    int slotA;              /* 0x54 */
    int slotB;              /* 0x58 */
};

void *operator new(unsigned int);

extern "C" {
extern Game *DAT_003ea858;
extern CharModel *DAT_003f468c[];
extern char DAT_003b7ebc[];
extern const char DAT_00387cd0[];   /* "game/400_pc/%s/%s%03d%s.xb" */
extern const char DAT_00387cec[];
extern const char DAT_00387cf0[];   /* "game/400_pc/body_type/body_type_%03d.xb" */
extern const char DAT_00387d18[];   /* "menu/pc/face/anim%03d.xb" */
extern const char DAT_00387d34[];   /* "data/chara/model/face/%02d/" */
Game *FUN_00177e98(void);
Character *FUN_0019fc84(int id);
unsigned char FUN_0020c8ac(void);
void *FUN_00011090(void *out, const void *in, unsigned size);
int FUN_000143b0(char *out, const char *format, ...);
void FUN_0001c5f4(char *archive, const char *format, ...);
void FUN_0001c73c(char *archive);
Motion *FUN_0005697c(Motion *motion);
void FUN_00056a58(Motion *motion, const char *path, int play);
void FUN_000935b4(CharModel *model, CharModel *from);
void FUN_000938e0(CharModel *model, int level);
int FUN_000943b8(CharModel *model, int kind, int part, int variant, int flag);
bool FUN_000944c0(CharModel *model, int kind, int part, int variant, int flag);
void FUN_00094a98(CharModel *model, int kind);
void FUN_00094ba4(CharModel *model, int bodyType);
void FUN_00094ce4(CharModel *model, int index, const char *name, const char *folder, int, unsigned char flag);
void FUN_00095080(CharModel *model, int, unsigned char *, int);
void FUN_000b75a4(MotionVec *vec, Motion *const *value, Tag);
void FUN_001883dc(Preview *self, int slot, int *parts);
void FUN_00188458(Preview *self, int slot, int *parts);
int FUN_00212a50(int index);
const char *FUN_00212a88(int index);
const char *FUN_00212ac0(int index);
void FUN_00212ca4(char *out, int face, const char *name, int index);
void FUN_00212d1c(char *out, int face, const char *name, int index);
unsigned char FUN_00212d94(int index);
}

static inline void PushBack(MotionVec *vec, Motion *const &value, Tag)
{
    if (vec->size < vec->capacity) {
        vec->size++;
        vec->data[vec->size - 1] = value;
    } else {
        FUN_000b75a4(vec, &value, Tag());
    }
}

static inline Motion *NewMotion()
{
    Motion *motion = new Motion;
    if (motion != 0)
        motion = FUN_0005697c(motion);
    return motion;
}

extern "C" void FUN_00187da4(Preview *self, bool *done, int slot, bool withMotions, int *costume, int, int, int id)
{
    CharModel *model = &self->items[slot]->model;
    int parts[PART_COUNT];
    FUN_00011090(parts, costume, sizeof(parts));
    bool wearChanged = false;
    bool faceChanged = false;
    bool racketChanged = false;
    *done = false;
    if (FUN_0020c8ac())
        return;
    Character *character = FUN_0019fc84(id);
    int variant = character->variant;
    int bodyType = character->bodyType;
    bool takeA = FUN_00177e98()->takeA;
    int slotA = FUN_00177e98()->slotA;
    bool takeB = FUN_00177e98()->takeB;
    int slotB = FUN_00177e98()->slotB;
    if (takeA && DAT_003f468c[slotA] != 0) {
        FUN_000935b4(model, DAT_003f468c[slotA]);
        FUN_000938e0(model, -1);
        faceChanged = wearChanged = true;
    } else if (takeB && DAT_003f468c[slotB] != 0) {
        FUN_000935b4(model, DAT_003f468c[slotB]);
        FUN_000938e0(model, -1);
        faceChanged = wearChanged = true;
    }
    if (takeA)
        DAT_003ea858->takeA = 0;
    if (takeB)
        DAT_003ea858->takeB = 0;
    for (int i = 0; i < PART_COUNT; i++) {
        int kind = FUN_00212a50(i);
        int part = parts[i];
        if (part == PART_NONE)
            continue;
        if (part >= 0) {
            if (kind == PART_RACKET)
                part /= 10;
            if (kind == 3 || kind == 4) {
                if (part == 0)
                    FUN_00094a98(model, kind);
            }
            if (!FUN_000943b8(model, kind, part, variant, 0)) {
                if (FUN_0020c8ac())
                    return;
                const char *name = FUN_00212a88(i);
                FUN_0001c5f4(DAT_003b7ebc, DAT_00387cd0, name, name, part, DAT_00387cec);
                if (FUN_0020c8ac()) {
                    FUN_0001c73c(DAT_003b7ebc);
                    return;
                }
                bool loaded = FUN_000944c0(model, kind, part, variant, 0);
                if (kind == PART_WEAR)
                    wearChanged = loaded;
                else if (kind == PART_FACE)
                    faceChanged = loaded;
                else if (kind == PART_RACKET)
                    racketChanged = loaded;
                FUN_0001c73c(DAT_003b7ebc);
            }
        } else {
            FUN_00094a98(model, kind);
        }
        if (FUN_0020c8ac())
            return;
        if (kind == PART_WEAR && bodyType != model->bodyType) {
            FUN_0001c5f4(DAT_003b7ebc, DAT_00387cf0, bodyType);
            FUN_00094ba4(model, bodyType);
            FUN_0001c73c(DAT_003b7ebc);
        }
    }
    if (FUN_0020c8ac())
        return;
    FUN_00095080(model, 1, 0, 0);
    if (FUN_0020c8ac())
        return;
    if (faceChanged) {
        int face = costume[0];
        FUN_0001c5f4(DAT_003b7ebc, DAT_00387d18, face);
        if (withMotions) {
            for (int i = 0; i < 6; i++) {
                char name[64];
                char path[256];
                FUN_000143b0(name, FUN_00212ac0(i), face);
                FUN_00212ca4(path, face, name, i);
                Motion *motion = NewMotion();
                FUN_00056a58(motion, path, 0);
                PushBack(&self->motions, motion, Tag());
            }
        }
        if (FUN_0020c8ac()) {
            FUN_0001c73c(DAT_003b7ebc);
            return;
        }
        if (self->items[slot]->model.hasFacePictures) {
            for (int i = 0; i < 6; i++) {
                char name[64];
                char path[256];
                char folder[256];
                const char *format = FUN_00212ac0(i);
                unsigned char flag = FUN_00212d94(i);
                FUN_000143b0(name, format, face);
                FUN_00212d1c(path, face, name, i);
                FUN_000143b0(folder, DAT_00387d34, face);
                FUN_00094ce4(model, i, path, folder, 0, flag);
            }
        }
        FUN_0001c73c(DAT_003b7ebc);
    }
    if (FUN_0020c8ac())
        return;
    if (wearChanged)
        FUN_001883dc(self, slot, costume);
    if (FUN_0020c8ac())
        return;
    if (racketChanged)
        FUN_00188458(self, slot, costume);
    *done = true;
}
