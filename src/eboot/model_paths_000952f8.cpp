/* HSTMATCH module=EBOOT.BIN start=0x000952f8 end=0x0009547c symbol=FUN_000952f8 lang=c++ rodata=0x002beb60 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane fm6); exact match verified; names and types await human review. */
/* Builds the folder and the texture file path of a character model part; adhoc play has its own textures for body,
   head and accessories. */
extern "C" {
extern const char DAT_002d2ae4[]; /* "data/chara/model/body/" */
extern const char DAT_002d2afc[]; /* "body" */
extern const char DAT_002d2b04[]; /* "data/chara/model/face/" */
extern const char DAT_002d2b1c[]; /* "face" */
extern const char DAT_002d2b24[]; /* "data/chara/model/head/" */
extern const char DAT_002d2b3c[]; /* "head" */
extern const char DAT_002d2b44[]; /* "data/chara/model/etc/" */
extern const char DAT_002d2b5c[]; /* "etc" */
extern const char DAT_002d2b60[]; /* "data/chara/model/racket/" */
extern const char DAT_002d2b7c[]; /* "racket" */
extern const char DAT_002d2b84[]; /* "%s%02d/" */
extern const char DAT_002d2b8c[]; /* "data/chara/adhoc/model/body/" */
extern const char DAT_002d2bac[]; /* "data/chara/adhoc/model/head/" */
extern const char DAT_002d2bcc[]; /* "data/chara/adhoc/model/etc/" */
extern const char DAT_002d2be8[]; /* "%s%02d/%s%02d.i3r" */
int FUN_000143b0(char *to, const char *format, ...); /* sprintf */
}

extern "C" void FUN_000952f8(int kind, int number, char *texture_path, char *model_path, bool adhoc)
{
    const char *folder = 0;
    const char *name = 0;
    switch (kind) {
    case 2:
        folder = DAT_002d2ae4;
        name = DAT_002d2afc;
        break;
    case 0:
        folder = DAT_002d2b04;
        name = DAT_002d2b1c;
        break;
    case 1:
        folder = DAT_002d2b24;
        name = DAT_002d2b3c;
        break;
    case 3:
        folder = DAT_002d2b44;
        name = DAT_002d2b5c;
        break;
    case 4:
        folder = DAT_002d2b44;
        name = DAT_002d2b5c;
        break;
    case 5:
        folder = DAT_002d2b60;
        name = DAT_002d2b7c;
        break;
    }
    FUN_000143b0(model_path, DAT_002d2b84, folder, number);
    if (adhoc) {
        switch (kind) {
        case 2:
            folder = DAT_002d2b8c;
            break;
        case 1:
            folder = DAT_002d2bac;
            break;
        case 3:
        case 4:
            folder = DAT_002d2bcc;
            break;
        }
    }
    FUN_000143b0(texture_path, DAT_002d2be8, folder, number, name, number);
}
