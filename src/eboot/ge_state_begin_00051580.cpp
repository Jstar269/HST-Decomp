/* HSTMATCH module=EBOOT.BIN start=0x00051580 end=0x00051714 symbol=FUN_00051580 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane fm11); exact match verified; names and types await human review. */
/* Writes the GE commands that open a 2D batch: texture, scissor rectangle, alpha test, texture function, depth
   mask and blending. */
struct Renderer {
    char pad00[0x1c];
    int blend;              /* 0x1c */
    unsigned char no_depth; /* 0x20 */
    unsigned char blending; /* 0x21 */
    unsigned char alpha;    /* 0x22 */
    char pad23;
    int context;            /* 0x24 */
    unsigned *list;         /* 0x28 */
    int left;               /* 0x2c */
    int top;                /* 0x30 */
    int right;              /* 0x34 */
    int bottom;             /* 0x38 */
    void Put(unsigned word) { *list = word; list++; }
    void Put(unsigned a, unsigned b) { list[0] = a; list[1] = b; list += 2; }
};
extern "C" {
unsigned *FUN_00036c28(unsigned *list, int context, int texture);
unsigned *FUN_00036eb8(unsigned *list, int blend);
}

extern "C" void FUN_00051580(Renderer *self, int texture)
{
    if (texture >= 0)
        self->list = FUN_00036c28(self->list, self->context, texture);
    self->list[0] = 0xd4000000u | self->top << 10 | self->left;
    self->list[1] = 0xd5000000u | self->bottom << 10 | self->right;
    self->list += 2;
    self->list[0] = 0xdbff0006;
    self->list[1] = 0x22000001;
    self->list += 2;
    self->Put(0x1d000000);
    self->Put(0xc9010000u | self->alpha << 8);
    self->Put(0xe8000000);
    self->Put(0x24000000);
    if (self->no_depth)
        self->Put(0xe7000001);
    else
        self->Put(0xe7000000);
    if (self->blending) {
        self->Put(0x21000001);
        self->list = FUN_00036eb8(self->list, self->blend);
    } else {
        self->Put(0x21000000);
    }
}
