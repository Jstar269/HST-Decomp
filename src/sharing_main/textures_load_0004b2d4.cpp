/* HSTMATCH module=hstp_trans_main.prx start=0x0004b2d4 end=0x0004b438 symbol=FUN_0004b2d4 lang=c++ */
/* Clone of src/eboot/textures_load_0004b0f8.cpp: addresses substituted; exact match verified; names and types await human review. */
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
extern const char DAT_00376178[]; /* "%s%s.bmp" */
extern const char DAT_00376184[]; /* "%s%s" */
int FUN_000143b0(char *text, const char *format, ...); /* sprintf */
char *FUN_00014cfc(const char *text, int c);           /* strrchr */
void FUN_00048fb8();                                   /* enters the graphics library */
void FUN_00049020();                                   /* leaves it */
int FUN_0002b668(void *scene);                         /* number of textures */
const char *FUN_0002b670(void *scene, unsigned short index); /* file name of a texture */
}
struct C_0004a128 {
    int word[7];
    int unk1c;
    int slot;
    C_0004a128();
    ~C_0004a128();
};
extern "C" void FUN_0004a220(C_0004a128 *self, const char *path); /* loads a texture */
struct Collision {
    void *scene;       /* 0x00 */
    int unk04;
    C_0004a128 *textures; /* 0x08 */
};

static inline int CountTextures(Collision *self)
{
    FUN_00048fb8();
    int count = FUN_0002b668(self->scene);
    FUN_00049020();
    return count;
}
static inline const char *TextureName(Collision *self, int index)
{
    FUN_00048fb8();
    const char *name = FUN_0002b670(self->scene, index);
    FUN_00049020();
    return name;
}

extern "C" void FUN_0004b2d4(Collision *self, const char *folder, const char *bmp_folder)
{
    if (self->textures) {
        delete[] self->textures;
        self->textures = 0;
    }
    FUN_00048fb8();
    int count = FUN_0002b668(self->scene);
    FUN_00049020();
    self->textures = new C_0004a128[count];
    for (int i = 0; i < count; i++) {
        const char *name = TextureName(self, i);
        if (name) {
            char path[256];
            const char *at = FUN_00014cfc(name, '@');
            if (at && bmp_folder)
                FUN_000143b0(path, DAT_00376178, bmp_folder, at + 1);
            else
                FUN_000143b0(path, DAT_00376184, folder, name);
            FUN_0004a220(&self->textures[i], path);
        }
    }
}
