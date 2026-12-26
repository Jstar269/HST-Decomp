/* HSTMATCH module=hstp_trans_main.prx start=0x000cb870 end=0x000cba70 symbol=FUN_000cb870 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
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
extern const IconNames DAT_0037cd18;
extern const char DAT_0037cd30[];
extern const char DAT_0037cd5c[];
extern char DAT_003b0884;
extern GameScene *DAT_003e19f0;
void FUN_000143b0(char *, const char *, ...);
void *FUN_00000bcc(unsigned int);
void FUN_000d28b0(EffectObj *, const char *);
void FUN_00059ac0(EffectObj *, int, int);
IconSprite *FUN_00051908(void *, const char *, int);
void FUN_0007021c(IconVec *, IconSprite *const *, Tag);
}

static inline void PushBack(IconVec *v, IconSprite *const &x, Tag)
{
    if (v->size < v->cap) {
        v->size++;
        v->data[v->size - 1] = x;
    } else {
        FUN_0007021c(v, &x, Tag());
    }
}

extern "C" void FUN_000cb870(EffectMgr *self)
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
            FUN_000143b0(path, DAT_0037cd30);
            break;
        default:
            FUN_000143b0(path, DAT_0037cd5c);
            break;
        }
        if (self->effects[i] == 0) {
            EffectObj *e;
            if ((e = (EffectObj *)FUN_00000bcc(0x1c0)) != 0) {
                FUN_000d28b0(e, path);
                e->vptr = &DAT_003b0884;
                FUN_00059ac0(e, 1, -1);
                e->unkc0 = 1;
            }
            self->effects[i] = e;
        }
    }
    IconNames icons = DAT_0037cd18;
    for (unsigned int i = 0; i < 6; i++) {
        IconSprite *s = (IconSprite *)FUN_00000bcc(0x48);
        if (s != 0) {
            s = FUN_00051908(s, icons.names[i], 0);
        }
        IconSprite *tmp = s;
        PushBack(&self->iconVec, tmp, Tag());
    }
    self->unk2f0 = DAT_003e19f0->ball->unk110;
}
