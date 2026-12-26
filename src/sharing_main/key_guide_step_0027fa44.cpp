/* HSTMATCH module=hstp_trans_main.prx start=0x0027fa44 end=0x0027fe3c symbol=FUN_0027fa44 lang=c++ */
/* Reconstruction by an AI agent: port of key_guide_step_0026ea04.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
enum { LINES = 12, NO_VOICE = -1, SOUND_CLOSE = 3, STATE_CLOSED = 6 };

struct Pane;
struct Layout;

struct Sound {
    int handle;
};

struct Widget {
    virtual void s0();
    virtual void Hide(int hidden);
};

struct Line {
    Pane *name;               /* 0x00 */
    Pane *value;              /* 0x04 */
    int unk08;
    int unk0c;
};

struct Voice {
    char pad00[0x6c];
    int id;                   /* 0x6c */
};

struct Speaker {
    char pad000[0x16c];
    Voice *voice;             /* 0x16c */
};

struct Scene {
    char pad000[0x3c];
    char layout[0x108 - 0x3c];          /* 0x03c */
    int nextState;                      /* 0x108 */
    char pad10c[0x474 - 0x10c];
    Widget *cursor;                     /* 0x474 */
    char pad478[0x4b8 - 0x478];
    Line lines[LINES];                  /* 0x4b8 */
    char pad578[0x8cc - 0x578];
    unsigned char changed;              /* 0x8cc */
    char pad8cd[0xa14 - 0x8cd];
    unsigned char open;                 /* 0xa14 */
    char pada15[0xa38 - 0xa15];
    int frames;                         /* 0xa38 */
    Speaker *speaker;                   /* 0xa3c */
    unsigned char unka40;
    unsigned char quiet;                /* 0xa41 music turned down under a voice */
};

extern "C" {
extern const char DAT_003a6f24[];   /* "keyassigu" */
extern const char DAT_003a6f30[];   /* "key020" */
extern const char DAT_003a6f58[];   /* "assign020_0" */
extern const char DAT_003a6f64[];   /* "assign020_1" */
extern const char DAT_003a6f70[];   /* "assign010_0" */
extern const char DAT_003a6f7c[];   /* "assign010_1" */
extern const char DAT_003a6f88[];   /* "key010" */
extern Sound DAT_003eaad8;
extern int DAT_003f48d0;
Pane *FUN_00108124(Layout *, const char *);
Layout *FUN_00109304(void *, const char *, int);
void FUN_00105470(Pane *, int hidden);
void FUN_001bfc3c(Sound *, int);
unsigned char FUN_001c0010(Sound *, int);
void FUN_001c2280(Sound *, float level, float step);
int FUN_0022d1f8(Speaker *);
void FUN_0027e63c(Scene *, int state);
}

static inline void HidePart(Scene *self, const char *name, int hidden)
{
    FUN_00105470(FUN_00108124(FUN_00109304(self->layout, DAT_003a6f24, 0), name), hidden);
}

static inline bool IsSpeaking(const Speaker *speaker)
{
    bool speaking = false;
    if (speaker->voice->id != NO_VOICE)
        speaking = FUN_001c0010(&DAT_003eaad8, speaker->voice->id) != 0;
    return speaking;
}

/* Shows the key assignment while the speaker explains it, and turns the music down under the voice. */
extern "C" void FUN_0027fa44(Scene *self)
{
    if (self->frames == 0) {
        HidePart(self, DAT_003a6f58, 1);
        HidePart(self, DAT_003a6f64, 1);
        HidePart(self, DAT_003a6f70, 1);
        HidePart(self, DAT_003a6f7c, 1);
        HidePart(self, DAT_003a6f88, 1);
        HidePart(self, DAT_003a6f30, 1);
        self->cursor->Hide(1);
        for (int i = 0; i < LINES; i++) {
            FUN_00105470(self->lines[i].name, 1);
            FUN_00105470(self->lines[i].value, 1);
        }
    }
    if (FUN_0022d1f8(self->speaker)) {
        self->open = 0;
        FUN_001bfc3c(&DAT_003eaad8, SOUND_CLOSE);
        HidePart(self, DAT_003a6f58, 0);
        HidePart(self, DAT_003a6f64, 1);
        HidePart(self, DAT_003a6f70, 0);
        HidePart(self, DAT_003a6f7c, 1);
        HidePart(self, DAT_003a6f88, 0);
        HidePart(self, DAT_003a6f30, 0);
        self->cursor->Hide(0);
    }
    bool speaking = IsSpeaking(self->speaker);
    if (speaking && !self->quiet) {
        FUN_001c2280(&DAT_003eaad8, 0.2734375f, 0.1f);
        self->quiet = 1;
    } else if (!speaking && self->quiet) {
        FUN_001c2280(&DAT_003eaad8, 1.0f, 0.3f);
        self->quiet = 0;
    }
    self->frames++;
    if (!self->open) {
        if (DAT_003f48d0) {
            FUN_0027e63c(self, self->nextState);
            self->changed = 1;
            FUN_0027e63c(self, STATE_CLOSED);
        } else {
            FUN_0027e63c(self, self->nextState);
            self->changed = 1;
        }
    }
}
