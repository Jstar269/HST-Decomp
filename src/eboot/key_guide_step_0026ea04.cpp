/* HSTMATCH module=EBOOT.BIN start=0x0026ea04 end=0x0026edfc symbol=FUN_0026ea04 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern const char DAT_002fe240[];   /* "keyassigu" */
extern const char DAT_002fe24c[];   /* "key020" */
extern const char DAT_002fe274[];   /* "assign020_0" */
extern const char DAT_002fe280[];   /* "assign020_1" */
extern const char DAT_002fe28c[];   /* "assign010_0" */
extern const char DAT_002fe298[];   /* "assign010_1" */
extern const char DAT_002fe2a4[];   /* "key010" */
extern Sound DAT_0034179c;
extern int DAT_0034b590;
Pane *FUN_001026b8(Layout *, const char *);
Layout *FUN_001039d8(void *, const char *, int);
void FUN_000ffb3c(Pane *, int hidden);
void FUN_001b1c44(Sound *, int);
unsigned char FUN_001b1f7c(Sound *, int);
void FUN_001b413c(Sound *, float level, float step);
int FUN_0021dc84(Speaker *);
void FUN_0026d5fc(Scene *, int state);
}

static inline void HidePart(Scene *self, const char *name, int hidden)
{
    FUN_000ffb3c(FUN_001026b8(FUN_001039d8(self->layout, DAT_002fe240, 0), name), hidden);
}

static inline bool IsSpeaking(const Speaker *speaker)
{
    bool speaking = false;
    if (speaker->voice->id != NO_VOICE)
        speaking = FUN_001b1f7c(&DAT_0034179c, speaker->voice->id) != 0;
    return speaking;
}

/* Shows the key assignment while the speaker explains it, and turns the music down under the voice. */
extern "C" void FUN_0026ea04(Scene *self)
{
    if (self->frames == 0) {
        HidePart(self, DAT_002fe274, 1);
        HidePart(self, DAT_002fe280, 1);
        HidePart(self, DAT_002fe28c, 1);
        HidePart(self, DAT_002fe298, 1);
        HidePart(self, DAT_002fe2a4, 1);
        HidePart(self, DAT_002fe24c, 1);
        self->cursor->Hide(1);
        for (int i = 0; i < LINES; i++) {
            FUN_000ffb3c(self->lines[i].name, 1);
            FUN_000ffb3c(self->lines[i].value, 1);
        }
    }
    if (FUN_0021dc84(self->speaker)) {
        self->open = 0;
        FUN_001b1c44(&DAT_0034179c, SOUND_CLOSE);
        HidePart(self, DAT_002fe274, 0);
        HidePart(self, DAT_002fe280, 1);
        HidePart(self, DAT_002fe28c, 0);
        HidePart(self, DAT_002fe298, 1);
        HidePart(self, DAT_002fe2a4, 0);
        HidePart(self, DAT_002fe24c, 0);
        self->cursor->Hide(0);
    }
    bool speaking = IsSpeaking(self->speaker);
    if (speaking && !self->quiet) {
        FUN_001b413c(&DAT_0034179c, 0.2734375f, 0.1f);
        self->quiet = 1;
    } else if (!speaking && self->quiet) {
        FUN_001b413c(&DAT_0034179c, 1.0f, 0.3f);
        self->quiet = 0;
    }
    self->frames++;
    if (!self->open) {
        if (DAT_0034b590) {
            FUN_0026d5fc(self, self->nextState);
            self->changed = 1;
            FUN_0026d5fc(self, STATE_CLOSED);
        } else {
            FUN_0026d5fc(self, self->nextState);
            self->changed = 1;
        }
    }
}
