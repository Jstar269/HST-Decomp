/* HSTMATCH module=hstp_trans_main.prx start=0x00063354 end=0x00063544 symbol=FUN_00063354 lang=c++ */
/* Reconstruction by an AI agent: port of sound_load_00062468.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
/* Loaded sound: its data, the handle created from it, and optional extra data (flagged by ext). */
struct Snd {
    void *data;             /* 0x00 */
    int handle;             /* 0x04 negative when creation failed */
    unsigned char ext;      /* 0x08 set when the extra data was attached */
    char pad9[0x10 - 9];
    void *extData;          /* 0x10 */
};

/* Values passed to FUN_000750ec with the handle, chosen by the file name. */
enum {
    SOUND_KIND_SYS = 1,
    SOUND_KIND_BGM = 3,
    SOUND_KIND_SGH_DEFAULT = 3,
    SOUND_KIND_JINGLE = 4,
    SOUND_KIND_ENV = 9
};

extern "C" {
extern const char DAT_00377090[];
extern const char DAT_00377098[];
extern const char DAT_003770bc[];
extern const char DAT_003770c4[];
extern const char DAT_003770cc[];
extern const char DAT_003770d4[];
void FUN_00063544(Snd *);
void FUN_000635c8(Snd *);
void *FUN_0004cd8c(const char *, int *, int, int);
char *FUN_00014d64(const char *, const char *);
char *FUN_000149a8(char *, const char *);
int FUN_00103b24(const char *);
int FUN_00073d50(int, void *);
int FUN_00073da0(int, const char *, int);
void FUN_000104e0(void *);
void FUN_000750ec(int, int);
}

/* Loads the sound file `name` into self and creates its handle. For ".sgh" files a companion ".sgb" file is read
   and the handle is classified by the file name prefix. */
extern "C" void FUN_00063354(Snd *self, const char *name, int raw)
{
    FUN_00063544(self);
    int size = 0;
    void *loaded = FUN_0004cd8c(name, &size, 16, 1);
    if (loaded == 0)
        return;
    self->data = loaded;
    FUN_000635c8(self);
    if (FUN_00014d64(name, DAT_00377090)) {
        if (self->handle < 0)
            return;
        char buf[256];
        FUN_000149a8(buf, name);
        char *ext_name = FUN_00014d64(buf, DAT_00377090);
        ext_name[3] = 'b'; /* .sgh -> .sgb */
        if (raw) {
            size = 0;
            self->extData = FUN_0004cd8c(buf, &size, 16, 1);
            if (self->extData) {
                if (FUN_00073d50(self->handle, self->extData)) {
                    self->ext = 1;
                } else if (self->extData) {
                    FUN_000104e0(self->extData);
                    self->extData = 0;
                }
            }
        } else {
            if (FUN_00073da0(self->handle, DAT_00377098, FUN_00103b24(buf)))
                self->ext = 1;
        }
        if (FUN_00014d64(name, DAT_003770bc))
            FUN_000750ec(self->handle, SOUND_KIND_ENV);
        else
            FUN_000750ec(self->handle, SOUND_KIND_SGH_DEFAULT);
    } else {
        if (self->handle < 0)
            return;
        if (FUN_00014d64(name, DAT_003770c4))
            FUN_000750ec(self->handle, SOUND_KIND_BGM);
        else if (FUN_00014d64(name, DAT_003770cc))
            FUN_000750ec(self->handle, SOUND_KIND_JINGLE);
        else if (FUN_00014d64(name, DAT_003770d4))
            FUN_000750ec(self->handle, SOUND_KIND_SYS);
    }
}
