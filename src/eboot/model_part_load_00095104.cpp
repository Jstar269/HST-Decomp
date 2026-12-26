/* HSTMATCH module=EBOOT.BIN start=0x00095104 end=0x000952f8 symbol=FUN_00095104 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane fm8); exact match verified; names and types await human review. */
/* Loads one character model part; when the ad hoc version is missing it falls back to the normal one, and coloured
   body and head parts get the textures of their colour. */
#pragma inline_depth(8)
struct TextureSet;
struct Part {
    int kind;     /* 0x1b0 */
    int number;   /* 0x1b4 */
    short colour; /* 0x1b8 */
    bool adhoc;   /* 0x1ba */

    bool HasNoAdhoc() const { return kind == 0 || kind == 5; }
    void Clear() { kind = 6; number = -1; colour = 0; adhoc = false; }
};
struct Model {
    virtual void Virtual08();
    virtual void Virtual0c();
    virtual bool Load(const char *path, const char *textures, int, int, int, int);
    virtual void Release();
    char pad4[0x8c - 4];
    TextureSet *textures; /* 0x8c */
    char pad90[0x1b0 - 0x90];
    Part part;
};
extern "C" {
extern const char *DAT_002beb50[]; /* texture name endings of the colours */
void FUN_00053b04(TextureSet *self, const char *folder, const char **rule, int extra); /* load again under a changed name */
void FUN_000952f8(int kind, int number, char *texture_path, char *model_path, bool adhoc);
}

extern "C" bool FUN_00095104(Model *self, int kind, int number, short colour, bool adhoc)
{
    bool loaded = false;
    self->Release();
    self->part.Clear();
    self->part.kind = kind;
    self->part.number = number;
    self->part.colour = colour;
    adhoc = self->part.HasNoAdhoc() ? false : adhoc;
    self->part.adhoc = adhoc;
    if (self->part.number >= 0) {
        char path[64];
        char folder[64];
        FUN_000952f8(self->part.kind, self->part.number, path, folder, self->part.adhoc);
        loaded = self->Load(path, folder, 0, 0, 0, 1);
        if (!loaded && self->part.adhoc && self->part.kind != 2) {
            self->part.adhoc = false;
            FUN_000952f8(self->part.kind, self->part.number, path, folder, self->part.adhoc);
            loaded = self->Load(path, folder, 0, 0, 0, 1);
        }
        if (loaded && (self->part.kind == 1 || self->part.kind == 2) && self->part.colour != 0) {
            const char *rename[2] = { DAT_002beb50[0], DAT_002beb50[self->part.colour] };
            FUN_00053b04(self->textures, folder, rename, 1);
        }
    }
    return loaded;
}
