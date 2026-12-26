/* HSTMATCH module=EBOOT.BIN start=0x0017b6b0 end=0x0017bc60 symbol=FUN_0017b6b0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern Game *DAT_00341518;
extern CharModel *DAT_0034b340[];
extern char DAT_0030ebf4[];
extern const char DAT_002e0698[];   /* "game/400_pc/%s/%s%03d%s.xb" */
extern const char DAT_002e06b4[];
extern const char DAT_002e06b8[];   /* "game/400_pc/body_type/body_type_%03d.xb" */
extern const char DAT_002e06e0[];   /* "menu/pc/face/anim%03d.xb" */
extern const char DAT_002e06fc[];   /* "data/chara/model/face/%02d/" */
Game *FUN_0016bc70(void);
Character *FUN_00193474(int id);
unsigned char FUN_001fe0dc(void);
void *FUN_00011090(void *out, const void *in, unsigned size);
int FUN_000143b0(char *out, const char *format, ...);
void FUN_0001ca58(char *archive, const char *format, ...);
void FUN_0001cb88(char *archive);
Motion *FUN_00055dd0(Motion *motion);
void FUN_00055eac(Motion *motion, const char *path, int play);
void FUN_0009191c(CharModel *model, CharModel *from);
void FUN_00091c48(CharModel *model, int level);
int FUN_00092720(CharModel *model, int kind, int part, int variant, int flag);
bool FUN_00092790(CharModel *model, int kind, int part, int variant, int flag);
void FUN_00092c38(CharModel *model, int kind);
void FUN_00092d10(CharModel *model, int bodyType);
void FUN_00092e50(CharModel *model, int index, const char *name, const char *folder, int, unsigned char flag);
void FUN_000931ec(CharModel *model, int, unsigned char *, int);
void FUN_000b42b4(MotionVec *vec, Motion *const *value, Tag);
void FUN_0017bce8(Preview *self, int slot, int *parts);
void FUN_0017bd64(Preview *self, int slot, int *parts);
int FUN_002041e8(int index);
const char *FUN_00204220(int index);
const char *FUN_00204258(int index);
void FUN_0020443c(char *out, int face, const char *name, int index);
void FUN_002044b4(char *out, int face, const char *name, int index);
unsigned char FUN_0020452c(int index);
}

static inline void PushBack(MotionVec *vec, Motion *const &value, Tag)
{
    if (vec->size < vec->capacity) {
        vec->size++;
        vec->data[vec->size - 1] = value;
    } else {
        FUN_000b42b4(vec, &value, Tag());
    }
}

static inline Motion *NewMotion()
{
    Motion *motion = new Motion;
    if (motion != 0)
        motion = FUN_00055dd0(motion);
    return motion;
}

extern "C" void FUN_0017b6b0(Preview *self, bool *done, int slot, bool withMotions, int *costume, int, int, int id)
{
    CharModel *model = &self->items[slot]->model;
    int parts[PART_COUNT];
    FUN_00011090(parts, costume, sizeof(parts));
    bool wearChanged = false;
    bool faceChanged = false;
    bool racketChanged = false;
    *done = false;
    if (FUN_001fe0dc())
        return;
    Character *character = FUN_00193474(id);
    int variant = character->variant;
    int bodyType = character->bodyType;
    bool takeA = FUN_0016bc70()->takeA;
    int slotA = FUN_0016bc70()->slotA;
    bool takeB = FUN_0016bc70()->takeB;
    int slotB = FUN_0016bc70()->slotB;
    if (takeA && DAT_0034b340[slotA] != 0) {
        FUN_0009191c(model, DAT_0034b340[slotA]);
        FUN_00091c48(model, -1);
        faceChanged = wearChanged = true;
    } else if (takeB && DAT_0034b340[slotB] != 0) {
        FUN_0009191c(model, DAT_0034b340[slotB]);
        FUN_00091c48(model, -1);
        faceChanged = wearChanged = true;
    }
    if (takeA)
        DAT_00341518->takeA = 0;
    if (takeB)
        DAT_00341518->takeB = 0;
    for (int i = 0; i < PART_COUNT; i++) {
        int kind = FUN_002041e8(i);
        int part = parts[i];
        if (part == PART_NONE)
            continue;
        if (part >= 0) {
            if (kind == PART_RACKET)
                part /= 10;
            if (kind == 3 || kind == 4) {
                if (part == 0)
                    FUN_00092c38(model, kind);
            }
            if (!FUN_00092720(model, kind, part, variant, 0)) {
                if (FUN_001fe0dc())
                    return;
                const char *name = FUN_00204220(i);
                FUN_0001ca58(DAT_0030ebf4, DAT_002e0698, name, name, part, DAT_002e06b4);
                if (FUN_001fe0dc()) {
                    FUN_0001cb88(DAT_0030ebf4);
                    return;
                }
                bool loaded = FUN_00092790(model, kind, part, variant, 0);
                if (kind == PART_WEAR)
                    wearChanged = loaded;
                else if (kind == PART_FACE)
                    faceChanged = loaded;
                else if (kind == PART_RACKET)
                    racketChanged = loaded;
                FUN_0001cb88(DAT_0030ebf4);
            }
        } else {
            FUN_00092c38(model, kind);
        }
        if (FUN_001fe0dc())
            return;
        if (kind == PART_WEAR && bodyType != model->bodyType) {
            FUN_0001ca58(DAT_0030ebf4, DAT_002e06b8, bodyType);
            FUN_00092d10(model, bodyType);
            FUN_0001cb88(DAT_0030ebf4);
        }
    }
    if (FUN_001fe0dc())
        return;
    FUN_000931ec(model, 1, 0, 0);
    if (FUN_001fe0dc())
        return;
    if (faceChanged) {
        int face = costume[0];
        FUN_0001ca58(DAT_0030ebf4, DAT_002e06e0, face);
        if (withMotions) {
            for (int i = 0; i < 6; i++) {
                char name[64];
                char path[256];
                FUN_000143b0(name, FUN_00204258(i), face);
                FUN_0020443c(path, face, name, i);
                Motion *motion = NewMotion();
                FUN_00055eac(motion, path, 0);
                PushBack(&self->motions, motion, Tag());
            }
        }
        if (FUN_001fe0dc()) {
            FUN_0001cb88(DAT_0030ebf4);
            return;
        }
        if (self->items[slot]->model.hasFacePictures) {
            for (int i = 0; i < 6; i++) {
                char name[64];
                char path[256];
                char folder[256];
                const char *format = FUN_00204258(i);
                unsigned char flag = FUN_0020452c(i);
                FUN_000143b0(name, format, face);
                FUN_002044b4(path, face, name, i);
                FUN_000143b0(folder, DAT_002e06fc, face);
                FUN_00092e50(model, i, path, folder, 0, flag);
            }
        }
        FUN_0001cb88(DAT_0030ebf4);
    }
    if (FUN_001fe0dc())
        return;
    if (wearChanged)
        FUN_0017bce8(self, slot, costume);
    if (FUN_001fe0dc())
        return;
    if (racketChanged)
        FUN_0017bd64(self, slot, costume);
    *done = true;
}
