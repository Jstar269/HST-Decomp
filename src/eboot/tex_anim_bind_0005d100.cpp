/* HSTMATCH module=EBOOT.BIN start=0x0005d100 end=0x0005d4f0 symbol=FUN_0005d100 lang=c++ */
/* Reconstruction by an AI agent: port of tex_anim_bind_0005dfec.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Bind a texture animation to a model: load the textures of its frames, then find the materials whose texture has the
   animation's name, optionally only in the meshes named before a colon, and keep each with its original texture. */
struct Alloc {};
inline void *operator new(unsigned, void *p) { return p; }

struct Material {
    char pad00[0x18];
    const char *texture;      /* 0x18 */
};

struct Texture;
struct Mesh;
struct TexturePool;

struct Binding {
    Mesh *mesh;               /* 0x00 */
    Material *material;       /* 0x04 */
    Texture *texture;         /* 0x08 */
    Binding(Mesh *m, Material *n) : mesh(m), material(n), texture((Texture *)-1) {}
    Binding(const Binding &o) : mesh(o.mesh), material(o.material), texture(o.texture) {}
};

struct BindingVec {
    Binding *data;
    unsigned size;
    unsigned capacity;
};

struct TexAnim {
    int unk00;
    const char *name;         /* 0x04 */
    const char **frameNames;  /* 0x08 */
    unsigned frameCount;      /* 0x0c */
    int unk10[4];
    Texture **frames;         /* 0x20 */
    BindingVec bindings;      /* 0x24 */
    const char *FrameName(unsigned i) const { return frameNames[i]; }
};

/* The library's string: bit 0 of the first word says that the text is on the heap. */
struct String {
    union {
        unsigned flags;       /* 0x00 */
        char local[4];
    };
    unsigned length;          /* 0x04 */
    char *text;               /* 0x08 */
    String(Alloc = Alloc()) { flags = 0; length = 0; text = 0; }
    const char *c_str() const { return (flags & 1) ? text : local + 1; }
};

struct ModelFile {
    char pad00[0x10];
    int unk10;                /* 0x10, the scene */
};

struct Model {
    int unk00[2];
    ModelFile *file;          /* 0x08 */
};

extern "C" {
extern char DAT_00311170[];           /* 3D system */
char *FUN_00014834(const char *, int);                /* strchr */
int FUN_00014934(const char *, const char *);         /* strcmp */
char *FUN_00014d64(const char *, const char *);       /* strstr */
void FUN_00003268(String *, const char *);
void FUN_00004138(String *, int);
int FUN_0002e840(int *);
Mesh *FUN_0002e650(int *, int);
const char *FUN_0002ea44(int *, int);
int FUN_0002e40c(Mesh *);
Material **FUN_0002e3d0(Mesh *, int);
void FUN_00049194(void);
void FUN_000491cc(void);
Texture *FUN_0004f6b4(void *, const char *, TexturePool *, int, int, bool, int, int);
char *FUN_00014788(char *, const char *);             /* strcat */
char *FUN_000149a8(char *, const char *);             /* strcpy */
unsigned FUN_00014a40(const char *);                  /* strlen */
char *FUN_00014b74(char *, const char *, unsigned);   /* strncpy */
void FUN_0005daac(BindingVec *, const Binding *, Alloc);
void FUN_0005daf0(BindingVec *, unsigned);
}

/* Copy a name, with the first occurrence of `from` in it replaced by `to`. */
static inline void ReplaceName(char *out, const char *name, const char *from, const char *to)
{
    FUN_000149a8(out, name);
    if (from && to) {
        const char *found = FUN_00014d64(name, from);
        if (found) {
            int length = found - name;
            FUN_00014b74(out, name, length);
            out[length] = 0;
            const char *rest = found + FUN_00014a40(from);
            FUN_00014788(out, to);
            FUN_00014788(out, rest);
        }
    }
}

static inline void PushBack(BindingVec &v, const Binding &x)
{
    if (v.size < v.capacity) {
        new (v.data + v.size) Binding(x);
        ++v.size;
    } else {
        FUN_0005daac(&v, &x, Alloc());
    }
}

extern "C" void FUN_0005d100(TexAnim *self, Model *model, TexturePool *pool, bool keep, const char *from,
                             const char *to, const char *frameTo)
{
    if (self->bindings.size != 0)
        return;
    for (int i = 0; i < self->frameCount; i++) {
        char path[256];
        ReplaceName(path, self->FrameName(i), from, frameTo);
        self->frames[i] = FUN_0004f6b4(DAT_00311170, path, pool, 0, 0, keep, 64, 1);
    }
    FUN_00049194();
    int *scene = &model->file->unk10;
    int meshCount = FUN_0002e840(scene);
    bool hasPrefix = false;
    String prefix;
    char name[256];
    ReplaceName(name, self->name, from, to);
    const char *texture;
    char *colon = FUN_00014834(name, ':');
    if (colon) {
        hasPrefix = true;
        *colon = 0;
        FUN_00003268(&prefix, name);
        *colon = ':';
        texture = colon + 1;
    } else {
        texture = name;
    }
    for (int i = 0; i < meshCount; i++) {
        Mesh *mesh = FUN_0002e650(scene, i);
        bool wanted = true;
        if (hasPrefix) {
            const char *meshName = FUN_0002ea44(scene, i);
            if (!FUN_00014d64(meshName, prefix.c_str()))
                wanted = false;
        }
        if (wanted) {
            int count = FUN_0002e40c(mesh);
            for (int j = 0; j < count; j++) {
                Material *material = *FUN_0002e3d0(mesh, j);
                if (FUN_00014934(material->texture, texture) == 0) {
                    FUN_000491cc();
                    if (self->bindings.capacity < self->bindings.size + 1)
                        FUN_0005daf0(&self->bindings, self->bindings.size + 1);
                    Binding binding(mesh, material);
                    binding.texture = FUN_0004f6b4(DAT_00311170, texture, pool, 0, 0, 0, 64, 1);
                    PushBack(self->bindings, binding);
                    FUN_00049194();
                    break;
                }
            }
        }
    }
    FUN_000491cc();
    FUN_00004138(&prefix, -1);
}
