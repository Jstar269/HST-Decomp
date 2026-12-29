/* HSTMATCH module=hstp_trans_main.prx start=0x00198c8c end=0x00198e40 symbol=FUN_00198c8c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the two tables are indexed, as the text of the assert shows, and the assert is a macro; exact match verified; names and types await human review. */
/* prerender.cpp (Sharing debug build). */
struct Picture;
struct Pixels;

enum { CHARACTERS = 15, ROWS = 64, ROW_BYTES = 128, PICTURE_SIZE = 0x48 };

extern char *DAT_003ea870[CHARACTERS];           /* g_pDefCGData */
extern struct Picture *DAT_003ea8ac[CHARACTERS];
extern char DAT_003b7ebc[];
extern void FUN_0001c5f4(void *, const char *);
extern void FUN_0001c73c(void *);
extern int FUN_000143b0(char *, const char *, ...);
extern void *FUN_0004cd8c(const char *, int, int, int);
extern struct Pixels *FUN_0004eaf8(int *, int *, int, int, int, int);
extern void *FUN_00000bcc(unsigned int);
extern struct Picture *FUN_00051964(struct Picture *, const char *, struct Pixels *, int);
extern char *FUN_00051df0(struct Picture *);
extern void *FUN_00011090(void *, const void *, unsigned int);
extern const char DAT_00388244[]; /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00388280[]; /* "prerender.cpp" */
extern const char DAT_00388290[]; /* "menu/chrsel_020_prerender.xb" */
extern const char DAT_003882b0[]; /* "%sdef_%02d.bin" */
extern const char DAT_003882c0[]; /* "data/menu/chrselect/" */
extern const char DAT_003882d8[]; /* "g_pDefCGData[i]" */
extern const char DAT_003882e8[]; /* "PreD%02d" */
extern void FUN_00197f88(const char *, ...);

#define ASSERT_DATA(p) \
    if (!(p)) { \
        FUN_00197f88(DAT_00388244, DAT_003882d8, DAT_00388280, 764); \
        for (;;) {} \
    }

/* Loads data/menu/chrselect/def_NN.bin of every character and copies its picture of 64 rows into a new picture
   "PreDNN". */
void FUN_00198c8c(void)
{
    char path[64];
    int width;
    int height;
    char name[64];
    int i;
    int row;
    struct Pixels *pixels;
    struct Picture *picture;
    char *data;
    char *to;

    if (DAT_003ea870[0])
        return;
    width = 0;
    height = 0;
    FUN_0001c5f4(DAT_003b7ebc, DAT_00388290);
    for (i = 0; i < CHARACTERS; i++) {
        FUN_000143b0(path, DAT_003882b0, DAT_003882c0, i);
        DAT_003ea870[i] = FUN_0004cd8c(path, 0, 16, 1);
        ASSERT_DATA(DAT_003ea870[i]);
        data = DAT_003ea870[i];
        if (data) {
            FUN_000143b0(name, DAT_003882e8, i);
            pixels = FUN_0004eaf8(&width, &height, 1, 0, 64, 64);
            picture = FUN_00000bcc(PICTURE_SIZE);
            if (picture)
                picture = FUN_00051964(picture, name, pixels, 0);
            to = FUN_00051df0(picture);
            for (row = 0; row < ROWS; row++)
                FUN_00011090(to + row * ROW_BYTES, data + row * ROW_BYTES, ROW_BYTES);
            DAT_003ea8ac[i] = picture;
        }
    }
    FUN_0001c73c(DAT_003b7ebc);
}
