/* HSTMATCH module=EBOOT.BIN start=0x001f2f08 end=0x001f3144 symbol=FUN_001f2f08 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define MAX_PLAYERS 4
#define MAX_MARKERS 2
#define SCREEN_CENTRE_X 240.0f
#define SCREEN_CENTRE_Y 136.0f

struct PlayerLook;
struct PlayerModel;
struct SlotManager;
struct Heap;

extern "C" void FUN_001ee0f8(PlayerLook *look);

/* Object with a virtual destructor in slot 2. */
struct Object {
    virtual ~Object();
};

struct PlayerLook {
    ~PlayerLook() { FUN_001ee0f8(this); }
};

struct Tag {};

struct IntVec {
    int *data;
    int size;

    void Shrink(int n, Tag) { size -= n; }
    void Clear() { int n = size; Shrink(n, Tag()); }
};

struct Marker {
    char pad00[0xe4];
};

struct Stage {
    char pad00[0x90];
    Object *effect;         /* 0x90 */

    void ReleaseEffect()
    {
        if (effect != 0) {
            delete effect;
            effect = 0;
        }
    }
};

struct Scene {
    char pad0000[0x39c];
    void *buffer;                       /* 0x039c */
    PlayerModel *models[MAX_PLAYERS];   /* 0x03a0 */
    PlayerLook *looks[MAX_PLAYERS];     /* 0x03b0 */
    int unk03c0;
    char pad03c4[0x510 - 0x3c4];
    Object *view;                       /* 0x0510 */
    char pad0514[0x584 - 0x514];
    Stage *stage;                       /* 0x0584 */
    char pad0588[0x10fc - 0x588];
    Marker markers[MAX_MARKERS];        /* 0x10fc */
    char pad12c4[0x1368 - 0x12c4];
    char *work;                          /* 0x1368 */
    char pad136c[0x8184 - 0x136c];
    IntVec events;                      /* 0x8184 */
};

struct Pane {
    char pad00[0x60];
    float x;                /* 0x60 */
    float y;                /* 0x64 */
};

struct PaneList {
    int unk00;
    Pane **panes;           /* 0x04 */
    char pad08[0x74 - 0x08];
    float scaleX;           /* 0x74 */
    float scaleY;           /* 0x78 */

    void ResetScale()
    {
        scaleX = 1.0f;
        scaleY = 1.0f;
    }
};

struct Session {
    char pad00[0xa8];
    SlotManager *slots;     /* 0xa8 */
};

extern "C" {
extern char DAT_0030ab9c;
extern char DAT_0030ebf4;
extern Session *DAT_003386b0;
extern PaneList *DAT_003415ac;
void FUN_000104e0(void *memory);
void FUN_0001bfb4(char *loader, int start, int size);
void FUN_0001cb88(char *loader);
int FUN_0001cbfc(void);
int FUN_0001cc54(void);
void FUN_00092ff8(PlayerModel *model);
void FUN_001b5758(SlotManager *slots, int index);
void FUN_001f4bbc(Scene *self);
void FUN_001fb44c(Scene *self);
void FUN_001fb7cc(Marker *marker);
}

template <class T> static inline void Release(T *&object)
{
    if (object != 0) {
        delete object;
        object = 0;
    }
}

/* Frees everything the match scene made. */
extern "C" void FUN_001f2f08(Scene *self)
{
    FUN_001fb44c(self);
    FUN_001f4bbc(self);
    if (DAT_003415ac != 0) {
        DAT_003415ac->ResetScale();
        PaneList *list = DAT_003415ac;
        list->panes[0]->x = SCREEN_CENTRE_X;
        list->panes[0]->y = SCREEN_CENTRE_Y;
    }
    FUN_0001cb88(&DAT_0030ebf4);
    self->events.Clear();
    Release(self->work);
    self->stage->ReleaseEffect();
    Release(self->view);
    SlotManager *slots = DAT_003386b0 != 0 ? DAT_003386b0->slots : 0;
    for (int i = 0; i < MAX_MARKERS; i++) {
        FUN_001fb7cc(&self->markers[i]);
    }
    for (int i = MAX_PLAYERS - 1; i >= 0; i--) {
        if (self->models[i] != 0) {
            if (slots != 0) {
                FUN_001b5758(slots, i);
            }
            FUN_00092ff8(self->models[i]);
            Release(self->looks[i]);
            self->models[i] = 0;
        } else {
            Release(self->looks[i]);
        }
    }
    self->unk03c0 = 0;
    if (self->buffer != 0) {
        int start = FUN_0001cbfc();
        FUN_0001bfb4(&DAT_0030ab9c, start, FUN_0001cc54());
        if (self->buffer != 0) {
            FUN_000104e0(self->buffer);
            self->buffer = 0;
        }
    }
}
