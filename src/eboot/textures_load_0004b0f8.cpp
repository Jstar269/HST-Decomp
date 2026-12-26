/* HSTMATCH module=EBOOT.BIN start=0x0004b0f8 end=0x0004b25c symbol=FUN_0004b0f8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Loads the textures that a model file names, each from the common folder or, for a name with an at sign, as a
   bitmap from the folder of the character. */
#pragma inline_depth(8)
#pragma exceptions off
extern "C" {
void *FUN_00000a90(unsigned size); /* operator new[] */
}
inline void *operator new[](unsigned size) { return FUN_00000a90(size); }
extern "C" {
extern const char DAT_002d08f4[]; /* "%s%s.bmp" */
extern const char DAT_002d0900[]; /* "%s%s" */
int FUN_000143b0(char *text, const char *format, ...); /* sprintf */
char *FUN_00014cfc(const char *text, int c);           /* strrchr */
void FUN_00049194();                                   /* enters the graphics library */
void FUN_000491cc();                                   /* leaves it */
int FUN_0002b640(void *scene);                         /* number of textures */
const char *FUN_0002b648(void *scene, unsigned short index); /* file name of a texture */
}
struct C_0004a158 {
    int word[7];
    int unk1c;
    int slot;
    C_0004a158();
    ~C_0004a158();
};
extern "C" void FUN_0004a250(C_0004a158 *self, const char *path); /* loads a texture */
struct Collision {
    void *scene;       /* 0x00 */
    int unk04;
    C_0004a158 *textures; /* 0x08 */
};

static inline int CountTextures(Collision *self)
{
    FUN_00049194();
    int count = FUN_0002b640(self->scene);
    FUN_000491cc();
    return count;
}
static inline const char *TextureName(Collision *self, int index)
{
    FUN_00049194();
    const char *name = FUN_0002b648(self->scene, index);
    FUN_000491cc();
    return name;
}

extern "C" void FUN_0004b0f8(Collision *self, const char *folder, const char *bmp_folder)
{
    if (self->textures) {
        delete[] self->textures;
        self->textures = 0;
    }
    FUN_00049194();
    int count = FUN_0002b640(self->scene);
    FUN_000491cc();
    self->textures = new C_0004a158[count];
    for (int i = 0; i < count; i++) {
        const char *name = TextureName(self, i);
        if (name) {
            char path[256];
            const char *at = FUN_00014cfc(name, '@');
            if (at && bmp_folder)
                FUN_000143b0(path, DAT_002d08f4, bmp_folder, at + 1);
            else
                FUN_000143b0(path, DAT_002d0900, folder, name);
            FUN_0004a250(&self->textures[i], path);
        }
    }
}
