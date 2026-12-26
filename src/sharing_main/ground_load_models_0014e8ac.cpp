/* HSTMATCH module=hstp_trans_main.prx start=0x0014e8ac end=0x001512c0 symbol=FUN_0014e8ac lang=c++ data=0x00382e8c helpers=__ct__4Mat4Fv@0x00056cac-0x00056cb4,FUN_0014db60@0x0014db60-0x0014db8c */
/* Reconstruction by an AI agent: port of ground_load_models_00143104.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Loads the objects of a court (ClassGround.cpp, per the Sharing twin's assert strings). The motion file of the court has
   one node per object: its name says what the object is and which files it has, its matrix where it stands. The nodes are
   loaded in two halves; those for the other number of players are left out. */
#include "hst/ground_load.h"

#pragma inline_depth(8)
/* the exception tables of new[] are off, as in the retail build */
#pragma exceptions off

#define RULES DAT_003e1e84
#define FileOpen FUN_0004cfac
#define FileClose FUN_0004d2c4
#define strcpy FUN_000149a8
#define strlen FUN_00014a40
#define strcmp FUN_00014934
#define strstr FUN_00014d64
#define sprintf FUN_000143b0
#define atoi FUN_0000d644
#define isdigit FUN_0000fe64
#define MotionLoad FUN_00056a58
#define NodeName FUN_00030208
#define SamplePose FUN_00030970
#define PoseMatrices FUN_00031158
#define WorkBegin FUN_00048fb8
#define WorkEnd FUN_00049020
#define ReadNodeName FUN_00151764
#define ModelLoad FUN_0005427c
#define ModelSetMotion FUN_00058090
#define ModelSetTextureFile FUN_0005fa04
#define ModelSetTextures FUN_0005fb08
#define ModelSelectTextures FUN_0005fe20
#define ModelSetScale FUN_00055c0c
#define ModelSetPlace FUN_00055b64
#define ModelCenter FUN_000562d0
#define ModelRadius FUN_00056314
#define FindNode FUN_0002fea8
#define VectorMultiply FUN_00022478
#define VectorScale FUN_000224c0
#define VectorDot FUN_00022500
#define VectorNormalize FUN_00022540
#define SquareRoot FUN_00022e6c
#define DebugPrint FUN_0014db60

struct GameRules {
    char pad00[0x45];
    unsigned char singles;      /* 0x45 */
    bool IsSingles() const { return singles; }
    bool IsDoubles() const { return !singles; }
};

/* A matrix of a pose, before the nodes' matrices are multiplied. */
struct PoseRow {
    float m[3][4];
};

/* What a node's name says about it. */
enum { NODE_SINGLES = 1, NODE_DOUBLES = 2 };

/* The kinds of objects; the other ones are the layers of the ground. */
enum { OBJECT_PERSON, OBJECT_LAYER_1, OBJECT_GALLERY, OBJECT_PROP, OBJECT_SCENERY, OBJECT_LAYER_5, OBJECT_NONE };

enum {
    PROP_NONE, PROP_LIGHT, PROP_BALL, PROP_PANEL, PROP_TRACTOR, PROP_HELICOPTER, PROP_CANNON, PROP_DRIVER, PROP_BASKET,
    PROP_SWITCH, PROP_BOARD
};

enum { LOAD_TEXTURES = 1, LOAD_SHARED = 3 };

extern "C" {
extern const char DAT_00382db8[];     /* "assertion "%s" failed: file "%s", line %d\n" */
extern const char DAT_00382e58[];     /* "strlen(pMotion->GetNodeName(i)) < BULK_OF(nodeName)" */
extern const char DAT_00382df0[];     /* "ClassGround.cpp" */
extern GameRules *RULES;

int FileOpen(const char *path, int, int);
void FileClose(int);
char *strcpy(char *, const char *);
unsigned strlen(const char *);
int strcmp(const char *, const char *);
char *strstr(const char *, const char *);
int sprintf(char *, const char *, ...);
int atoi(const char *);
int isdigit(char);
int MotionLoad(Motion *, const char *path, int);
const char *NodeName(MotionData *, unsigned short node);
void SamplePose(MotionData *, PoseRow *, float time, void *);
void PoseMatrices(PoseRow *, Mat4 *, short *parents);
void WorkBegin(void);
void WorkEnd(void);
unsigned ReadNodeName(Ground *, int *kind, char *nodeName, char *dirName, int *number);
void ModelLoad(ModelFile *, const char *path, const char *textureDir, const char *attributes, const char *attributeDir, int,
               int);
void ModelSetMotion(MovingModel *, int, Motion *, int);
void ModelSetTextureFile(void *model, int, const char *path, const char *dir, int, int, int, int);
void ModelSetTextures(MovingModel *, int, TextureMotion *);
void ModelSelectTextures(float, void *model, int);
void ModelSetScale(void *model, float);
void ModelSetPlace(void *model, const Mat4 *);
Vec4 ModelCenter(const void *model);
float ModelRadius(const void *model);
int FindNode(Skeleton *, const char *);
Vec4 *VectorMultiply(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *VectorScale(Vec4 *, const Vec4 *, float);
float VectorDot(const Vec4 *, const Vec4 *);
Vec4 *VectorNormalize(Vec4 *, const Vec4 *);
float SquareRoot(float);
static void DebugPrint(...) { }     /* the debug print of this file, empty in the retail build */

void FUN_001512c0(Vector<EffectPlace> *, const EffectPlace *);
void FUN_00137e74(Vector<Vec4> *, const Vec4 *, GrowTag);
void FUN_00151f80(Vector<ModelFile *> *, ModelFile *const *, GrowTag);
void FUN_00151f3c(Vector<TextureMotion *> *, TextureMotion *const *, GrowTag);
void FUN_0015202c(Vector<ModelActor *> *, ModelActor *const *, GrowTag);
void FUN_001520d8(Vector<Bounds> *, const Bounds *, GrowTag);
void FUN_00152188(Vector<GroundProp *> *, GroundProp *const *, GrowTag);
void FUN_00152234(Vector<GroundPropShadow *> *, GroundPropShadow *const *, GrowTag);
void FUN_00147f10(Vector<ModelMotor *> *, ModelMotor *const *, GrowTag);
}

/* Assertion of the debug build: prints the text and hangs. */
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { DebugPrint(DAT_00382db8, text, DAT_00382df0, line); for (;;) {} } } while (0)

inline void Grow(Vector<Vec4> &v, const Vec4 &x) { FUN_00137e74(&v, &x, GrowTag()); }
inline void Grow(Vector<Bounds> &v, const Bounds &x) { FUN_001520d8(&v, &x, GrowTag()); }
inline void Grow(Vector<ModelFile *> &v, ModelFile *const &x) { FUN_00151f80(&v, &x, GrowTag()); }
inline void Grow(Vector<TextureMotion *> &v, TextureMotion *const &x) { FUN_00151f3c(&v, &x, GrowTag()); }
inline void Grow(Vector<ModelActor *> &v, ModelActor *const &x) { FUN_0015202c(&v, &x, GrowTag()); }
inline void Grow(Vector<GroundProp *> &v, GroundProp *const &x) { FUN_00152188(&v, &x, GrowTag()); }
inline void Grow(Vector<GroundPropShadow *> &v, GroundPropShadow *const &x) { FUN_00152234(&v, &x, GrowTag()); }
inline void Grow(Vector<ModelMotor *> &v, ModelMotor *const &x) { FUN_00147f10(&v, &x, GrowTag()); }

/* Adds a pointer. */
template <class T> inline void Push(Vector<T *> &v, T *const &x, GrowTag = GrowTag())
{
    if (v.size < v.capacity) {
        ++v.size;
        v.data[v.size - 1] = x;
    } else {
        Grow(v, x);
    }
}

/* Adds a copy of an object. */
template <class T> inline void PushCopy(Vector<T> &v, const T &x, GrowTag = GrowTag())
{
    if (v.size < v.capacity) {
        new (v.data + v.size) T(x);
        ++v.size;
    } else {
        Grow(v, x);
    }
}

/* The sphere around a prop. */
inline void MeasureProp(GroundProp *const &prop)
{
    prop->center = ModelCenter(&prop->model);
    prop->radius = ModelRadius(&prop->model);
}

/* The sphere around a model of a layer. */
inline void MeasureLayer(Bounds &bounds, ModelMotor *const &layer)
{
    bounds.center = ModelCenter(layer);
    bounds.radius = ModelRadius(layer);
}

inline int MovingModel::FindBone(const char *name) const
{
    Skeleton *skeleton = rig->skeleton;
    return skeleton ? FindNode(skeleton, name) : -1;
}

inline Vec4 &operator*=(Vec4 &a, const Vec4 &b)
{
    VectorMultiply(&a, &a, &b);
    return a;
}

static inline Vec4 Normalize(const Vec4 &v)
{
    Vec4 r;
    VectorNormalize(&r, &v);
    r.w = 0.0f;
    return r;
}

/* From the axes of the drawing program to those of the game. */
static inline void ConvertAxes(Mat4 &m)
{
    m.r0 *= Vec4(1.0f, 1.0f, -1.0f, 1.0f);
    m.r1 *= Vec4(1.0f, 1.0f, -1.0f, 1.0f);
    m.r2 *= Vec4(-1.0f, -1.0f, 1.0f, 1.0f);
    m.r3 *= Vec4(-1.0f, -1.0f, 1.0f, 1.0f);
}

/* From centimetres to metres. */
static inline void ConvertPlace(Mat4 &m)
{
    VectorScale(&m.r3, &m.r3, 0.01f);
    m.r3.w = 1.0f;
}

static inline const char *GetNodeName(const Motion *motion, unsigned short node)
{
    return motion->data ? NodeName(motion->data, node) : 0;
}

/* Frees an array. */
template <class T> static inline void FreeArray(T *&p)
{
    if (p) {
        delete[] p;
        p = 0;
    }
}

extern "C" void FUN_0014e8ac(Ground *self, const char *file, const char *base, const char *dir, int half,
                             unsigned char collision, unsigned char shared)
{
    strcpy(self->dir, dir);
    strcpy(self->base, base);
    int handle = FileOpen(file, 1, 1);
    if (handle < 0)
        return;
    FileClose(handle);

    Motion *motion = new Motion;
    MotionLoad(motion, file, 0);
    float length = motion->length;
    int count = motion->nodes;
    Mat4 *joints = new Mat4[count];
    PoseRow *pose = new PoseRow[count];
    short *parents = new short[count + 1];
    parents[0] = count;
    for (int i = 0; i < count; i++)
        parents[i + 1] = i;
    WorkBegin();
    SamplePose(motion->data, pose, (1.0f / 30.0f) * length, 0);
    PoseMatrices(pose, joints, parents);
    WorkEnd();
    FreeArray(parents);
    FreeArray(pose);

    int end = (half + 1) * count / 2;
    for (int i = half * count / 2; i < end; i++) {
        ModelFile *model = 0;
        ModelFile *broken = 0;
        ModelFile *wall = 0;
        char nodeName[256];
        char dirName[256];
        int number;
        int kind;
        HST_ASSERT(strlen(GetNodeName(motion, i)) < sizeof(nodeName), DAT_00382e58, 787);
        strcpy(nodeName, GetNodeName(motion, i));
        kind = OBJECT_NONE;
        unsigned players = ReadNodeName(self, &kind, nodeName, dirName, &number);
        if ((players & NODE_SINGLES) && !(RULES && RULES->IsSingles()))
            continue;
        if ((players & NODE_DOUBLES) && !(RULES && RULES->IsDoubles()))
            continue;
        if (strstr(nodeName, "pc_locator")) {
            self->umpirePlace = joints[i];
            ConvertAxes(self->umpirePlace);
            ConvertPlace(self->umpirePlace);
            self->hasUmpire = 1;
            continue;
        }
        if (strstr(nodeName, "player_locator")) {
            Mat4 *place;
            if (strcmp(nodeName, "player_locator01") == 0) {
                self->hasPlace[0] = 1;
                place = &self->places[0];
            } else if (strcmp(nodeName, "player_locator02") == 0) {
                self->hasPlace[1] = 1;
                place = &self->places[1];
            } else if (strcmp(nodeName, "player_locator03") == 0) {
                self->hasPlace[2] = 1;
                place = &self->places[2];
            } else if (strcmp(nodeName, "player_locator04") == 0) {
                self->hasPlace[3] = 1;
                place = &self->places[3];
            } else if (strcmp(nodeName, "player_locator05__singles") == 0) {
                self->hasPlace[4] = 1;
                place = &self->places[4];
            } else if (strcmp(nodeName, "player_locator06__singles") == 0) {
                self->hasPlace[5] = 1;
                place = &self->places[5];
            } else if (strcmp(nodeName, "player_locator07__singles") == 0) {
                self->hasPlace[6] = 1;
                place = &self->places[6];
            } else if (strcmp(nodeName, "player_locator08__singles") == 0) {
                self->hasPlace[7] = 1;
                place = &self->places[7];
            } else if (strcmp(nodeName, "player_locator09__doubles") == 0) {
                self->hasPlace[8] = 1;
                place = &self->places[8];
            } else if (strcmp(nodeName, "player_locator10__doubles") == 0) {
                self->hasPlace[9] = 1;
                place = &self->places[9];
            } else if (strcmp(nodeName, "player_locator11__doubles") == 0) {
                self->hasPlace[10] = 1;
                place = &self->places[10];
            } else if (strcmp(nodeName, "player_locator12__doubles") == 0) {
                self->hasPlace[11] = 1;
                place = &self->places[11];
            } else if (strcmp(nodeName, "player_locator13__doubles") == 0) {
                self->hasPlace[12] = 1;
                place = &self->places[12];
            } else if (strcmp(nodeName, "player_locator14__doubles") == 0) {
                self->hasPlace[13] = 1;
                place = &self->places[13];
            } else if (strcmp(nodeName, "player_locator15__doubles") == 0) {
                self->hasPlace[14] = 1;
                place = &self->places[14];
            } else if (strcmp(nodeName, "player_locator16__doubles") == 0) {
                self->hasPlace[15] = 1;
                place = &self->places[15];
            }
            *place = joints[i];
            ConvertAxes(*place);
            ConvertPlace(*place);
            continue;
        }
        char *name = strstr(nodeName, "eff");
        if (name && isdigit(name[3])) {
            char digits[4];
            EffectPlace effect;
            effect.place = joints[i];
            ConvertAxes(effect.place);
            ConvertPlace(effect.place);
            digits[0] = name[3];
            digits[1] = name[4];
            digits[2] = name[5];
            digits[3] = '\0';
            effect.effect = atoi(digits);
            FUN_001512c0(&self->effects, &effect);
            continue;
        }
        if (strstr(nodeName, "gall_locator")) {
            Mat4 place;
            place = joints[i];
            ConvertAxes(place);
            ConvertPlace(place);
            PushCopy(self->lamps, place.r3);
            continue;
        }

        char path[256];
        char brokenPath[256];
        char textureDir[256];
        char collisionPath[256];
        char attributePath[256];
        char attributeDir[256];
        char galleryPath[256];
        char frontPath[256];
        char backPath[256];
        char clapPath[256];
        char downPath[256];
        char motionPath[256];
        char motionPath2[256];
        char motionPath3[256];
        char motionPath4[256];
        char afterPath[256];
        char texturePath[256];
        sprintf(path, "%s%s/%s/%s/%s.i3r", base, dir, dirName, nodeName + 4, nodeName);
        sprintf(brokenPath, "%s%s/%s/%s/%s_b01.i3r", base, dir, dirName, nodeName + 4, nodeName);
        sprintf(textureDir, "%s%s/%s/sourceimages/", base, dir, dirName);
        sprintf(galleryPath, "%s%s/%s/%s/gallery.tat", base, dir, dirName, nodeName + 4);
        sprintf(frontPath, "%s%s/%s/%s/%s_front.tat", base, dir, dirName, nodeName + 4, nodeName);
        sprintf(backPath, "%s%s/%s/%s/%s_back.tat", base, dir, dirName, nodeName + 4, nodeName);
        sprintf(clapPath, "%s%s/%s/%s/%s_clap.tat", base, dir, dirName, nodeName + 4, nodeName);
        sprintf(downPath, "%s%s/%s/%s/%s_down.tat", base, dir, dirName, nodeName + 4, nodeName);
        sprintf(collisionPath, "%s%s/%s/%s/%s_col.i3r", base, dir, dirName, nodeName + 4, nodeName);
        sprintf(attributePath, "%s%s/%s/%s/%s_col.i3c", base, dir, dirName, nodeName + 4, nodeName);
        sprintf(attributeDir, "%s%s/attr/", base, dir);
        sprintf(motionPath, "%s%s/%s/%s/%s_motion01.i3m", base, dir, dirName, nodeName + 4, nodeName);
        sprintf(motionPath2, "%s%s/%s/%s/%s_motion02.i3m", base, dir, dirName, nodeName + 4, nodeName);
        sprintf(motionPath3, "%s%s/%s/%s/%s_motion03.i3m", base, dir, dirName, nodeName + 4, nodeName);
        sprintf(motionPath4, "%s%s/%s/%s/%s_motion04.i3m", base, dir, dirName, nodeName + 4, nodeName);
        sprintf(afterPath, "%s%s/%s/%s/%s_b01_Break.i3m", base, dir, dirName, nodeName + 4, nodeName);
        sprintf(texturePath, "%s%s/%s/%s/%s_motion01.tat", base, dir, dirName, nodeName + 4, nodeName);

        for (unsigned j = 0; j < self->models.size; j++) {
            if (strcmp(path, self->models[j]->name) == 0) {
                model = self->models[j];
                break;
            }
        }
        unsigned char hasWall = 0;
        for (unsigned j = 0; j < self->collisions.size; j++) {
            if (strcmp(collisionPath, self->collisions[j]->name) == 0) {
                wall = self->collisions[j];
                hasWall = 1;
                break;
            }
        }
        if (wall == 0) {
            wall = new ModelFile;
            ModelLoad(wall, collisionPath, attributeDir, attributePath, attributeDir, 0, 0);
            if (wall->data == 0) {
                if (wall) {
                    delete wall;
                    wall = 0;
                }
            } else {
                hasWall = 1;
            }
            if (hasWall)
                Push(self->collisions, wall);
        }
        if (model == 0) {
            int flags = shared ? LOAD_SHARED : LOAD_TEXTURES;
            model = new ModelFile;
            ModelLoad(model, path, textureDir, 0, 0, 0, flags);
            if (model->data == 0) {
                if (model) {
                    delete model;
                    model = 0;
                }
                DebugPrint("%s \x82\xaa\x93\xc7\x82\xdd\x8d\x9e\x82\xdf\x82\xdc\x82\xb9\x82\xf1\n", path);
                continue;
            }
            Push(self->models, model);
        }
        if (strstr(brokenPath, "kusudama")
            || strstr(brokenPath, "Light")
            || strstr(brokenPath, "panel01")
            || strstr(brokenPath, "panel02")
            || strstr(brokenPath, "panel03")
            || strstr(brokenPath, "panel04")
            || strstr(brokenPath, "Tractor")
            || strstr(brokenPath, "Bheli")
            || strstr(brokenPath, "ClownCannon")
            || strstr(brokenPath, "driver")
            || strstr(brokenPath, "BasketGoal")
            || strstr(brokenPath, "switch")) {
            if (strstr(brokenPath, "Tractor") || strstr(brokenPath, "Bheli") || strstr(brokenPath, "ClownCannon")
                || strstr(brokenPath, "driver"))
                sprintf(brokenPath, "%s%s/%s/%s/%s.i3r", base, dir, dirName, nodeName + 4, nodeName);
            for (unsigned j = 0; j < self->models.size; j++) {
                if (strcmp(brokenPath, self->models[j]->name) == 0) {
                    broken = self->models[j];
                    break;
                }
            }
            if (broken == 0) {
                broken = new ModelFile;
                ModelLoad(broken, brokenPath, textureDir, 0, 0, 0, LOAD_TEXTURES);
                if (broken->data == 0) {
                    if (broken) {
                        delete broken;
                        broken = 0;
                    }
                    DebugPrint("%s \x82\xaa\x93\xc7\x82\xdd\x8d\x9e\x82\xdf\x82\xdc\x82\xb9\x82\xf1\n", brokenPath);
                    continue;
                }
                Push(self->models, broken);
            }
        }

        ModelMotor *layer;
        ModelActor *person;
        GroundProp *prop;
        if (kind == OBJECT_SCENERY || kind == OBJECT_PERSON || kind == OBJECT_PROP) {
            prop = new GroundProp;
            prop->model.Attach(model);
            prop->number = number;
            prop->hit = 0;
            prop->textures = 0;
            prop->kind = PROP_NONE;
            prop->panel = 0;
            if (strstr(brokenPath, "kusudama")
            || strstr(brokenPath, "Light")
            || strstr(brokenPath, "panel01")
            || strstr(brokenPath, "panel02")
            || strstr(brokenPath, "panel03")
            || strstr(brokenPath, "panel04")
            || strstr(brokenPath, "Tractor")
            || strstr(brokenPath, "Bheli")
            || strstr(brokenPath, "ClownCannon")
            || strstr(brokenPath, "driver")
            || strstr(brokenPath, "BasketGoal")
            || strstr(brokenPath, "switch")) {
                prop->after.Attach(broken);
                if (strstr(brokenPath, "kusudama")) {
                    prop->kind = PROP_BALL;
                } else if (strstr(brokenPath, "panel")) {
                    prop->kind = PROP_PANEL;
                    prop->panel = strstr(brokenPath, "panel0")[6] - '0';
                } else if (strstr(brokenPath, "Light")) {
                    prop->kind = PROP_LIGHT;
                } else if (strstr(brokenPath, "switch")) {
                    prop->kind = PROP_SWITCH;
                } else if (strstr(brokenPath, "Tractor")) {
                    prop->joint[0] = prop->model.FindBone("eff01");
                    prop->joint[1] = prop->after.FindBone("eff02");
                    prop->joint[2] = prop->after.FindBone("eff03");
                    prop->joint[3] = prop->after.FindBone("eff04");
                    prop->kind = PROP_TRACTOR;
                    sprintf(motionPath, "%s%s/%s/%s/%s_Stay.i3m", base, dir, dirName, nodeName + 4, nodeName);
                    sprintf(afterPath, "%s%s/%s/%s/%s_Run.i3m", base, dir, dirName, nodeName + 4, nodeName);
                } else if (strstr(brokenPath, "Bheli")) {
                    prop->kind = PROP_HELICOPTER;
                    sprintf(motionPath, "%s%s/%s/%s/%s_Stay.i3m", base, dir, dirName, nodeName + 4, nodeName);
                    sprintf(afterPath, "%s%s/%s/%s/%s_Run.i3m", base, dir, dirName, nodeName + 4, nodeName);
                } else if (strstr(brokenPath, "ClownCannon")) {
                    prop->kind = PROP_CANNON;
                    prop->joint[0] = prop->model.FindBone("eff01");
                    prop->joint[1] = prop->model.FindBone("eff02");
                    sprintf(afterPath, "%s%s/%s/%s/%s_fire.i3m", base, dir, dirName, nodeName + 4, nodeName);
                    sprintf(motionPath, "%s%s/%s/%s/%s_stay.i3m", base, dir, dirName, nodeName + 4, nodeName);
                } else if (strstr(brokenPath, "driver")) {
                    prop->kind = PROP_DRIVER;
                    sprintf(afterPath, "%s%s/%s/%s/%s_okoru.i3m", base, dir, dirName, nodeName + 4, nodeName);
                    sprintf(motionPath, "%s%s/%s/%s/%s_stay.i3m", base, dir, dirName, nodeName + 4, nodeName);
                } else if (strstr(brokenPath, "BasketGoal")) {
                    prop->kind = PROP_BASKET;
                    prop->joint[0] = prop->after.FindBone("eff01");
                }
                if (MotionLoad(&prop->afterMotion, afterPath, 0)) {
                    prop->solid = 1;
                    ModelSetMotion(&prop->after, 0, &prop->afterMotion, 0);
                    if (strstr(brokenPath, "driver")) {
                        sprintf(galleryPath, "%s%s/%s/%s/%s_okoru.tat", base, dir, dirName, nodeName + 4, nodeName);
                        ModelSetMotion(&prop->after, 0, &prop->afterMotion, 0);
                        ModelSetTextureFile(&prop->after, 0, galleryPath, textureDir, 0, 0, 0, 0);
                    }
                } else {
                    prop->solid = 0;
                }
            } else {
                prop->solid = 0;
            }
            if (MotionLoad(&prop->motion, motionPath, 0)) {
                prop->loaded = 1;
                ModelSetMotion(&prop->model, 0, &prop->motion, 0);
            } else {
                prop->loaded = 0;
            }
            if (prop->loaded && MotionLoad(&prop->motion2, motionPath2, 0)) {
                prop->loaded2 = 1;
                ModelSetMotion(&prop->model, 1, &prop->motion2, 0);
            } else {
                prop->loaded2 = 0;
            }
            if (prop->loaded && prop->loaded2 && MotionLoad(&prop->motion3, motionPath3, 0)) {
                prop->loaded3 = 1;
                ModelSetMotion(&prop->model, 2, &prop->motion3, 0);
            } else {
                prop->loaded3 = 0;
            }
            if (prop->loaded && prop->loaded2 && prop->loaded3 && MotionLoad(&prop->motion4, motionPath4, 0)) {
                prop->loaded4 = 1;
                ModelSetMotion(&prop->model, 3, &prop->motion4, 0);
            } else {
                prop->loaded4 = 0;
            }
            if (strstr(brokenPath, "kanban"))
                prop->kind = PROP_BOARD;
            TextureMotion *textures = new TextureMotion(texturePath, model, textureDir, 0, 0, 0, 0);
            if (textures->count > 0) {
                prop->textures = textures;
                ModelSetTextures(&prop->model, 0, textures);
                ModelSelectTextures(0.0f, &prop->model, 0);
            } else if (textures) {
                delete textures;
            }
        } else if (kind == OBJECT_GALLERY) {
            person = new ModelActor;
            person->Attach(model);
            char oldName[32];
            char newName[32];
            sprintf(oldName, "gall00_");
            newName[0] = nodeName[4];
            newName[1] = nodeName[5];
            newName[2] = nodeName[6];
            newName[3] = nodeName[7];
            newName[4] = nodeName[8];
            newName[5] = nodeName[9];
            newName[6] = '_';
            newName[7] = '\0';
            TextureMotion *textures = new TextureMotion(galleryPath, model, textureDir, 0, oldName, newName, newName);
            ModelSetTextureFile(person, 0, frontPath, textureDir, 0, 0, 0, 0);
            ModelSetTextureFile(person, 1, backPath, textureDir, 0, 0, 0, 0);
            ModelSetTextureFile(person, 2, downPath, textureDir, 0, 0, 0, 0);
            ModelSetTextureFile(person, 3, clapPath, textureDir, 0, 0, 0, 0);
            Push(self->galleryTextures, textures);
            ModelSelectTextures(0.0f, person, 0);
        } else {
            layer = new ModelMotor;
            layer->Attach(model);
        }

        ModelMotor *layerWall;
        GroundProp *propWall = 0;
        GroundPropShadow *shadow = 0;
        if (hasWall && collision == 0 && kind != OBJECT_PROP) {
            layerWall = new ModelMotor;
            layerWall->Attach(wall);
        } else if (hasWall && collision == 0 && kind == OBJECT_PROP) {
            shadow = new GroundPropShadow;
            shadow->model = new MovingModel;
            shadow->model->Attach(wall);
            shadow->number = number;
            if (prop->loaded == 1) {
                ModelSetMotion(shadow->model, 0, &prop->motion, 0);
                shadow->loaded = 1;
            } else {
                shadow->loaded = 0;
            }
            if (prop->loaded2 == 1) {
                ModelSetMotion(shadow->model, 1, &prop->motion2, 0);
                shadow->loaded2 = 1;
            } else {
                shadow->loaded2 = 0;
            }
            if (prop->loaded3 == 1) {
                ModelSetMotion(shadow->model, 2, &prop->motion3, 0);
                shadow->loaded3 = 1;
            } else {
                shadow->loaded3 = 0;
            }
            if (prop->loaded4 == 1) {
                ModelSetMotion(shadow->model, 1, &prop->motion4, 0);
                shadow->loaded4 = 1;
            } else {
                shadow->loaded4 = 0;
            }
        } else if (hasWall && collision == 1) {
            propWall = new GroundProp;
            propWall->model.Attach(wall);
            propWall->number = number;
            if (prop->loaded == 1) {
                ModelSetMotion(&propWall->model, 0, &prop->motion, 0);
                propWall->loaded = 1;
            } else {
                propWall->loaded = 0;
            }
            if (prop->loaded2 == 1) {
                ModelSetMotion(&propWall->model, 1, &prop->motion2, 0);
                propWall->loaded2 = 1;
            } else {
                propWall->loaded2 = 0;
            }
            if (prop->loaded3 == 1) {
                ModelSetMotion(&propWall->model, 2, &prop->motion3, 0);
                propWall->loaded3 = 1;
            } else {
                propWall->loaded3 = 0;
            }
            if (prop->loaded4 == 1) {
                ModelSetMotion(&propWall->model, 1, &prop->motion4, 0);
                propWall->loaded4 = 1;
            } else {
                propWall->loaded4 = 0;
            }
        }

        Mat4 place = joints[i];
        ConvertAxes(place);
        float scale = SquareRoot(VectorDot(&place.r0, &place.r0));
        place.r0 = Normalize(place.r0);
        place.r1 = Normalize(place.r1);
        place.r2 = Normalize(place.r2);
        ConvertPlace(place);
        if (kind == OBJECT_PERSON) {
            ModelSetScale(&prop->model, scale);
            ModelSetPlace(&prop->model, &place);
            Push(self->people, prop);
        } else if (kind == OBJECT_GALLERY) {
            ModelSetScale(person, scale);
            ModelSetPlace(person, &place);
            Push(self->gallery, person);
        } else if (kind == OBJECT_PROP) {
            ModelSetScale(&prop->model, scale);
            ModelSetPlace(&prop->model, &place);
            prop->home = place;
            if (prop->solid) {
                ModelSetScale(&prop->after, scale);
                ModelSetPlace(&prop->after, &place);
            }
            prop->isNet = 0;
            Push(self->props, prop);
        } else if (kind == OBJECT_SCENERY) {
            if (strstr(nodeName, "net"))
                prop->isNet = 1;
            else
                prop->isNet = 0;
            ModelSetScale(&prop->model, scale);
            ModelSetPlace(&prop->model, &place);
            Push(self->scenery, prop);
            MeasureProp(prop);
            Push(self->sceneryCollisions, propWall);
        } else {
            ModelSetScale(layer, scale);
            ModelSetPlace(layer, &place);
            Push(self->layers[kind], layer);
            Bounds bounds;
            MeasureLayer(bounds, layer);
            PushCopy(self->bounds[kind], bounds);
        }
        if (hasWall) {
            if (collision == 0 && kind != OBJECT_PROP) {
                if (strstr(nodeName, "shinpandai"))
                    self->umpireChair = self->layerCollisions[kind].size;
                ModelSetScale(layerWall, scale);
                ModelSetPlace(layerWall, &place);
                Push(self->layerCollisions[kind], layerWall);
            } else if (collision == 0 && kind == OBJECT_PROP) {
                ModelSetScale(shadow->model, scale);
                ModelSetPlace(shadow->model, &place);
                Push(self->propShadows, shadow);
                Push(self->layerCollisions[kind], (ModelMotor *&)shadow->model);
            } else {
                ModelSetScale(&propWall->model, scale);
                ModelSetPlace(&propWall->model, &place);
                Push(self->propCollisions, propWall);
            }
        }
    }
    FreeArray(joints);
    if (motion) {
        delete motion;
        motion = 0;
    }
}
