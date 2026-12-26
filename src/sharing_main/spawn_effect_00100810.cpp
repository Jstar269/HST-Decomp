/* HSTMATCH module=hstp_trans_main.prx start=0x00100810 end=0x00100a38 symbol=FUN_00100810 lang=c++ helpers=FUN_000f9728@0x000f9728-0x000f9754 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s1, Sonnet 5.6); MATCH-PENDING matching idiom: switch on the node pointer cast to int for a null test; exact match verified; names and types await human review. */
extern "C" {
static void FUN_000f9728(...) {}
}
extern "C" const char DAT_0037f038[], DAT_0037f064[], DAT_0037f074[];
struct Vec4_00100810 { float x, y, z, w; };
struct Ids_00100810 { int v[4]; };
extern "C" const Ids_00100810 DAT_0037f028;
struct Match_00100810 { char pad_00[0x45]; unsigned char doubles; char pad_46[0x50 - 0x46]; int server; char pad_54[0x98 - 0x54]; int striker; };
struct Model_00100810 { char pad_00[4]; int id; char pad_08[0x50]; struct Node_00100810 *node; };
struct Node_00100810 { char pad_00[0x8c]; int visible; };
struct Body_00100810 { char pad_000[0x5bc]; Model_00100810 *model; };
struct Game_00100810 { char pad_00[0x70]; Body_00100810 *bodies[4]; };
struct Fx_00100810 { char pad_00[0x88]; void *emitter; };
struct Self_00100810 { char pad_00[0x3c]; Fx_00100810 *fx; };
extern "C" Match_00100810 *DAT_003e1e84;
extern "C" Game_00100810 *DAT_003e19f0;
extern "C" void FUN_000fb3cc(void *, int, Node_00100810 *, int, Vec4_00100810 *, int);
static inline bool Singles_00100810() { return (DAT_003e1e84->doubles != 0) ^ 1; }
extern "C" void FUN_00100810(Self_00100810 *self, int type, Node_00100810 *node, int id, int unused4, const Vec4_00100810 *pos, int extra, bool alt)
{
    Ids_00100810 ids;
    Vec4_00100810 color = *pos;
    if (type == 4 && !Singles_00100810())
        return;
    if (type == 17)
        return;
    switch ((int)node) {
    case 0: {
        int index = DAT_003e1e84->striker;
        if (index < 0)
            index = DAT_003e1e84->server;
        if (type == 4) {
            ids = DAT_0037f028;
            index = ids.v[index];
        }
        Model_00100810 *model = DAT_003e19f0->bodies[index]->model;
        node = model->node;
        id = model->id;
    } break;
    }
    switch (type) {
    case 1:
    case 11:
    case 2:
    case 12:
    case 14:
    case 15:
    case 7:
        break;
    default:
        extra = 0;
        break;
    }
    switch (type) {
    case 1:
    case 11:
        if (alt)
            type = 14;
        break;
    case 2:
    case 12:
        if (alt)
            type = 15;
        break;
    case 0:
        if (alt)
            type = 7;
        break;
    }
    color.x = 0.0f;
    color.y = 0.0f;
    color.z = 0.0f;
    color.w = 1.0f;
    if (node && node->visible) {
        if (!(id >= 0)) {
            FUN_000f9728(DAT_0037f038, DAT_0037f064, DAT_0037f074, 6325);
            for (;;) {}
        }
        Fx_00100810 *fx = self->fx;
        if (fx && fx->emitter)
            FUN_000fb3cc(fx->emitter, type, node, id, &color, extra);
    }
}
