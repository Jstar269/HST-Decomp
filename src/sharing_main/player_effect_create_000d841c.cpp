/* HSTMATCH module=hstp_trans_main.prx start=0x000d841c end=0x000d8608 symbol=FUN_000d841c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#define SPARK_SIZE 0x11e0
#define FLAG_SPARKS 0x1000

struct Vec4 { float x, y, z, w; };
struct Mat4 { Vec4 r[4]; };
struct Spark {
    virtual ~Spark();
};
struct Slot {
    int bone[7];            /* 0x00 */
    Spark *spark;           /* 0x1c */
};
struct Skeleton;
struct Model {
    char pad00[0x58];
    Skeleton *skeleton;     /* 0x58 */
};
struct Player {
    char pad00[0x5bc];
    Model *model;           /* 0x5bc */
};
struct Game {
    char pad00[0x70];
    Player *players[4];     /* 0x70 */
};
struct Texture;
struct Material {
    Texture *texture;       /* 0x00 */
};
struct Effect {
    char pad00[0x3c];
    Material *material;     /* 0x3c */
    char pad40[0x48 - 0x40];
    Slot *slots;            /* 0x48 */
};
extern "C" {
extern const char DAT_0037c690[];
extern const char DAT_0037d234[];
extern const char DAT_0037c6c8[];
void FUN_000cb244(const char *, ...);
extern unsigned DAT_0037c440;
extern Game *DAT_003e19f0;
void *FUN_00000bcc(int size);
void FUN_0001ef34(Effect *effect, Spark *spark);
void FUN_00051d38(Texture *texture, float depth);
void FUN_00051d40(Texture *texture, int mode);
void FUN_00055d60(Mat4 *out, Skeleton *skeleton, int bone);
int FUN_000b66a8(Player *player);
int FUN_000b66e8(Player *player);
Spark *FUN_000ef62c(void *mem, Texture *texture, const Vec4 *p0, const Vec4 *p1, const Vec4 *p2,
                    const Vec4 *p3, const Vec4 *p4, const Vec4 *p5, const Vec4 *p6);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_000cb244(DAT_0037c690, txt, DAT_0037c6c8, line); for (;;) {} } } while (0)

inline void Destroy(Spark *&spark)
{
    if (spark) {
        delete spark;
        spark = 0;
    }
}
extern "C" void FUN_000d841c(Effect *self, int index)
{
    FUN_00051d40(self->material->texture, 1);
    FUN_00051d38(self->material->texture, 3101.0f);

    Slot *slot = &self->slots[index];
    if (slot->spark)
        Destroy(slot->spark);

    Player *player = DAT_003e19f0->players[index];
    Model *model = player->model;
    if ((DAT_0037c440 & FLAG_SPARKS) != 0 && (FUN_000b66a8(player) != 0 || FUN_000b66e8(player) != 0)) {
        Spark *spark = (Spark *)FUN_00000bcc(SPARK_SIZE);
        if (spark) {
            Skeleton *skeleton = model->skeleton;
            Material *material = self->material;
            Mat4 m6, m5, m4, m3, m2, m1, m0;
            FUN_00055d60(&m0, skeleton, slot->bone[0]);
            FUN_00055d60(&m1, skeleton, slot->bone[1]);
            FUN_00055d60(&m2, skeleton, slot->bone[2]);
            FUN_00055d60(&m3, skeleton, slot->bone[3]);
            FUN_00055d60(&m4, skeleton, slot->bone[4]);
            FUN_00055d60(&m5, skeleton, slot->bone[5]);
            FUN_00055d60(&m6, skeleton, slot->bone[6]);
            spark = FUN_000ef62c(spark, material->texture, &m0.r[3], &m1.r[3], &m2.r[3], &m3.r[3], &m4.r[3], &m5.r[3], &m6.r[3]);
        }
        slot->spark = spark;
        HST_ASSERT(slot->spark, DAT_0037d234, 4031);
        FUN_0001ef34(self, slot->spark);
    }
}
