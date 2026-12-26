/* HSTMATCH module=hstp_trans_main.prx start=0x0013830c end=0x001388e8 symbol=FUN_0013830c lang=c++ */
/* Reconstruction by an AI agent: port of lobby_load_0012cea0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern const char DAT_00381bc4[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00381bf4[];   /* source file name */
extern const char DAT_00381bf0[];   /* "ret" */
extern const char DAT_00381d84[];   /* "GetMotionObject()->size() == GetMotionObjectCol()->size()" */
extern const char DAT_00381dc8[];   /* "index >= 0" */
extern const int DAT_00381b80;      /* first area */
extern const int DAT_00381b84;      /* first room */
extern const char DAT_00381b88[];   /* "Lobby::Load(%d, %d, %d, %d)\n" */
extern const char DAT_00381ba8[];   /* "data/lobby/lobby.csv" */
extern const char DAT_00381bc0[];   /* "," */
extern const char DAT_00381c00[];   /* "data/lobby/" */
extern const char DAT_00381c0c[];   /* "data/lobby/%s/setting/l%02d_areaclip.csv" */
extern const char DAT_00381c38[];   /* "data/lobby/%s/setting/l%02d_courtlight.csv" */
extern const char DAT_00381c64[];   /* "data/lobby/%s/setting/l%02d_playerlight.csv" */
extern const char DAT_00381c90[];   /* "data/lobby/%s/setting/l%02d_fogsetting.csv" */
extern const char DAT_00381cbc[];   /* "data/lobby/%s/ground/%s%s.i3r" */
extern const char DAT_00381cdc[];   /* "data/lobby/%s/ground/sourceimages/" */
extern const char DAT_00381d00[];   /* "data/lobby/%s/ground/%s%s_col.i3r" */
extern const char DAT_00381d24[];   /* "data/lobby/%s/attr/" */
extern const char DAT_00381d38[];   /* "data/lobby/%s/ground/%s%s_col.i3c" */
extern const char DAT_00381d5c[];   /* "data/lobby/%s/haichi/%s%s__haichi.i3m" */
extern const char DAT_00381dc0[];   /* "ob" */
extern const char DAT_00381dc4[];   /* "_" */
extern Camera *DAT_003e1a54;
extern LobbyStage *DAT_003f344c;
int FUN_0000d644(const char *text);
void *FUN_000114c0(void *p, int value, unsigned size);
int FUN_000143b0(char *out, const char *format, ...);
char *FUN_000149a8(char *out, const char *text);
char *FUN_00014cfc(const char *text, int c);
char *FUN_00014d64(const char *text, const char *part);
Camera *FUN_0005c2f8(Camera *);
Model *FUN_0005f898(Model *);
void FUN_0005fe20(float value, Model *, int);
CsvFile *FUN_00065884(CsvFile *);
bool FUN_00065ab8(CsvFile *, const char *path, int skip, const char *delimiter);
int FUN_00065fa4(CsvFile *);
int FUN_00065fac(CsvFile *, int row);
const char *FUN_000661a8(CsvFile *, int row, int column);
void FUN_001388e8(const char *format, ...);
MotionObject **FUN_001390b8(MotionVector *, unsigned index);
void FUN_0014c3a4(Lobby *);
void FUN_0014cb30(Lobby *, void *effects);
void FUN_0014cc34(Lobby *, int room, const char *path);
void FUN_0014db8c(Lobby *, const char *effectPath, const char *emitterPath);
void FUN_0014dfbc(Lobby *, int row, const char *court, const char *player, const char *ball, const char *fog);
void FUN_0014e738(Lobby *, const char *path, const char *images, int, int);
void FUN_0014e86c(Lobby *, const char *path, const char *attributes, const char *collision);
void FUN_0014e8ac(Lobby *, const char *path, const char *base, const char *dir, int collision, int, int);
void FUN_001d4dd0(LobbyStage *, int index, int motion, Gimmick *);
Gimmick *FUN_00276d28(Gimmick *, ModelNode *model, ModelNode *collision);
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_001388e8(DAT_00381bc4, text, DAT_00381bf4, line); for (;;) {} } } while (0)

static inline int Clamp(int value, int low, int high)
{
    return value < low ? low : high < value ? high : value;
}

static inline Model *NewModel()
{
    Model *model = new Model;
    if (model != 0)
        model = FUN_0005f898(model);
    return model;
}

extern "C" void FUN_0013830c(Lobby *self, int area, int room, int from, int changed)
{
    FUN_001388e8(DAT_00381b88, area, room, from, changed);
    self->area = area - 1;
    self->room = room - 1;
    FUN_0014c3a4(self);
    CsvFile *table = new CsvFile;
    if (table != 0)
        table = FUN_00065884(table);
    self->table = table;
    bool ret = FUN_00065ab8(table, DAT_00381ba8, 1, DAT_00381bc0);
    HST_ASSERT(ret, DAT_00381bf0, 179);
    int lastArea = FUN_00065fa4(self->table) - 1;
    self->area = self->area < DAT_00381b80 ? DAT_00381b80 : lastArea < self->area ? lastArea : self->area;
    int lastRoom = FUN_00065fac(self->table, self->area) - 2;
    self->room = self->room < DAT_00381b84 ? DAT_00381b84 : lastRoom < self->room ? lastRoom : self->room;
    const char *name = FUN_000661a8(self->table, self->area, 0);
    const char *roomName = FUN_000661a8(self->table, self->area, self->room + 1);
    FUN_000149a8(self->dir, name);
    FUN_000149a8(self->base, DAT_00381c00);
    char path[256];
    FUN_000143b0(path, DAT_00381c0c, name, self->area + 1);
    FUN_0014cc34(self, self->room, path);
    char court[256];
    char player[256];
    char fog[256];
    FUN_000143b0(court, DAT_00381c38, name, self->area + 1);
    FUN_000143b0(player, DAT_00381c64, name, self->area + 1);
    FUN_000143b0(fog, DAT_00381c90, name, self->area + 1);
    FUN_0014dfbc(self, self->room, court, player, 0, fog);
    self->ground = NewModel();
    self->collision = NewModel();
    char groundPath[128];
    char images[128];
    FUN_000143b0(groundPath, DAT_00381cbc, name, name, roomName);
    FUN_000143b0(images, DAT_00381cdc, name);
    FUN_0014e738(self, groundPath, images, 0, 1);
    char colPath[128];
    char attributes[128];
    char colData[128];
    FUN_000143b0(colPath, DAT_00381d00, name, name, roomName);
    FUN_000143b0(attributes, DAT_00381d24, name);
    FUN_000143b0(colData, DAT_00381d38, name, name, roomName);
    FUN_0014e86c(self, colPath, attributes, colData);
    if (self->ground != 0)
        self->ground->alpha = 0.0f;
    FUN_000143b0(path, DAT_00381d5c, name, name, roomName);
    FUN_0014e8ac(self, path, DAT_00381c00, name, 0, 1, 1);
    FUN_0014e8ac(self, path, DAT_00381c00, name, 1, 1, 1);
    HST_ASSERT(self->GetMotionObject()->Size() == self->GetMotionObjectCol()->Size(), DAT_00381d84, 243);
    for (unsigned i = 0; i < self->GetMotionObject()->Size(); i++) {
        MotionObject *object = *FUN_001390b8(self->GetMotionObject(), i);
        ModelNode *model = object != 0 ? &object->node : 0;
        MotionObject *other = *FUN_001390b8(self->GetMotionObjectCol(), i);
        ModelNode *collision = other != 0 ? &other->node : 0;
        int index = -1;
        char *part = FUN_00014cfc(model->info->path, '/');
        if (part != 0) {
            char text[64];
            FUN_000149a8(text, part + 1);
            part = FUN_00014d64(text, DAT_00381dc0);
            if (part != 0) {
                char *end = FUN_00014d64(part, DAT_00381dc4);
                if (part != 0)            /* as in the original: tests the wrong pointer */
                    *end = '\0';
                index = FUN_0000d644(part + 2);
            }
        }
        HST_ASSERT(index >= 0, DAT_00381dc8, 265);
        int motion = object != 0 ? object->motion : 0;
        Gimmick *gimmick = new Gimmick;
        if (gimmick != 0)
            gimmick = FUN_00276d28(gimmick, model, collision);
        FUN_001d4dd0(DAT_003f344c, index, motion, gimmick);
    }
    char effectPath[256];
    char emitterPath[256];
    self->GetEffectPath(effectPath);
    self->GetEmitterPath(emitterPath);
    FUN_0014db8c(self, effectPath, emitterPath);
    FUN_000114c0(self->unk13a0, 0, sizeof(self->unk13a0));
    Camera *camera = new Camera;
    if (camera != 0)
        camera = FUN_0005c2f8(camera);
    DAT_003e1a54 = camera;
    FUN_0014cb30(self, DAT_003f344c->effects);
    if (self->fadeIn) {
        FUN_0005fe20(0.0f, self->ground, 0);
        self->ground->fading = true;
        self->ground->fade = 1.0f;
        self->ground->alpha = self->ground->fade;
    }
}
