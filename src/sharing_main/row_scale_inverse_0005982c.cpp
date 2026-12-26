/* HSTMATCH module=hstp_trans_main.prx start=0x0005982c end=0x00059a00 symbol=FUN_0005982c lang=c++ */
/* Reconstruction by an AI agent: port of row_scale_inverse_00058b78.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Row {
    Vec4 r[4];
} Row;

typedef struct Node {
    short index;
} Node;

typedef struct Elem {
    Node *node;
    int pad[3];
} Elem;

typedef struct ListHead {
    char pad0[16];
    char body;
} ListHead;

typedef struct Model {
    char pad0[8];
    ListHead *list;             /* +8 */
} Model;

typedef struct Object {
    char pad0[0x8c];
    Model *model;               /* 0x8c */
    char pad90[0x160 - 0x90];
    Row *rows;                  /* 0x160: 0x40 bytes per row */
    char pad164[8];
    Vec4 *values;               /* 0x16c */
    unsigned char enabled;      /* 0x170 */
} Object;

extern "C" {
extern const char DAT_00376c10[], DAT_00376c78[], DAT_00376c5c[];
void FUN_000593d0(const char *, ...);
int FUN_0002fe30(void *);
Elem *FUN_0002e7cc(char *);
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);
Vec4 *FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
}

static inline void Scale(Vec4 *v, float s) { FUN_000224c0(v, v, s); }

extern "C" void FUN_0005982c(Object *self)
{
    Vec4 scale;
    Elem *elem;
    int n;

    if (self->enabled == 0)
        return;

    if (!self->values) {
        FUN_000593d0(DAT_00376c10, DAT_00376c78, DAT_00376c5c, 788);
        for (;;) {}
    }

    if (self->model->list != 0)
        n = FUN_0002fe30(self->model->list);
    else
        n = 0;

    elem = FUN_0002e7cc(&self->model->list->body);

    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    scale.w = 1.0f;

    for (int i = 0; i < n; i++) {
        Scale(&self->rows[i].r[0], self->values[i].x);
        Scale(&self->rows[i].r[1], self->values[i].y);
        Scale(&self->rows[i].r[2], self->values[i].z);

        if (elem->node->index >= 0) {
            Vec4 *row = &self->values[elem->node->index];
            scale.x = 1.0f / row->x;
            scale.y = 1.0f / row->y;
            scale.z = 1.0f / row->z;
            FUN_00022478(&self->rows[i].r[0], &self->rows[i].r[0], &scale);
            FUN_00022478(&self->rows[i].r[1], &self->rows[i].r[1], &scale);
            FUN_00022478(&self->rows[i].r[2], &self->rows[i].r[2], &scale);
        }
        elem++;
    }
}
