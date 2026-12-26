/* HSTMATCH module=EBOOT.BIN start=0x000c7cd0 end=0x000c7ed0 symbol=FUN_000c7cd0 lang=c++ */
/* Reconstruction by an AI agent: port of effect_mgr_init_000cb870.cpp from the other module, addresses taken from the disassembly (lane agy1224s6, Claude Opus 5.6); exact match verified; names and types await human review. */
struct Tag {};

struct EffectObj {
    void *vptr;
    char pad04[0xc0 - 4];
    unsigned char unkc0;
};

struct IconSprite;

struct IconVec {
    IconSprite **data;
    unsigned int size;
    unsigned int cap;
};

struct IconNames {
    const char *names[6];
};

struct BallData {
    char pad00[0x110];
    float unk110;
};

struct GameScene {
    char pad00[0x88];
    BallData *ball;
};

struct EffectMgr {
    char pad00[0x154];
    int unk154;
    int unk158;
    int unk15c;
    int unk160;
    int unk164[10];
    EffectObj *effects[10];
    IconVec iconVec;
    char pad1c0[0x2f0 - 0x1c0];
    float unk2f0;
};

extern "C" {
extern const IconNames DAT_002d624c;
extern const char DAT_002d6264[];
extern const char DAT_002d6290[];
extern char DAT_003075b8;
extern GameScene *DAT_003386b0;
void FUN_000143b0(char *, const char *, ...);
void *FUN_00000bcc(unsigned int);
void FUN_000cecb4(EffectObj *, const char *);
void FUN_00058ddc(EffectObj *, int, int);
IconSprite *FUN_00050ff4(void *, const char *, int);
void FUN_0006ea5c(IconVec *, IconSprite *const *, Tag);
}

static inline void PushBack(IconVec *v, IconSprite *const &x, Tag)
{
    if (v->size < v->cap) {
        v->size++;
        v->data[v->size - 1] = x;
    } else {
        FUN_0006ea5c(v, &x, Tag());
    }
}

extern "C" void FUN_000c7cd0(EffectMgr *self)
{
    for (int i = 0; i < 10; i++) {
        self->unk164[i] = 0;
    }
    self->unk154 = 0;
    self->unk158 = 0;
    self->unk15c = 0;
    self->unk160 = 0;
    for (int i = 0; i < 10; i++) {
        char path[1024];
        switch (i) {
        case 5:
        case 4:
            FUN_000143b0(path, DAT_002d6264);
            break;
        default:
            FUN_000143b0(path, DAT_002d6290);
            break;
        }
        if (self->effects[i] == 0) {
            EffectObj *e;
            if ((e = (EffectObj *)FUN_00000bcc(0x1c0)) != 0) {
                FUN_000cecb4(e, path);
                e->vptr = &DAT_003075b8;
                FUN_00058ddc(e, 1, -1);
                e->unkc0 = 1;
            }
            self->effects[i] = e;
        }
    }
    IconNames icons = DAT_002d624c;
    for (unsigned int i = 0; i < 6; i++) {
        IconSprite *s = (IconSprite *)FUN_00000bcc(0x48);
        if (s != 0) {
            s = FUN_00050ff4(s, icons.names[i], 0);
        }
        IconSprite *tmp = s;
        PushBack(&self->iconVec, tmp, Tag());
    }
    self->unk2f0 = DAT_003386b0->ball->unk110;
}
