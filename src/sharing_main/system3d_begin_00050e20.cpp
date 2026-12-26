/* HSTMATCH module=hstp_trans_main.prx start=0x00050e20 end=0x000510c4 symbol=FUN_00050e20 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Start the 3D system for a frame: report a pending graphics error, reset the camera matrices and create the render
   stage. */
struct Vec4 {
    float v[4];
};

struct Mat4 {
    Vec4 row[4];
};

struct RenderStage;

struct System3d {
    char pad00000[0x1a00c];
    RenderStage *stage;       /* 0x1a00c, m_pRenderStage */
    int unk1a010[4];          /* 0x1a010 */
    Mat4 view;                /* 0x1a020 */
    Mat4 projection;          /* 0x1a060 */
};

extern "C" {
extern Mat4 DAT_002cc260;       /* identity */
extern char DAT_003ba4b0[];
extern const char DAT_003763c8[];     /* "i3d.cpp" */
extern const char DAT_003767fc[];
extern const char DAT_0037638c[];     /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00376994[];     /* "m_pRenderStage == NULL" */
int FUN_00039fec(void);
void FUN_0004f864(void *, int, const char *, int, const char *);
void FUN_0004efe0(const char *, ...);
void FUN_000510c4(System3d *, float);
}

extern "C" void FUN_00050e20(System3d *self)
{
    int error = FUN_00039fec();
    if (error)
        FUN_0004f864(DAT_003ba4b0, error, DAT_003763c8, 1869, DAT_003767fc);
    self->unk1a010[0] = 0;
    self->unk1a010[1] = 0;
    self->unk1a010[2] = 0;
    self->unk1a010[3] = 0;
    self->view.row[0] = DAT_002cc260.row[0];
    self->view.row[1] = DAT_002cc260.row[1];
    self->view.row[2] = DAT_002cc260.row[2];
    self->view.row[3] = DAT_002cc260.row[3];
    self->projection.row[0] = DAT_002cc260.row[0];
    self->projection.row[1] = DAT_002cc260.row[1];
    self->projection.row[2] = DAT_002cc260.row[2];
    self->projection.row[3] = DAT_002cc260.row[3];
    if (self->stage) {
        FUN_0004efe0(DAT_0037638c, DAT_00376994, DAT_003763c8, 1881);
        for (;;) {
        }
    }
    FUN_000510c4(self, 0.0f);
}
