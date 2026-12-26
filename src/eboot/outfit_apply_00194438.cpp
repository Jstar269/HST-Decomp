/* HSTMATCH module=EBOOT.BIN start=0x00194438 end=0x0019487c symbol=FUN_00194438 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Puts the parts and the body type of an outfit on a character model, reading their archives when `load` is set. When
   one part cannot be loaded, the whole model falls back to the default parts. */
enum { PART_COUNT = 6, PART_WEAR = 2, PART_RACKET = 5, PART_NONE = -1, OUTFIT_LEFT = 2 };

struct CharModel {
    char pad00[0x68];
    int bodyType;           /* 0x68 */
};

struct Outfit {
    short parts[PART_COUNT]; /* 0x00 */
    unsigned char bodyType; /* 0x0c */
    unsigned char variant;  /* 0x0d */
    char pad0e;
    char name[0x7c - 0xf];  /* 0x0f */
    unsigned char kind;     /* 0x7c */
};

extern "C" {
extern int DAT_00341750[PART_COUNT]; /* loaded part of each kind */
extern char DAT_0030ebf4[];
extern const char DAT_002e1540[];   /* "game/400_pc/%s/%s%03d%s.xb" */
extern const char DAT_002e155c[];   /* "" */
extern const char DAT_002e1560[];   /* "game/400_pc/body_type/body_type_%03d.xb" */
extern const char DAT_002e1588[];   /* "NoParts %s %s %d" */
void *FUN_000114c0(void *p, int value, unsigned size);
int FUN_000143b0(char *out, const char *format, ...);
void FUN_0001ca58(char *archive, const char *format, ...);
void FUN_0001cb88(char *archive);
int FUN_00092720(CharModel *model, int kind, int part, int variant, int flag);
bool FUN_00092790(CharModel *model, int kind, int part, int variant, int flag);
void FUN_00092c38(CharModel *model, int kind);
void FUN_00092d10(CharModel *model, int bodyType);
void FUN_000931ec(CharModel *model, int, unsigned char *, int);
void FUN_0010a6f0(const char *text, int);
int FUN_002041e8(int index);
const char *FUN_00204220(int index);
}

extern "C" void FUN_00194438(bool *wearLoaded, CharModel *model, const Outfit *outfit, int load, bool mirrored)
{
    int parts[PART_COUNT] = { outfit->parts[0], outfit->parts[1], outfit->parts[2],
                              outfit->parts[3], outfit->parts[4], outfit->parts[5] };
    bool failed[PART_COUNT] = { false };
    int variant = outfit->variant;
    int bodyType = outfit->bodyType;
    FUN_000114c0(DAT_00341750, 0, sizeof(DAT_00341750));
    for (int i = 0; i < PART_COUNT; i++) {
        int kind = FUN_002041e8(i);
        int part = parts[i];
        int id = part;
        const char *name = FUN_00204220(kind);
        if (part == PART_NONE)
            continue;
        if (part >= 0) {
            if (kind == PART_RACKET && !load)
                continue;
            if (kind == PART_RACKET)
                part /= 10;
            if (kind == 3 || kind == 4) {
                if (part == 0)
                    FUN_00092c38(model, kind);
            }
            if (!FUN_00092720(model, kind, part, variant, 0)) {
                if (load)
                    FUN_0001ca58(DAT_0030ebf4, DAT_002e1540, name, name, part, DAT_002e155c);
                bool loaded = FUN_00092790(model, kind, part, variant, 0);
                failed[kind] = loaded != true;
                if (kind == PART_WEAR)
                    *wearLoaded = loaded;
                if (loaded)
                    DAT_00341750[kind] = id;
                if (load)
                    FUN_0001cb88(DAT_0030ebf4);
            }
        }
        if (kind == PART_WEAR && bodyType != model->bodyType) {
            if (load)
                FUN_0001ca58(DAT_0030ebf4, DAT_002e1560, bodyType);
            FUN_00092d10(model, bodyType);
            if (load)
                FUN_0001cb88(DAT_0030ebf4);
        }
    }
    bool anyFailed = false;
    for (int i = 0; i < PART_COUNT; i++) {
        if (failed[i]) {
            for (int j = 0; j < PART_COUNT; j++)
                FUN_00092c38(model, j);
            anyFailed = true;
            break;
        }
    }
    if (anyFailed) {
        for (int i = 0; i < PART_COUNT; i++) {
            int kind = FUN_002041e8(i);
            const char *name = FUN_00204220(kind);
            int id = parts[i];
            if (failed[kind]) {
                char text[128];
                FUN_000143b0(text, DAT_002e1588, outfit->name, name, id);
                FUN_0010a6f0(text, 0);
            }
            if (load)
                FUN_0001ca58(DAT_0030ebf4, DAT_002e1540, name, name, 0, DAT_002e155c);
            FUN_00092790(model, kind, 0, variant, 0);
            DAT_00341750[kind] = 0;
            if (load)
                FUN_0001cb88(DAT_0030ebf4);
        }
    }
    unsigned char flags[2] = { 0 };
    int left = 0;
    if (mirrored)
        left = outfit->kind == OUTFIT_LEFT;
    FUN_000931ec(model, 1, flags, left);
}
