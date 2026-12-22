/* HSTMATCH module=EBOOT.BIN start=0x000c8708 end=0x000c896c symbol=FUN_000c8708 lang=c++ */

struct Vec4 {
    float x, y, z, w;
};

union Matrix44 {
    float m[16];
    Vec4 row[4];
};
struct Model { char unk00[0x60]; Vec4 pos; };
struct PlayerModel { char unk00[0x58]; Model *model; };
struct Player { char unk00[0x5bc]; PlayerModel *model; };
struct Target { char unk00[0x10]; Vec4 pos; };
struct Sound { char unk00[0x44]; void *handle; };
struct World {
    char unk00[0x70];
    Player *players[6];
    Target *target;
    char unk8c[4];
    Sound *sound;
};
struct Bone { int id; char unk04[32]; };
struct Owner { char unk00[0xd8]; Bone bones[4]; };

extern "C" {
    extern const float DAT_002bc410;
    extern const float DAT_002bc414;
    extern const float DAT_002bc418;
    extern const float DAT_002bc41c;
    extern const float DAT_002bc420;
    extern const float DAT_002bc424;
    extern const float DAT_002bc428;
    extern const float DAT_002bc42c;
    extern const float DAT_002bc430;
    extern const float DAT_002bc434;
    extern const float DAT_002bc438;
    extern const float DAT_002bc43c;
    extern const float DAT_002bc440;
    extern const float DAT_002bc444;
    extern const float DAT_002bc448;
    extern const float DAT_002bc44c;
    extern World *DAT_003386b0;

    void FUN_00022434(Vec4 *out, void *mat, const Vec4 *in);
    void FUN_00022518(Vec4 *out, const Vec4 *in);
    Matrix44 FUN_00055240(Model *obj, int entry_val);
    void FUN_00022498(float scale, Vec4 *out, const Vec4 *in);
    void FUN_00022418(Vec4 *out, const Vec4 *in, const Vec4 *pos);
    void FUN_000ce754(void *obj, float p1, float p2, float p3, const Matrix44 *mat, int zero, int one);
}
static inline void ReverseNormalized(Vec4 &dir)
{
    Vec4 norm_dir;
    FUN_00022518(&norm_dir, &dir);
    float zero = 0.0f;
    dir.w = -zero;
    dir.x = -norm_dir.x;
    dir.y = -norm_dir.y;
    dir.z = -norm_dir.z;
    norm_dir.w = 0.0f;
}
static inline void PrepareDirection(Vec4 &dir, Model *model, const Vec4 &target)
{
    Vec4 out_v1;
    FUN_00022434(&out_v1, &model->pos, &target);
    dir.x = out_v1.x;
    dir.y = 0.0f;
    dir.z = out_v1.z;
    dir.w = out_v1.w;
    ReverseNormalized(dir);
}
static inline Vec4 FinalPosition(const Vec4 &dir, const Vec4 &bone_pos, Vec4 &scaled_dir2)
{
    Vec4 scaled_dir, final_pos;
    FUN_00022498(0.14999999f, &scaled_dir, &dir);
    scaled_dir2 = scaled_dir;
    FUN_00022418(&final_pos, &scaled_dir2, &bone_pos);
    return final_pos;
}

extern "C" void FUN_000c8708(Owner *param_1, int param_2) {
    Matrix44 mat;
    Vec4 dir;
    Vec4 v0_copy;
    Vec4 scaled_dir2;

    Model *a0_obj = DAT_003386b0->players[param_2]->model->model;

    mat.m[0] = DAT_002bc410;
    mat.m[1] = DAT_002bc414;
    mat.m[2] = DAT_002bc418;
    mat.m[3] = DAT_002bc41c;
    mat.m[4] = DAT_002bc420;
    mat.m[5] = DAT_002bc424;
    mat.m[6] = DAT_002bc428;
    mat.m[7] = DAT_002bc42c;
    mat.m[8] = DAT_002bc430;
    mat.m[9] = DAT_002bc434;
    mat.m[10] = DAT_002bc438;
    mat.m[11] = DAT_002bc43c;
    mat.m[12] = DAT_002bc440;
    mat.m[13] = DAT_002bc444;
    mat.m[14] = DAT_002bc448;
    mat.m[15] = DAT_002bc44c;

    Target *v0 = DAT_003386b0->target;
    v0_copy.x = v0->pos.x;
    v0_copy.y = v0->pos.y;
    v0_copy.z = v0->pos.z;
    v0_copy.w = v0->pos.w;

    PrepareDirection(dir, a0_obj, v0_copy);

    int entry_val = param_1->bones[param_2].id;
    const Vec4 &bone_pos = FUN_00055240(a0_obj, entry_val).row[3];
    mat.row[3] = FinalPosition(dir, bone_pos, scaled_dir2);

    void *snd_obj = DAT_003386b0->sound->handle;
    FUN_000ce754(snd_obj, 3500.0f, 1.0f, 0.0f, &mat, 0, 1);
}
// near miss from lane ag4 (unreviewed)
// Near miss re-worked by lane w3f3: 33/153 words differ, all in one contiguous block from
// the FUN_00022498 call to the tail. Fixes that landed: (1) split the indexed global read so
// the addu is offset+base, (2) entry_val offset+base, (3) `dir.w = -zero;` with a local
// `float zero = 0.0f;` reproduces retail's mtc1 zero/neg.s instead of a 0x80000000 constant,
// (4) Vec4* third arg of FUN_00022418. Remaining: retail materialises &bone_mat.row[3]
// (sp+128) in the FUN_00022498 jal delay slot into s0 and uses `move a2,s0`; ours computes
// it after the scaled_dir2 copy (v0 base + 48). Tried: plain pointer local before/after the
// call, direct &bone_mat.row[3], bone_mat.row+3, reference param (all 42 diffs), int-cast
// (33). The delay-slot placement of the addiu is the last open item.
// improved by lane w3f3 (unreviewed): 67 -> 33 differing words
// 2026-12-05 retry: 10/153 differ, all the normalized and final-position
// temporaries occupying each other's stack slots. The real matrix-return ABI
// and a reference to its translation preserve s0, as in 0x000ce188; typed
// world and owner fields remove raw offset casts. A receiver-first
// FUN_000ce754 prototype fixes the tail. Moving the final position to a caller
// local or wrapping normalization by value did not solve the frame allocation.
// Helper boundaries, negative-zero idiom, array bounds and shared world,
// matrix and owner types remain provisional.
// near miss from lane terraflex-20261205 (unreviewed)
