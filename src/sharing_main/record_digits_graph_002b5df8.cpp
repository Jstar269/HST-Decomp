/* HSTMATCH module=hstp_trans_main.prx start=0x002b5df8 end=0x002b6160 symbol=FUN_002b5df8 lang=c++ */
/* Reconstruction by an AI agent: port of record_digits_graph_002a6668.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Model {
    char pad[0x24];
    int f24, f28;
};

struct ItemDef {
    int layer;
    char *name;
    int value;
};

struct Quad {
    int x[4];
    int y[4];
};

struct Digits {
    int d[7];
};

struct Screen {
    char pad0[0x68];
    Model *digits[7];
    char pad84[0x8c - 0x84];
    Model *graph;
    char pad90[0x898 - 0x90];
    Quad quads[(0x1558 - 0x898) / 32];
    unsigned char show_graph;
    char pad1559[0x16f0 - 0x1559];
    int nquads;
    char pad16f4[0x1700 - 0x16f4];
    void *tex;
};

extern "C" {
extern char *DAT_003ea8e8;
extern Digits DAT_003aa0f8;
extern ItemDef DAT_003a9de0[];
extern int DAT_003aa114;
extern int DAT_003aa118;
int FUN_002be948(char *);
int FUN_002be950(char *);
void FUN_00105470(Model *, int);
void FUN_00051e30(void *tex, int a, int b, int w, int h, int c, int d);
void FUN_00052c14(float, float, float, float, float, float, float, float, float, void *, int, int, int);
void FUN_0005261c(float, float, float, float, float, float, void *, int, int);
void FUN_000522c0(void *tex);
}

extern "C" void FUN_002b5df8(Screen *self)
{
    char *stats = DAT_003ea8e8 + 0x87128;
    int n = FUN_002be948(stats);
    Digits d = DAT_003aa0f8;
    d.d[4] = n >= 100 ? (n / 100) % 10 : -1;
    d.d[5] = n >= 10 ? (n / 10) % 10 : -1;
    d.d[6] = n % 10;
    if (self->show_graph == 0 || FUN_002be950(stats) > 100) {
        for (int i = 0; i < 7; i++)
            FUN_00105470(self->digits[i], 1);
    } else {
        for (int i = 0; i < 7; i++) {
            if (d.d[i] >= 0) {
                FUN_00105470(self->digits[i], 0);
                int v = DAT_003a9de0[i + 1].value + d.d[i];
                Model *m = self->digits[i];
                m->f24 = v;
                m->f28 = v;
            } else {
                FUN_00105470(self->digits[i], 1);
            }
        }
    }
    FUN_002be950(stats);
    if (self->show_graph != 0) {
        FUN_00105470(self->graph, 1);
        FUN_00051e30(self->tex, 0, 0, 480, 272, 0, 0);
        for (int i = 0; i < self->nquads - 1; i++) {
            Quad *q = &self->quads[i];
            FUN_00052c14(q->x[0], q->y[0], 65280.0f, q->x[1], q->y[1], 65280.0f, q->x[2], q->y[2], 65280.0f,
                         self->tex, DAT_003aa114, DAT_003aa114, DAT_003aa114);
            FUN_00052c14(q->x[0], q->y[0], 65280.0f, q->x[2], q->y[2], 65280.0f, q->x[3], q->y[3], 65280.0f,
                         self->tex, DAT_003aa114, DAT_003aa114, DAT_003aa114);
            FUN_0005261c(q->x[0], q->y[0], 65280.0f, q->x[3], q->y[3], 65280.0f, self->tex, DAT_003aa118,
                         DAT_003aa118);
        }
        FUN_000522c0(self->tex);
    } else {
        FUN_00105470(self->graph, 0);
    }
}
