/* HSTMATCH module=EBOOT.BIN start=0x0013293c end=0x00133da0 symbol=FUN_0013293c lang=c++ data=0x002db2f4 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Loads a court: its row of court.csv, the light, the ground with its collision, the gallery, the gimmicks, the objects,
   the lens flare and the umpire. The advertising court (DAT_003386b8) has files of its own and no gallery or gimmicks. */
#include "hst/court_setup.h"

struct CsvFile;

struct Rules {
    char pad00[0x45];
    unsigned char singles;  /* 0x45 */
    bool IsDoubles() const { return !singles; }
};

struct LightMgr;

extern "C" {
extern char DAT_0030ebf4[];             /* loader of the packed files */
extern char DAT_0030ab9c[];             /* heap of the loader */
extern char *DAT_003402a4;              /* name of the court */
extern int DAT_003402a8;                /* kind of the ground */
extern char *DAT_003402ac;
extern int DAT_002d5a8c;
extern unsigned char DAT_003386b8;      /* advertising court */
extern Rules *DAT_00338b44;
extern LightMgr *DAT_003313c4;
extern const Mat4 DAT_002bc410;
extern signed char DAT_00341c50;        /* judge */

void FUN_001325d4(CourtLoader *);
void FUN_0001ca58(void *, const char *, ...);
void FUN_0001cb88(void *);
void *FUN_0001cbfc(void);
unsigned FUN_0001cc54(void);
void FUN_0001bfb4(void *, void *, unsigned);
void *FUN_00010184(unsigned, unsigned);
void FUN_000104e0(void *);
void *FUN_00000a90(unsigned);
void FUN_000143b0(char *, const char *, ...);
int FUN_00014934(const char *, const char *);
char *FUN_000149a8(char *, const char *);
unsigned FUN_00014a40(const char *);
void FUN_000649c0(CsvFile *);
void FUN_00064a08(CsvFile *, int);
void FUN_00064a88(CsvFile *);
int FUN_00064bf4(CsvFile *, const char *, int, const char *);
int FUN_000650e0(CsvFile *);
int FUN_00065104(CsvFile *, int row, int column);
float FUN_00065140(CsvFile *, int row, int column);
const char *FUN_0006517c(CsvFile *, int row, int column);
void FUN_001428d4(Ground *, int, const char *, const char *, const char *, const char *);
void FUN_00142f90(Ground *, const char *, const char *, int, int);
void FUN_001430c4(Ground *, const char *, const char *, const char *);
void FUN_001420a4(Ground *);
void FUN_00137840(CourtLoader *);
void FUN_0013788c(CourtLoader *, int);
void FUN_00141718(Ground *, const char *);
void FUN_0014613c(Ground *, const char *);
int FUN_001463f8(Ground *, int, Vector<Vec4 *> *);
ModelActor *FUN_0005eaa8(ModelActor *);
ModelMotor *FUN_00054ed4(ModelMotor *);
GalleryPerson *FUN_00266d24(GalleryPerson *);
BreakGimmick *FUN_00246514(BreakGimmick *, int);
LensFlare *FUN_002021d4(LensFlare *, int);
Umpire *FUN_001da1d0(Umpire *);
extern const char DAT_002db2d8[];       /* "game/200_court/umpire.xb" */
void FUN_00268454(GalleryPerson *, int, int, int);
void FUN_0001f21c(CourtLoader *, void *);
void FUN_0004d2cc(Mat4 *, const Mat4 *, float);
void FUN_002475bc(BreakGimmick *, const Vec4 *);
void FUN_00247674(BreakGimmick *, const Mat4 *);
void FUN_00055044(ModelMotor *, const Mat4 *);
void FUN_0013c970(Vector<Vec4 *> *, int);
void FUN_001340d8(CourtLoader *);
void FUN_00133da0(CourtLoader *, int, int);
void FUN_00133e1c(CourtLoader *, int, int);
void FUN_0005cc18(LightMgr *, int, Vec4 *, Vec4 *);
void FUN_00202758(LensFlare *, float, float);
void FUN_001dbc40(Umpire *, int);
float FUN_0000c6dc(float, float);
float FUN_0000bf34(float);
float FUN_0000bc34(float);
void FUN_0013cf68(Vector<CameraTime> *, const CameraTime *, GrowTag);
void FUN_0013ceac(Vector<GalleryRow> *, const GalleryRow *, GrowTag);
void FUN_0013cd34(Vector<EscapeRow> *, const EscapeRow *, GrowTag);
void FUN_0013cdf0(Vector<BreakRow> *, const BreakRow *, GrowTag);
void FUN_0013cc88(Vector<GalleryPerson *> *, GalleryPerson *const *, GrowTag);
void FUN_0013cbdc(Vector<BreakGimmick *> *, BreakGimmick *const *, GrowTag);
void FUN_0013c8c4(Vector<ModelMotor *> *, ModelMotor *const *, GrowTag);
}

struct CsvFile {
    int pad[4];
    CsvFile() { FUN_000649c0(this); }
    ~CsvFile() { FUN_00064a08(this, -1); }
    unsigned char Open(const char *path, int header = 1, const char *separators = ",")
    {
        return FUN_00064bf4(this, path, header, separators);
    }
    void Close() { FUN_00064a88(this); }
    int Rows() { return FUN_000650e0(this); }
    int Int(int row, int column) { return FUN_00065104(this, row, column); }
    float Float(int row, int column) { return FUN_00065140(this, row, column); }
    const char *Text(int row, int column) { return FUN_0006517c(this, row, column); }
};

/* Points of a route. */
struct Points : Vector<Vec4 *> {
    Points()
    {
        data = 0;
        size = 0;
        capacity = 0;
    }
    ~Points() { FUN_0013c970(this, 0); }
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
        FUN_0013cf68(&v, &x, GrowTag());
    }
}

static inline void PushBack(Vector<GalleryRow> &v, const GalleryRow &x)
{
    if (v.size < v.capacity) {
        Construct(v.data + v.size, x, GrowTag());
        ++v.size;
    } else {
        FUN_0013ceac(&v, &x, GrowTag());
    }
}

static inline void PushBack(Vector<EscapeRow> &v, const EscapeRow &x)
{
    if (v.size < v.capacity) {
        Construct(v.data + v.size, x, GrowTag());
        ++v.size;
    } else {
        FUN_0013cd34(&v, &x, GrowTag());
    }
}

static inline void PushBack(Vector<BreakRow> &v, const BreakRow &x)
{
    if (v.size < v.capacity) {
        Construct(v.data + v.size, x, GrowTag());
        ++v.size;
    } else {
        FUN_0013cdf0(&v, &x, GrowTag());
    }
}

static inline void PushBack(Vector<GalleryPerson *> &v, GalleryPerson *const &x)
{
    if (v.size < v.capacity) {
        ++v.size;
        v.data[v.size - 1] = x;
    } else {
        FUN_0013cc88(&v, &x, GrowTag());
    }
}

static inline void PushBack(Vector<BreakGimmick *> &v, BreakGimmick *const &x)
{
    if (v.size < v.capacity) {
        ++v.size;
        v.data[v.size - 1] = x;
    } else {
        FUN_0013cbdc(&v, &x, GrowTag());
    }
}

static inline void PushBack(Vector<ModelMotor *> &v, ModelMotor *const &x)
{
    if (v.size < v.capacity) {
        ++v.size;
        v.data[v.size - 1] = x;
    } else {
        FUN_0013c8c4(&v, &x, GrowTag());
    }
}

/* The constructors return the object. */
static inline ModelActor *NewModelActor(void)
{
    ModelActor *mem = (ModelActor *)operator new(sizeof(ModelActor));
    if (mem)
        mem = FUN_0005eaa8(mem);
    return mem;
}

static inline ModelMotor *NewModelMotor(void)
{
    ModelMotor *mem = (ModelMotor *)operator new(sizeof(ModelMotor));
    if (mem)
        mem = FUN_00054ed4(mem);
    return mem;
}

static inline GalleryPerson *NewGalleryPerson(void)
{
    GalleryPerson *mem = (GalleryPerson *)operator new(sizeof(GalleryPerson));
    if (mem)
        mem = FUN_00266d24(mem);
    return mem;
}

static inline BreakGimmick *NewBreakGimmick(Vector<BreakRow> &rows, int i)
{
    BreakGimmick *mem = (BreakGimmick *)operator new(sizeof(BreakGimmick));
    if (mem)
        mem = FUN_00246514(mem, rows[i].kind);
    return mem;
}

static inline LensFlare *NewLensFlare(int index)
{
    LensFlare *mem = (LensFlare *)operator new(sizeof(LensFlare));
    if (mem)
        mem = FUN_002021d4(mem, index);
    return mem;
}

static inline Umpire *NewUmpire(void)
{
    Umpire *mem = (Umpire *)operator new(sizeof(Umpire));
    if (mem)
        mem = FUN_001da1d0(mem);
    return mem;
}

/* Work memory of the loader while one packed file is open. */
#define LOAD_WORK_SIZE 0xc8000

static inline void *BeginLoad(void)
{
    void *work = FUN_00010184(64, LOAD_WORK_SIZE);
    FUN_0001bfb4(DAT_0030ab9c, work, LOAD_WORK_SIZE);
    return work;
}

static inline void EndLoad(void *work)
{
    void *heap = FUN_0001cbfc();
    FUN_0001bfb4(DAT_0030ab9c, heap, FUN_0001cc54());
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
    FUN_0005cc18(DAT_003313c4, 0, &dir, 0);
    float yaw = FUN_0000c6dc(-dir.x, -dir.z);
    dir.z = dir.x * -FUN_0000bf34(yaw) - dir.z * FUN_0000bc34(yaw);
    FUN_00202758(self->flare, FUN_0000c6dc(dir.y, dir.z), yaw);
}

static inline void LoadUmpire(CourtLoader *self)
{
    void *work = BeginLoad();
    FUN_0001ca58(DAT_0030ebf4, DAT_002db2d8);
    self->umpire = NewUmpire();
    FUN_0001f21c(self, self->umpire);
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
    FUN_001dbc40(self->umpire, DAT_00341c50);
    if (self->ground.umpireTexture >= 0)
        self->umpire->texture = self->ground.umpireTextures[self->ground.umpireTexture];
    FUN_0001cb88(DAT_0030ebf4);
    EndLoad(work);
}

#define DEGREE 0.017453292f

extern "C" bool FUN_0013293c(CourtLoader *self, int number)
{
    self->number = number;
    FUN_001325d4(self);
    FUN_0001ca58(DAT_0030ebf4, "game/200_court/1_courtsetting.xb");
    int nodes;
    {
        CsvFile csv;
        csv.Open("data/court/court.csv");
        DAT_003402a4 = CopyText(csv.Text(number, 0));
        FUN_000149a8(DAT_003402a4, csv.Text(number, 0));
        if (FUN_00014934("CLAY", csv.Text(number, 1)) == 0)
            DAT_003402a8 = 2;
        else if (FUN_00014934("HARD", csv.Text(number, 1)) == 0)
            DAT_003402a8 = 1;
        else
            DAT_003402a8 = 0;
        DAT_003402ac = CopyText(csv.Text(number, 2));
        FUN_000149a8(DAT_003402ac, csv.Text(number, 2));
        if (csv.Int(number, 3))
            self->unk141e = 1;
        else
            self->unk141e = 0;
        self->unk1420 = csv.Float(number, 4);
        self->unk1424 = csv.Float(number, 5);
        self->unk1428 = csv.Float(number, 6);
        const char *name = DAT_003402a4;
        FUN_000149a8(self->ground.dir, name);
        FUN_000149a8(self->ground.base, "data/court/");
        FUN_001428d4(&self->ground, number, "data/court/courtlight.csv", "data/court/playerlight.csv",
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
        FUN_0001cb88(DAT_0030ebf4);

        if (!DAT_003386b8 && self->withGimmicks) {
            void *work = BeginLoad();
            FUN_0001ca58(DAT_0030ebf4, "game/200_court/court%02d.xb", self->number);
            self->ground.model = NewModelActor();
            self->ground.collision = NewModelActor();
            char path[128];
            FUN_000143b0(path, "data/court/%s/ground/%s.i3r", name, name);
            char dir[128];
            FUN_000143b0(dir, "data/court/%s/ground/sourceimages/", name);
            FUN_00142f90(&self->ground, path, dir, 0, 0);
            char collision[128];
            FUN_000143b0(collision, "data/court/%s/ground/%s_col.i3r", name, name);
            char attributes[128];
            FUN_000143b0(attributes, "data/court/%s/attr/", name);
            char collisionData[128];
            FUN_000143b0(collisionData, "data/court/%s/ground/%s_col.i3c", name, name);
            FUN_001430c4(&self->ground, collision, attributes, collisionData);
            FUN_001420a4(&self->ground);
            FUN_00137840(self);
            FUN_0013788c(self, 0);
            FUN_0001cb88(DAT_0030ebf4);
            EndLoad(work);
            if (!DAT_00338b44->IsDoubles() && !DAT_003386b8) {
                FUN_0001ca58(DAT_0030ebf4, "game/200_court/court%02d_gallery.xb", self->number);
                char area[256];
                FUN_000143b0(area, "data/court/%s/setting/c%02d_galleryarea.dat", name, number);
                FUN_00141718(&self->ground, area);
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
                        FUN_00268454(person, self->galleryRows[i].kind, self->galleryRows[i].place, 1);
                    else
                        FUN_00268454(person, self->galleryRows[i].kind, self->galleryRows[i].place, 0);
                    person->SetScale(self->ground.scale.x, self->ground.scale.y);
                    PushBack(self->gallery, person);
                    FUN_0001f21c(self, person);
                }
                FUN_0001cb88(DAT_0030ebf4);
            }
        } else {
            void *work = BeginLoad();
            FUN_0001ca58(DAT_0030ebf4, "game/201_court/court%02d.xb", self->number);
            self->ground.model = NewModelActor();
            self->ground.collision = NewModelActor();
            char path[128];
            FUN_000143b0(path, "data/adcourt/%s/ground/%s.i3r", name, name);
            char dir[128];
            FUN_000143b0(dir, "data/adcourt/%s/ground/sourceimages/", name);
            FUN_00142f90(&self->ground, path, dir, 0, 0);
            char collision[128];
            FUN_000143b0(collision, "data/adcourt/%s/ground/%s_col.i3r", name, name);
            char attributes[128];
            FUN_000143b0(attributes, "data/adcourt/%s/attr/", name);
            char collisionData[128];
            FUN_000143b0(collisionData, "data/adcourt/%s/ground/%s_col.i3c", name, name);
            FUN_001430c4(&self->ground, collision, attributes, collisionData);
            FUN_001420a4(&self->ground);
            FUN_00137840(self);
            FUN_0013788c(self, 0);
            FUN_0001cb88(DAT_0030ebf4);
            EndLoad(work);
        }

        if (!DAT_003386b8 && self->withGimmicks) {
            void *work = FUN_00010184(64, LOAD_WORK_SIZE);
            FUN_0001bfb4(DAT_0030ab9c, work, LOAD_WORK_SIZE);
            FUN_0001ca58(DAT_0030ebf4, "game/200_court/court%02d_gimmick.xb", self->number);
            char path[512];
            FUN_000143b0(path, "data/court/%s/setting/c%02d_route.dat", name, self->number);
            FUN_0014613c(&self->ground, path);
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
                Mat4 place = DAT_002bc410;
                FUN_001463f8(&self->ground, self->breakRows[i].place, &points);
                Vec4 pos = *points.data[0];
                int range = self->breakRows[i].angleRange;
                int angle = range == 0 ? 0 : Rand(self->seed) % self->breakRows[i].angleRange;
                FUN_0004d2cc(&place, &DAT_002bc410, DEGREE * (angle + self->breakRows[i].angle));
                place.r3 = pos;
                FUN_002475bc(gimmick, &pos);
                FUN_00247674(gimmick, &place);
                gimmick->SetScale(self->ground.scale.x, self->ground.scale.y);
                PushBack(self->gimmicks, gimmick);
                FUN_0001f21c(self, gimmick);
                ModelMotor *model = NewModelMotor();
                model->Attach(gimmick->motion);
                FUN_00055044(model, &place);
                gimmick->SetModel(model, self->ground.textures);
                PushBack(self->motors, model);
            }
            FUN_001340d8(self);
            FUN_0001cb88(DAT_0030ebf4);
            EndLoad(work);
        }

        if (!DAT_003386b8 && self->withGimmicks) {
            for (int i = 0; i < 2; i++) {
                void *work = BeginLoad();
                FUN_0001ca58(DAT_0030ebf4, "game/200_court/court%02d_obj_%d.xb", self->number, i);
                FUN_00133e1c(self, self->number, i);
                FUN_0001cb88(DAT_0030ebf4);
                EndLoad(work);
            }
            FUN_0001ca58(DAT_0030ebf4, "game/200_court/lensflare.xb");
            self->flare = NewLensFlare(1);
            FUN_0001cb88(DAT_0030ebf4);
            AimFlare(self);
        } else {
            for (int i = 0; i < 2; i++) {
                void *work = BeginLoad();
                FUN_0001ca58(DAT_0030ebf4, "game/201_court/court%02d_obj_%d.xb", self->number, i);
                FUN_00133da0(self, self->number, i);
                FUN_0001cb88(DAT_0030ebf4);
                EndLoad(work);
            }
            FUN_0001ca58(DAT_0030ebf4, "game/201_court/lensflare.xb");
            self->flare = NewLensFlare(1);
            FUN_0001cb88(DAT_0030ebf4);
            AimFlare(self);
        }

        if (self->ground.hasUmpire) {
            LoadUmpire(self);
        }
        DAT_002d5a8c = (DAT_003402a8 + 3) % 3;
        nodes = self->ground.model->data->nodes;
    }
    return nodes != 0;
}
