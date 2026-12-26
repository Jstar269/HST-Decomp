/* HSTMATCH module=EBOOT.BIN start=0x0005a770 end=0x0005a8ec symbol=FUN_0005a770 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern Material *DAT_003313c4;      /* default material */
extern Material *DAT_0032b180;      /* material in use */
extern State DAT_00311170;
void FUN_0005185c(Context *);
void FUN_00050824(State *, Material *);
void FUN_00051490(Context *, int x, int y, int w, int h, int, int);
void FUN_00052bf4(Context *, const Matrix *, int type, int format, int count, int, void *vertices);
}

extern "C" void FUN_0005a770(Primitive *self, Context *context, Material *material, const Matrix *matrix)
{
    if (self->count > 0) {
        if (material == 0)
            material = DAT_003313c4;
        if (DAT_0032b180 != material) {
            FUN_0005185c(context);
            FUN_00050824(&DAT_00311170, material);
            FUN_00051490(context, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
        } else {
            FUN_00050824(&DAT_00311170, material);
        }
        if (matrix == 0)
            matrix = &self->matrix;
        switch (self->Type()) {
        case 4:
            FUN_00052bf4(context, matrix, 4, self->format, self->count, 0, self->buffers[self->current]);
            break;
        case 3:
            FUN_00052bf4(context, matrix, 3, self->format, self->count, 0, self->buffers[self->current]);
            break;
        case 1:
            FUN_00052bf4(context, matrix, 1, self->format, self->count, 0, self->buffers[self->current]);
            break;
        }
    }
}
