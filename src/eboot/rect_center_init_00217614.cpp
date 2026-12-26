/* HSTMATCH module=EBOOT.BIN start=0x00217614 end=0x00217704 symbol=FUN_00217614 lang=c++ */
/* Clone of src/sharing_main/rect_center_init_002266bc.cpp (hstclone.py tag c072920): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Rect {
    int id;
    short x0, y0, x1, y1;
};

struct Obj {
    int f0;
    int f4;
    int f8;
    short fc;
    short fe;
    Rect *rect;
    short cx, cy;
    short dx0, dy0, dx1, dy1;
    int id;
};

extern "C" {
void FUN_0021791c(Obj *self);
void FUN_00217928(Obj *self);
void FUN_00217934(Obj *self);

void FUN_00217614(Obj *self, Rect *r)
{
    self->f0 = 0;
    self->f4 = 0;
    self->rect = r;
    if (self->rect != 0) {
        self->cx = (self->rect->x0 + self->rect->x1) / 2;
        self->cy = (self->rect->y0 + self->rect->y1) / 2;
        self->dx0 = self->rect->x0 - self->cx;
        self->dy0 = self->rect->y0 - self->cy;
        self->dx1 = self->rect->x1 - self->cx;
        self->dy1 = self->rect->y1 - self->cy;
        self->id = self->rect->id;
        self->fc = 0x80;
    }
    FUN_0021791c(self);
    FUN_00217928(self);
    FUN_00217934(self);
}
}
