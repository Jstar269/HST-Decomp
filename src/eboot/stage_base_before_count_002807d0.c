/* HSTMATCH module=EBOOT.BIN start=0x002807d0 end=0x00280830 symbol=FUN_002807d0 lang=c99 */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): type the scene data and stage comparison buffer; exact match verified; names and types await human review. */
typedef struct Stage {
    char pad00[0x12d];
    unsigned char unk12d;
    char pad12e[0x272];
    char data[6];
    char pad3a6[0xb2];
} Stage;

typedef struct SceneData {
    char pad00[0x2c00];
    unsigned char unk2c00;
    char pad2c01[0x477];
    Stage stage;
    int count;
} SceneData;

typedef struct Scene {
    char pad00[0x40];
    SceneData *data;
} Scene;

extern Scene *DAT_003386c8;
extern int FUN_0001100c(void *p, void *self, int n);

void FUN_002807d0(void *self)
{
    Scene *g = DAT_003386c8;
    SceneData *o;
    Stage *base;

    if (g == 0)
        return;
    o = g->data;
    if (o->unk2c00 == 0)
        return;
    base = &o->stage;
    if (o->count <= 0)
        return;
    if (FUN_0001100c(base->data, self, 6) != 0)
        return;
    base->unk12d = 0;
}
