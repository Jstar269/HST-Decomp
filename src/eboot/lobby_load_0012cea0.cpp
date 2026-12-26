/* HSTMATCH module=EBOOT.BIN start=0x0012cea0 end=0x0012d3e8 symbol=FUN_0012cea0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Lobby::Load (lobby.cpp): picks the area and the room from the lobby table, then loads the clip boxes, lights, ground,
   collision, placement and sounds of the room and makes a gimmick for every placed motion object. */
struct Model {
    char pad00[0xc0];
    bool fading;            /* 0xc0 */
    float fade;             /* 0xc4 */
    char padc8[0xd0 - 0xc8];
    float alpha;            /* 0xd0 */
    char padd4[0xe0 - 0xd4];
};

struct ModelInfo {
    const char *path;       /* 0x00 */
};

struct ModelNode {
    char pad00[0x8c];
    ModelInfo *info;        /* 0x8c */
};

struct MotionObject {
    int motion;             /* 0x00 */
    char pad04[0x20 - 4];
    ModelNode node;         /* 0x20 */
};

struct MotionVector {
    MotionObject **data;
    unsigned size;
    unsigned capacity;
    unsigned Size() const { return size; }
};

struct Gimmick {
    char data[0x200];
};

struct CsvFile {
    int pad[4];
};

struct Camera {
    char data[0x2c0];
};

struct LobbyStage {
    char pad000[0x164];
    void *effects;          /* 0x164 */
};

struct Lobby {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void GetEffectPath(char *path);
    virtual void GetEmitterPath(char *path);
    MotionVector *GetMotionObject() { return &motions; }
    MotionVector *GetMotionObjectCol() { return &motionsCol; }
    Model *ground;          /* 0x0004 */
    bool fadeIn;            /* 0x0008 */
    Model *collision;       /* 0x000c */
    char pad0010[0x124 - 0x10];
    MotionVector motions;   /* 0x0124 */
    MotionVector motionsCol; /* 0x0130 */
    char pad013c[0xd28 - 0x13c];
    char dir[0x40];         /* 0x0d28 */
    char base[0x1390 - 0xd68]; /* 0x0d68 */
    int area;               /* 0x1390 */
    int room;               /* 0x1394 */
    CsvFile *table;         /* 0x1398 */
    int unk139c;
    int unk13a0[10];        /* 0x13a0 */
};

void *operator new(unsigned size);

extern "C" {
extern const int DAT_002daa90;      /* first area */
extern const int DAT_002daa94;      /* first room */
extern const char DAT_002daa98[];   /* "Lobby::Load(%d, %d, %d, %d)\n" */
extern const char DAT_002daab8[];   /* "data/lobby/lobby.csv" */
extern const char DAT_002daad0[];   /* "," */
extern const char DAT_002daad4[];   /* "data/lobby/" */
extern const char DAT_002daae0[];   /* "data/lobby/%s/setting/l%02d_areaclip.csv" */
extern const char DAT_002dab0c[];   /* "data/lobby/%s/setting/l%02d_courtlight.csv" */
extern const char DAT_002dab38[];   /* "data/lobby/%s/setting/l%02d_playerlight.csv" */
extern const char DAT_002dab64[];   /* "data/lobby/%s/setting/l%02d_fogsetting.csv" */
extern const char DAT_002dab90[];   /* "data/lobby/%s/ground/%s%s.i3r" */
extern const char DAT_002dabb0[];   /* "data/lobby/%s/ground/sourceimages/" */
extern const char DAT_002dabd4[];   /* "data/lobby/%s/ground/%s%s_col.i3r" */
extern const char DAT_002dabf8[];   /* "data/lobby/%s/attr/" */
extern const char DAT_002dac0c[];   /* "data/lobby/%s/ground/%s%s_col.i3c" */
extern const char DAT_002dac30[];   /* "data/lobby/%s/haichi/%s%s__haichi.i3m" */
extern const char DAT_002dac58[];   /* "ob" */
extern const char DAT_002dac5c[];   /* "_" */
extern Camera *DAT_00338714;
extern LobbyStage *DAT_0034a114;
int FUN_0000d62c(const char *text);
void *FUN_000114c0(void *p, int value, unsigned size);
int FUN_000143b0(char *out, const char *format, ...);
char *FUN_000149a8(char *out, const char *text);
char *FUN_00014cfc(const char *text, int c);
char *FUN_00014d64(const char *text, const char *part);
Camera *FUN_0005b670(Camera *);
Model *FUN_0005eaa8(Model *);
void FUN_0005f030(float value, Model *, int);
CsvFile *FUN_000649c0(CsvFile *);
bool FUN_00064bf4(CsvFile *, const char *path, int skip, const char *delimiter);
int FUN_000650e0(CsvFile *);
int FUN_000650e8(CsvFile *, int row);
const char *FUN_0006517c(CsvFile *, int row, int column);
void FUN_0012d3e8(const char *format, ...);
MotionObject **FUN_0012dbb8(MotionVector *, unsigned index);
void FUN_00140d58(Lobby *);
void FUN_001414e4(Lobby *, void *effects);
void FUN_001415e8(Lobby *, int room, const char *path);
void FUN_001424c4(Lobby *, const char *effectPath, const char *emitterPath);
void FUN_001428d4(Lobby *, int row, const char *court, const char *player, const char *ball, const char *fog);
void FUN_00142f90(Lobby *, const char *path, const char *images, int, int);
void FUN_001430c4(Lobby *, const char *path, const char *attributes, const char *collision);
void FUN_00143104(Lobby *, const char *path, const char *base, const char *dir, int collision, int, int);
void FUN_001c69d8(LobbyStage *, int index, int motion, Gimmick *);
Gimmick *FUN_00265e20(Gimmick *, ModelNode *model, ModelNode *collision);
}

static inline int Clamp(int value, int low, int high)
{
    return value < low ? low : high < value ? high : value;
}

static inline Model *NewModel()
{
    Model *model = new Model;
    if (model != 0)
        model = FUN_0005eaa8(model);
    return model;
}

extern "C" void FUN_0012cea0(Lobby *self, int area, int room, int from, int changed)
{
    FUN_0012d3e8(DAT_002daa98, area, room, from, changed);
    self->area = area - 1;
    self->room = room - 1;
    FUN_00140d58(self);
    CsvFile *table = new CsvFile;
    if (table != 0)
        table = FUN_000649c0(table);
    self->table = table;
    FUN_00064bf4(table, DAT_002daab8, 1, DAT_002daad0);
    int lastArea = FUN_000650e0(self->table) - 1;
    self->area = self->area < DAT_002daa90 ? DAT_002daa90 : lastArea < self->area ? lastArea : self->area;
    int lastRoom = FUN_000650e8(self->table, self->area) - 2;
    self->room = self->room < DAT_002daa94 ? DAT_002daa94 : lastRoom < self->room ? lastRoom : self->room;
    const char *name = FUN_0006517c(self->table, self->area, 0);
    const char *roomName = FUN_0006517c(self->table, self->area, self->room + 1);
    FUN_000149a8(self->dir, name);
    FUN_000149a8(self->base, DAT_002daad4);
    char path[256];
    FUN_000143b0(path, DAT_002daae0, name, self->area + 1);
    FUN_001415e8(self, self->room, path);
    char court[256];
    char player[256];
    char fog[256];
    FUN_000143b0(court, DAT_002dab0c, name, self->area + 1);
    FUN_000143b0(player, DAT_002dab38, name, self->area + 1);
    FUN_000143b0(fog, DAT_002dab64, name, self->area + 1);
    FUN_001428d4(self, self->room, court, player, 0, fog);
    self->ground = NewModel();
    self->collision = NewModel();
    char groundPath[128];
    char images[128];
    FUN_000143b0(groundPath, DAT_002dab90, name, name, roomName);
    FUN_000143b0(images, DAT_002dabb0, name);
    FUN_00142f90(self, groundPath, images, 0, 1);
    char colPath[128];
    char attributes[128];
    char colData[128];
    FUN_000143b0(colPath, DAT_002dabd4, name, name, roomName);
    FUN_000143b0(attributes, DAT_002dabf8, name);
    FUN_000143b0(colData, DAT_002dac0c, name, name, roomName);
    FUN_001430c4(self, colPath, attributes, colData);
    if (self->ground != 0)
        self->ground->alpha = 0.0f;
    FUN_000143b0(path, DAT_002dac30, name, name, roomName);
    FUN_00143104(self, path, DAT_002daad4, name, 0, 1, 1);
    FUN_00143104(self, path, DAT_002daad4, name, 1, 1, 1);
    for (unsigned i = 0; i < self->GetMotionObject()->Size(); i++) {
        MotionObject *object = *FUN_0012dbb8(self->GetMotionObject(), i);
        ModelNode *model = object != 0 ? &object->node : 0;
        MotionObject *other = *FUN_0012dbb8(self->GetMotionObjectCol(), i);
        ModelNode *collision = other != 0 ? &other->node : 0;
        int index = -1;
        char *part = FUN_00014cfc(model->info->path, '/');
        if (part != 0) {
            char text[64];
            FUN_000149a8(text, part + 1);
            part = FUN_00014d64(text, DAT_002dac58);
            if (part != 0) {
                char *end = FUN_00014d64(part, DAT_002dac5c);
                if (part != 0)            /* as in the original: tests the wrong pointer */
                    *end = '\0';
                index = FUN_0000d62c(part + 2);
            }
        }
        int motion = object != 0 ? object->motion : 0;
        Gimmick *gimmick = new Gimmick;
        if (gimmick != 0)
            gimmick = FUN_00265e20(gimmick, model, collision);
        FUN_001c69d8(DAT_0034a114, index, motion, gimmick);
    }
    char effectPath[256];
    char emitterPath[256];
    self->GetEffectPath(effectPath);
    self->GetEmitterPath(emitterPath);
    FUN_001424c4(self, effectPath, emitterPath);
    FUN_000114c0(self->unk13a0, 0, sizeof(self->unk13a0));
    Camera *camera = new Camera;
    if (camera != 0)
        camera = FUN_0005b670(camera);
    DAT_00338714 = camera;
    FUN_001414e4(self, DAT_0034a114->effects);
    if (self->fadeIn) {
        FUN_0005f030(0.0f, self->ground, 0);
        self->ground->fading = true;
        self->ground->fade = 1.0f;
        self->ground->alpha = self->ground->fade;
    }
}
