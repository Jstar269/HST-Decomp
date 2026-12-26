/* HSTMATCH module=hstp_trans_main.prx start=0x001a0c48 end=0x001a108c symbol=FUN_001a0c48 lang=c++ */
/* Reconstruction by an AI agent: port of outfit_apply_00194438.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern int DAT_003eaa90[PART_COUNT]; /* loaded part of each kind */
extern char DAT_003b7ebc[];
extern const char DAT_00388c1c[];   /* "game/400_pc/%s/%s%03d%s.xb" */
extern const char DAT_00388c38[];   /* "" */
extern const char DAT_00388c3c[];   /* "game/400_pc/body_type/body_type_%03d.xb" */
extern const char DAT_00388c64[];   /* "NoParts %s %s %d" */
void *FUN_000114c0(void *p, int value, unsigned size);
int FUN_000143b0(char *out, const char *format, ...);
void FUN_0001c5f4(char *archive, const char *format, ...);
void FUN_0001c73c(char *archive);
int FUN_000943b8(CharModel *model, int kind, int part, int variant, int flag);
bool FUN_000944c0(CharModel *model, int kind, int part, int variant, int flag);
void FUN_00094a98(CharModel *model, int kind);
void FUN_00094ba4(CharModel *model, int bodyType);
void FUN_00095080(CharModel *model, int, unsigned char *, int);
void FUN_001104b0(const char *text, int);
int FUN_00212a50(int index);
const char *FUN_00212a88(int index);
}

extern "C" void FUN_001a0c48(bool *wearLoaded, CharModel *model, const Outfit *outfit, int load, bool mirrored)
{
    int parts[PART_COUNT] = { outfit->parts[0], outfit->parts[1], outfit->parts[2],
                              outfit->parts[3], outfit->parts[4], outfit->parts[5] };
    bool failed[PART_COUNT] = { false };
    int variant = outfit->variant;
    int bodyType = outfit->bodyType;
    FUN_000114c0(DAT_003eaa90, 0, sizeof(DAT_003eaa90));
    for (int i = 0; i < PART_COUNT; i++) {
        int kind = FUN_00212a50(i);
        int part = parts[i];
        int id = part;
        const char *name = FUN_00212a88(kind);
        if (part == PART_NONE)
            continue;
        if (part >= 0) {
            if (kind == PART_RACKET && !load)
                continue;
            if (kind == PART_RACKET)
                part /= 10;
            if (kind == 3 || kind == 4) {
                if (part == 0)
                    FUN_00094a98(model, kind);
            }
            if (!FUN_000943b8(model, kind, part, variant, 0)) {
                if (load)
                    FUN_0001c5f4(DAT_003b7ebc, DAT_00388c1c, name, name, part, DAT_00388c38);
                bool loaded = FUN_000944c0(model, kind, part, variant, 0);
                failed[kind] = loaded != true;
                if (kind == PART_WEAR)
                    *wearLoaded = loaded;
                if (loaded)
                    DAT_003eaa90[kind] = id;
                if (load)
                    FUN_0001c73c(DAT_003b7ebc);
            }
        }
        if (kind == PART_WEAR && bodyType != model->bodyType) {
            if (load)
                FUN_0001c5f4(DAT_003b7ebc, DAT_00388c3c, bodyType);
            FUN_00094ba4(model, bodyType);
            if (load)
                FUN_0001c73c(DAT_003b7ebc);
        }
    }
    bool anyFailed = false;
    for (int i = 0; i < PART_COUNT; i++) {
        if (failed[i]) {
            for (int j = 0; j < PART_COUNT; j++)
                FUN_00094a98(model, j);
            anyFailed = true;
            break;
        }
    }
    if (anyFailed) {
        for (int i = 0; i < PART_COUNT; i++) {
            int kind = FUN_00212a50(i);
            const char *name = FUN_00212a88(kind);
            int id = parts[i];
            if (failed[kind]) {
                char text[128];
                FUN_000143b0(text, DAT_00388c64, outfit->name, name, id);
                FUN_001104b0(text, 0);
            }
            if (load)
                FUN_0001c5f4(DAT_003b7ebc, DAT_00388c1c, name, name, 0, DAT_00388c38);
            FUN_000944c0(model, kind, 0, variant, 0);
            DAT_003eaa90[kind] = 0;
            if (load)
                FUN_0001c73c(DAT_003b7ebc);
        }
    }
    unsigned char flags[2] = { 0 };
    int left = 0;
    if (mirrored)
        left = outfit->kind == OUTFIT_LEFT;
    FUN_00095080(model, 1, flags, left);
}
