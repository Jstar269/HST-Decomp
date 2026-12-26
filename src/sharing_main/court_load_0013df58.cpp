/* HSTMATCH module=hstp_trans_main.prx start=0x0013df58 end=0x0013f3ec symbol=FUN_0013df58 lang=c++ data=0x00382548 */
/* Reconstruction by an AI agent: port of court_load_0013293c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Loads a court: its row of court.csv, the light, the ground with its collision, the gallery, the gimmicks, the objects,
   the lens flare and the umpire. The advertising court (DAT_003e19f8) has files of its own and no gallery or gimmicks. */
#include "hst/court_setup.h"

extern "C" {
extern const char DAT_003824e4[];       /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00382520[];       /* "Court.cpp" */
void FUN_0013d9d8(const char *, ...);
}

#define ASSERT(cond, line)                                              \
    do {                                                                \
        if (!(cond)) {                                                  \
            FUN_0013d9d8(DAT_003824e4, #cond, DAT_00382520, line);      \
            for (;;)                                                    \
                ;                                                       \
        }                                                               \
    } while (0)

struct CsvFile;

struct Rules {
    char pad00[0x45];
    unsigned char singles;  /* 0x45 */
    bool IsDoubles() const { return !singles; }
};

struct LightMgr;

extern "C" {
extern char DAT_003b7ebc[];             /* loader of the packed files */
extern char DAT_003b3e6c[];             /* heap of the loader */
extern char *DAT_003e95e4;              /* name of the court */
extern int DAT_003e95e8;                /* kind of the ground */
extern char *DAT_003e95ec;
extern int DAT_0037c3dc;
extern unsigned char DAT_003e19f8;      /* advertising court */
extern Rules *DAT_003e1e84;
extern LightMgr *DAT_003da704;
extern const Mat4 DAT_002cc260;
extern signed char DAT_003eaf88;        /* judge */

void FUN_0013dbf0(CourtLoader *);
void FUN_0001c5f4(void *, const char *, ...);
void FUN_0001c73c(void *);
void *FUN_0001c848(void);
unsigned FUN_0001c8a0(void);
void FUN_0001bb2c(void *, void *, unsigned);
void *FUN_00010184(unsigned, unsigned);
void FUN_000104e0(void *);
void *FUN_00000a90(unsigned);
void FUN_000143b0(char *, const char *, ...);
int FUN_00014934(const char *, const char *);
char *FUN_000149a8(char *, const char *);
unsigned FUN_00014a40(const char *);
void FUN_00065884(CsvFile *);
void FUN_000658cc(CsvFile *, int);
void FUN_0006594c(CsvFile *);
int FUN_00065ab8(CsvFile *, const char *, int, const char *);
int FUN_00065fa4(CsvFile *);
int FUN_00066038(CsvFile *, int row, int column);
float FUN_000660f0(CsvFile *, int row, int column);
const char *FUN_000661a8(CsvFile *, int row, int column);
void FUN_0014dfbc(Ground *, int, const char *, const char *, const char *, const char *);
void FUN_0014e738(Ground *, const char *, const char *, int, int);
void FUN_0014e86c(Ground *, const char *, const char *, const char *);
void FUN_0014d6f0(Ground *);
void FUN_00142e8c(CourtLoader *);
void FUN_00142ed8(CourtLoader *, int);
void FUN_0014cd64(Ground *, const char *);
void FUN_00151a24(Ground *, const char *);
int FUN_00151ce0(Ground *, int, Vector<Vec4 *> *);
ModelActor *FUN_0005f898(ModelActor *);
ModelMotor *FUN_000559f4(ModelMotor *);
GalleryPerson *FUN_00277ca0(GalleryPerson *);
BreakGimmick *FUN_0025671c(BreakGimmick *, int);
LensFlare *FUN_002109a4(LensFlare *, int);
Umpire *FUN_001e82b4(Umpire *);
extern const char DAT_0038252c[];       /* "game/200_court/umpire.xb" */
void FUN_002793d0(GalleryPerson *, int, int, int);
void FUN_0001ef34(CourtLoader *, void *);
void FUN_0004d644(Mat4 *, const Mat4 *, float);
void FUN_002577c4(BreakGimmick *, const Vec4 *);
void FUN_0025787c(BreakGimmick *, const Mat4 *);
void FUN_00055b64(ModelMotor *, const Mat4 *);
void FUN_00147fbc(Vector<Vec4 *> *, int);
void FUN_0013f724(CourtLoader *);
void FUN_0013f3ec(CourtLoader *, int, int);
void FUN_0013f468(CourtLoader *, int, int);
void FUN_0005d9a4(LightMgr *, int, Vec4 *, Vec4 *);
void FUN_00210f28(LensFlare *, float, float);
void FUN_001e9de0(Umpire *, int);
float FUN_0000c6f4(float, float);
float FUN_0000bf4c(float);
float FUN_0000bc4c(float);
void FUN_001485b4(Vector<CameraTime> *, const CameraTime *, GrowTag);
void FUN_001484f8(Vector<GalleryRow> *, const GalleryRow *, GrowTag);
void FUN_00148380(Vector<EscapeRow> *, const EscapeRow *, GrowTag);
void FUN_0014843c(Vector<BreakRow> *, const BreakRow *, GrowTag);
void FUN_001482d4(Vector<GalleryPerson *> *, GalleryPerson *const *, GrowTag);
void FUN_00148228(Vector<BreakGimmick *> *, BreakGimmick *const *, GrowTag);
void FUN_00147f10(Vector<ModelMotor *> *, ModelMotor *const *, GrowTag);
}

struct CsvFile {
    int pad[4];
    CsvFile() { FUN_00065884(this); }
    ~CsvFile() { FUN_000658cc(this, -1); }
    unsigned char Open(const char *path, int header = 1, const char *separators = ",")
    {
        return FUN_00065ab8(this, path, header, separators);
    }
    void Close() { FUN_0006594c(this); }
    int Rows() { return FUN_00065fa4(this); }
    int Int(int row, int column) { return FUN_00066038(this, row, column); }
    float Float(int row, int column) { return FUN_000660f0(this, row, column); }
    const char *Text(int row, int column) { return FUN_000661a8(this, row, column); }
};

/* Points of a route. */
struct Points : Vector<Vec4 *> {
    Points()
    {
        data = 0;
        size = 0;
        capacity = 0;
    }
    ~Points() { FUN_00147fbc(this, 0); }
};

template <class T> inline void Construct(T *p, const T &x, GrowTag)
{
    new (p) T(x);
}

static inline void PushBack(Vector<CameraTime> &v, const CameraTime &x)
{
    if (v.size < v.capacity) {
        Construct(v.data + v.size, x, GrowTag());
        ++v.size;
    } else {
        FUN_001485b4(&v, &x, GrowTag());
    }
}

static inline void PushBack(Vector<GalleryRow> &v, const GalleryRow &x)
{
    if (v.size < v.capacity) {
        Construct(v.data + v.size, x, GrowTag());
        ++v.size;
    } else {
        FUN_001484f8(&v, &x, GrowTag());
    }
}

static inline void PushBack(Vector<EscapeRow> &v, const EscapeRow &x)
{
    if (v.size < v.capacity) {
        Construct(v.data + v.size, x, GrowTag());
        ++v.size;
    } else {
        FUN_00148380(&v, &x, GrowTag());
    }
}

static inline void PushBack(Vector<BreakRow> &v, const BreakRow &x)
{
    if (v.size < v.capacity) {
        Construct(v.data + v.size, x, GrowTag());
        ++v.size;
    } else {
        FUN_0014843c(&v, &x, GrowTag());
    }
}

static inline void PushBack(Vector<GalleryPerson *> &v, GalleryPerson *const &x)
{
    if (v.size < v.capacity) {
        ++v.size;
        v.data[v.size - 1] = x;
    } else {
        FUN_001482d4(&v, &x, GrowTag());
    }
}

static inline void PushBack(Vector<BreakGimmick *> &v, BreakGimmick *const &x)
{
    if (v.size < v.capacity) {
        ++v.size;
        v.data[v.size - 1] = x;
    } else {
        FUN_00148228(&v, &x, GrowTag());
    }
}

static inline void PushBack(Vector<ModelMotor *> &v, ModelMotor *const &x)
{
    if (v.size < v.capacity) {
        ++v.size;
        v.data[v.size - 1] = x;
    } else {
        FUN_00147f10(&v, &x, GrowTag());
    }
}

/* The constructors return the object. */
static inline ModelActor *NewModelActor(void)
{
    ModelActor *mem = (ModelActor *)operator new(sizeof(ModelActor));
    if (mem)
        mem = FUN_0005f898(mem);
    return mem;
}

static inline ModelMotor *NewModelMotor(void)
{
    ModelMotor *mem = (ModelMotor *)operator new(sizeof(ModelMotor));
    if (mem)
        mem = FUN_000559f4(mem);
    return mem;
}

static inline GalleryPerson *NewGalleryPerson(void)
{
    GalleryPerson *mem = (GalleryPerson *)operator new(sizeof(GalleryPerson));
    if (mem)
        mem = FUN_00277ca0(mem);
    return mem;
}

static inline BreakGimmick *NewBreakGimmick(Vector<BreakRow> &rows, int i)
{
    BreakGimmick *mem = (BreakGimmick *)operator new(sizeof(BreakGimmick));
    if (mem)
        mem = FUN_0025671c(mem, rows[i].kind);
    return mem;
}

static inline LensFlare *NewLensFlare(int index)
{
    LensFlare *mem = (LensFlare *)operator new(sizeof(LensFlare));
    if (mem)
        mem = FUN_002109a4(mem, index);
    return mem;
}

static inline Umpire *NewUmpire(void)
{
    Umpire *mem = (Umpire *)operator new(sizeof(Umpire));
    if (mem)
        mem = FUN_001e82b4(mem);
    return mem;
}

/* Work memory of the loader while one packed file is open. */
#define LOAD_WORK_SIZE 0xc8000

static inline void *BeginLoad(void)
{
    void *work = FUN_00010184(64, LOAD_WORK_SIZE);
    FUN_0001bb2c(DAT_003b3e6c, work, LOAD_WORK_SIZE);
    return work;
}

static inline void EndLoad(void *work)
{
    void *heap = FUN_0001c848();
    FUN_0001bb2c(DAT_003b3e6c, heap, FUN_0001c8a0());
    if (work)
        FUN_000104e0(work);
}

static inline int Rand(unsigned &seed)
{
    seed = seed * 0x343fd + 0x269ec3;
    return (seed >> 16) & 0x7fff;
}

static inline char *CopyText(const char *text)
{
    return (char *)FUN_00000a90(FUN_00014a40(text) + 1);
}

/* Turns the flare to the first light. */
static inline void AimFlare(CourtLoader *self)
{
    Vec4 dir;
    FUN_0005d9a4(DAT_003da704, 0, &dir, 0);
    float yaw = FUN_0000c6f4(-dir.x, -dir.z);
    dir.z = dir.x * -FUN_0000bf4c(yaw) - dir.z * FUN_0000bc4c(yaw);
    FUN_00210f28(self->flare, FUN_0000c6f4(dir.y, dir.z), yaw);
}

static inline void LoadUmpire(CourtLoader *self)
{
    void *work = BeginLoad();
    FUN_0001c5f4(DAT_003b7ebc, DAT_0038252c);
    self->umpire = NewUmpire();
    FUN_0001ef34(self, self->umpire);
    Umpire *umpire = self->umpire;
    Placement place = self->ground.umpirePlace;
    umpire->place.xx = place.xx;
    umpire->place.xy = place.xy;
    umpire->place.xz = place.xz;
    umpire->place.xw = place.xw;
    umpire->place.yx = place.yx;
    umpire->place.yy = place.yy;
    umpire->place.yz = place.yz;
    umpire->place.yw = place.yw;
    umpire->place.zx = place.zx;
    umpire->place.zy = place.zy;
    umpire->place.zz = place.zz;
    umpire->place.zw = place.zw;
    umpire->place.tx = place.tx;
    umpire->place.ty = place.ty;
    umpire->place.tz = place.tz;
    umpire->place.tw = place.tw;
    FUN_001e9de0(self->umpire, DAT_003eaf88);
    if (self->ground.umpireTexture >= 0)
        self->umpire->texture = self->ground.umpireTextures[self->ground.umpireTexture];
    FUN_0001c73c(DAT_003b7ebc);
    EndLoad(work);
}

#define DEGREE 0.017453292f

extern "C" bool FUN_0013df58(CourtLoader *self, int number)
{
    self->number = number;
    FUN_0013dbf0(self);
    FUN_0001c5f4(DAT_003b7ebc, "game/200_court/1_courtsetting.xb");
    int nodes;
    {
        CsvFile csv;
        unsigned char readflag = csv.Open("data/court/court.csv");
        ASSERT(readflag, 274);
        DAT_003e95e4 = CopyText(csv.Text(number, 0));
        FUN_000149a8(DAT_003e95e4, csv.Text(number, 0));
        if (FUN_00014934("CLAY", csv.Text(number, 1)) == 0)
            DAT_003e95e8 = 2;
        else if (FUN_00014934("HARD", csv.Text(number, 1)) == 0)
            DAT_003e95e8 = 1;
        else
            DAT_003e95e8 = 0;
        DAT_003e95ec = CopyText(csv.Text(number, 2));
        FUN_000149a8(DAT_003e95ec, csv.Text(number, 2));
        if (csv.Int(number, 3))
            self->unk141e = 1;
        else
            self->unk141e = 0;
        self->unk1420 = csv.Float(number, 4);
        self->unk1424 = csv.Float(number, 5);
        self->unk1428 = csv.Float(number, 6);
        const char *name = DAT_003e95e4;
        FUN_000149a8(self->ground.dir, name);
        FUN_000149a8(self->ground.base, "data/court/");
        FUN_0014dfbc(&self->ground, number, "data/court/courtlight.csv", "data/court/playerlight.csv",
                     "data/court/balllight.csv", "data/court/fogsetting.csv");
        if (csv.Open("data/court/camera_time.csv")) {
            for (int i = 0; i < csv.Rows(); i++) {
                CameraTime row;
                row.time[0] = csv.Int(i, 1);
                row.time[1] = csv.Int(i, 2);
                row.time[2] = csv.Int(i, 3);
                PushBack(self->cameraTimes, row);
            }
        }
        FUN_0001c73c(DAT_003b7ebc);

        if (!DAT_003e19f8 && self->withGimmicks) {
            void *work = BeginLoad();
            FUN_0001c5f4(DAT_003b7ebc, "game/200_court/court%02d.xb", self->number);
            self->ground.model = NewModelActor();
            self->ground.collision = NewModelActor();
            char path[128];
            FUN_000143b0(path, "data/court/%s/ground/%s.i3r", name, name);
            char dir[128];
            FUN_000143b0(dir, "data/court/%s/ground/sourceimages/", name);
            FUN_0014e738(&self->ground, path, dir, 0, 0);
            char collision[128];
            FUN_000143b0(collision, "data/court/%s/ground/%s_col.i3r", name, name);
            char attributes[128];
            FUN_000143b0(attributes, "data/court/%s/attr/", name);
            char collisionData[128];
            FUN_000143b0(collisionData, "data/court/%s/ground/%s_col.i3c", name, name);
            FUN_0014e86c(&self->ground, collision, attributes, collisionData);
            FUN_0014d6f0(&self->ground);
            FUN_00142e8c(self);
            FUN_00142ed8(self, 0);
            FUN_0001c73c(DAT_003b7ebc);
            EndLoad(work);
            if (!DAT_003e1e84->IsDoubles() && !DAT_003e19f8) {
                FUN_0001c5f4(DAT_003b7ebc, "game/200_court/court%02d_gallery.xb", self->number);
                char area[256];
                FUN_000143b0(area, "data/court/%s/setting/c%02d_galleryarea.dat", name, number);
                FUN_0014cd64(&self->ground, area);
                csv.Close();
                char list[256];
                FUN_000143b0(list, "data/court/%s/setting/c%02d_gallery.csv", name, self->number);
                if (csv.Open(list)) {
                    for (int i = 0; i < csv.Rows(); i++) {
                        GalleryRow row;
                        row.kind = csv.Int(i, 0);
                        row.place = csv.Int(i, 1);
                        row.unk08 = csv.Int(i, 2);
                        row.unk0c = csv.Int(i, 3);
                        PushBack(self->galleryRows, row);
                    }
                }
                for (int i = 0; i < self->galleryRows.size; i++) {
                    GalleryPerson *person = NewGalleryPerson();
                    if (i == 0)
                        FUN_002793d0(person, self->galleryRows[i].kind, self->galleryRows[i].place, 1);
                    else
                        FUN_002793d0(person, self->galleryRows[i].kind, self->galleryRows[i].place, 0);
                    person->SetScale(self->ground.scale.x, self->ground.scale.y);
                    PushBack(self->gallery, person);
                    FUN_0001ef34(self, person);
                }
                FUN_0001c73c(DAT_003b7ebc);
            }
        } else {
            void *work = BeginLoad();
            FUN_0001c5f4(DAT_003b7ebc, "game/201_court/court%02d.xb", self->number);
            self->ground.model = NewModelActor();
            self->ground.collision = NewModelActor();
            char path[128];
            FUN_000143b0(path, "data/adcourt/%s/ground/%s.i3r", name, name);
            char dir[128];
            FUN_000143b0(dir, "data/adcourt/%s/ground/sourceimages/", name);
            FUN_0014e738(&self->ground, path, dir, 0, 0);
            char collision[128];
            FUN_000143b0(collision, "data/adcourt/%s/ground/%s_col.i3r", name, name);
            char attributes[128];
            FUN_000143b0(attributes, "data/adcourt/%s/attr/", name);
            char collisionData[128];
            FUN_000143b0(collisionData, "data/adcourt/%s/ground/%s_col.i3c", name, name);
            FUN_0014e86c(&self->ground, collision, attributes, collisionData);
            FUN_0014d6f0(&self->ground);
            FUN_00142e8c(self);
            FUN_00142ed8(self, 0);
            FUN_0001c73c(DAT_003b7ebc);
            EndLoad(work);
        }

        if (!DAT_003e19f8 && self->withGimmicks) {
            void *work = FUN_00010184(64, LOAD_WORK_SIZE);
            FUN_0001bb2c(DAT_003b3e6c, work, LOAD_WORK_SIZE);
            FUN_0001c5f4(DAT_003b7ebc, "game/200_court/court%02d_gimmick.xb", self->number);
            char path[512];
            FUN_000143b0(path, "data/court/%s/setting/c%02d_route.dat", name, self->number);
            FUN_00151a24(&self->ground, path);
            csv.Close();
            FUN_000143b0(path, "data/court/%s/setting/c%02d_escape_gimmick.csv", name, self->number);
            if (csv.Open(path)) {
                for (int i = 0; i < csv.Rows(); i++) {
                    EscapeRow row;
                    row.unk00[0] = csv.Int(i, 1);
                    row.unk00[1] = csv.Int(i, 2);
                    row.unk00[2] = csv.Int(i, 3);
                    row.unk00[3] = csv.Int(i, 4);
                    row.unk10 = csv.Float(i, 5);
                    row.unk14 = csv.Float(i, 6);
                    row.unk18[0] = csv.Int(i, 7);
                    row.unk18[1] = csv.Int(i, 8);
                    row.unk18[2] = csv.Int(i, 9);
                    PushBack(self->escapeRows, row);
                }
            }
            csv.Close();
            FUN_000143b0(path, "data/court/%s/setting/c%02d_break_gimmick.csv", name, self->number);
            if (csv.Open(path)) {
                for (int i = 0; i < csv.Rows(); i++) {
                    BreakRow row;
                    row.kind = csv.Int(i, 1);
                    row.place = csv.Int(i, 2);
                    row.angle = csv.Int(i, 3);
                    row.angleRange = csv.Int(i, 4);
                    PushBack(self->breakRows, row);
                }
            }
            for (int i = 0; i < self->breakRows.size; i++) {
                BreakGimmick *gimmick = NewBreakGimmick(self->breakRows, i);
                Points points;
                Mat4 place = DAT_002cc260;
                FUN_00151ce0(&self->ground, self->breakRows[i].place, &points);
                Vec4 pos = *points.data[0];
                int range = self->breakRows[i].angleRange;
                int angle = range == 0 ? 0 : Rand(self->seed) % self->breakRows[i].angleRange;
                FUN_0004d644(&place, &DAT_002cc260, DEGREE * (angle + self->breakRows[i].angle));
                place.r3 = pos;
                FUN_002577c4(gimmick, &pos);
                FUN_0025787c(gimmick, &place);
                gimmick->SetScale(self->ground.scale.x, self->ground.scale.y);
                PushBack(self->gimmicks, gimmick);
                FUN_0001ef34(self, gimmick);
                ModelMotor *model = NewModelMotor();
                model->Attach(gimmick->motion);
                FUN_00055b64(model, &place);
                gimmick->SetModel(model, self->ground.textures);
                PushBack(self->motors, model);
            }
            FUN_0013f724(self);
            FUN_0001c73c(DAT_003b7ebc);
            EndLoad(work);
        }

        if (!DAT_003e19f8 && self->withGimmicks) {
            for (int i = 0; i < 2; i++) {
                void *work = BeginLoad();
                FUN_0001c5f4(DAT_003b7ebc, "game/200_court/court%02d_obj_%d.xb", self->number, i);
                FUN_0013f468(self, self->number, i);
                FUN_0001c73c(DAT_003b7ebc);
                EndLoad(work);
            }
            FUN_0001c5f4(DAT_003b7ebc, "game/200_court/lensflare.xb");
            self->flare = NewLensFlare(1);
            FUN_0001c73c(DAT_003b7ebc);
            AimFlare(self);
        } else {
            for (int i = 0; i < 2; i++) {
                void *work = BeginLoad();
                FUN_0001c5f4(DAT_003b7ebc, "game/201_court/court%02d_obj_%d.xb", self->number, i);
                FUN_0013f3ec(self, self->number, i);
                FUN_0001c73c(DAT_003b7ebc);
                EndLoad(work);
            }
            FUN_0001c5f4(DAT_003b7ebc, "game/201_court/lensflare.xb");
            self->flare = NewLensFlare(1);
            FUN_0001c73c(DAT_003b7ebc);
            AimFlare(self);
        }

        if (self->ground.hasUmpire) {
            LoadUmpire(self);
        }
        DAT_0037c3dc = (DAT_003e95e8 + 3) % 3;
        nodes = self->ground.model->data->nodes;
    }
    return nodes != 0;
}
