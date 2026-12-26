/* HSTMATCH module=hstp_trans_main.prx start=0x0005b540 end=0x0005b6bc symbol=FUN_0005b540 lang=c++ */
/* Reconstruction by an AI agent: port of primitive_draw_0005a770.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
enum { SCREEN_WIDTH = 480, SCREEN_HEIGHT = 272 };

struct Context;
struct Material;
struct State;
struct Matrix { float m[16]; };

/* A vertex list with a few buffers that are filled in turn. */
struct Primitive {
    virtual void v0();
    virtual int Type();
    char pad04[0x10 - 4];
    Matrix matrix;          /* 0x10 */
    char pad50[4];
    int current;            /* 0x54 */
    int unk58;
    int count;              /* 0x5c */
    int format;             /* 0x60 */
    void *buffers[1];       /* 0x64 */
};

extern "C" {
extern Material *DAT_003da704;      /* default material */
extern Material *DAT_003d44c0;      /* material in use */
extern State DAT_003ba4b0;
void FUN_000522c0(Context *);
void FUN_00051138(State *, Material *);
void FUN_00051e30(Context *, int x, int y, int w, int h, int, int);
void FUN_000536b4(Context *, const Matrix *, int type, int format, int count, int, void *vertices);
}

extern "C" void FUN_0005b540(Primitive *self, Context *context, Material *material, const Matrix *matrix)
{
    if (self->count > 0) {
        if (material == 0)
            material = DAT_003da704;
        if (DAT_003d44c0 != material) {
            FUN_000522c0(context);
            FUN_00051138(&DAT_003ba4b0, material);
            FUN_00051e30(context, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
        } else {
            FUN_00051138(&DAT_003ba4b0, material);
        }
        if (matrix == 0)
            matrix = &self->matrix;
        switch (self->Type()) {
        case 4:
            FUN_000536b4(context, matrix, 4, self->format, self->count, 0, self->buffers[self->current]);
            break;
        case 3:
            FUN_000536b4(context, matrix, 3, self->format, self->count, 0, self->buffers[self->current]);
            break;
        case 1:
            FUN_000536b4(context, matrix, 1, self->format, self->count, 0, self->buffers[self->current]);
            break;
        }
    }
}
