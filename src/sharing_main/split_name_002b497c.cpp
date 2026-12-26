/* HSTMATCH module=hstp_trans_main.prx start=0x002b497c end=0x002b4b00 symbol=FUN_002b497c lang=c++ */
/* Reconstruction by an AI agent: port of split_name_002a51ec.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */

enum { LINE_CHARS = 12, LINE_BYTES = 128 };

struct Font;

extern "C" {
extern Font *DAT_003ba2c4;
extern int DAT_003a9b28;                /* 1 */
extern const char DAT_003a9b2c[];       /* "" */
void FUN_00043530(Font *, const char *text, float *width, float *height, const void *params);
int FUN_00014a40(const char *);
char *FUN_000149a8(char *, const char *);
void *FUN_00011090(void *, const void *, unsigned);
}

static inline const int &Max(const int &a, const int &b) { return a < b ? b : a; }

/* Bytes of the UTF-8 character that starts with c. */
static inline int CharBytes(char c)
{
    int bytes = 1;
    for (int i = 0; i < 8; i++) {
        if ((c & (1 << (7 - i))) == 0) {
            bytes = Max(i, DAT_003a9b28);
            break;
        }
    }
    return bytes;
}

/* Splits a text into a first line of at most twelve characters and the rest. */
extern "C" void FUN_002b497c(const char *text, char *first, char *second)
{
    float width = 0.0f;
    float height = 0.0f;
    FUN_00043530(DAT_003ba2c4, text, &width, &height, 0);
    int length = FUN_00014a40(text);
    int chars = 0;
    FUN_000149a8(first, DAT_003a9b2c);
    FUN_000149a8(second, DAT_003a9b2c);
    int bytes = 0;
    while (bytes < length) {
        char line[LINE_BYTES];
        bytes += CharBytes(text[bytes]);
        FUN_00011090(line, text, bytes);
        line[bytes] = 0;
        chars++;
        FUN_00043530(DAT_003ba2c4, line, &width, &height, 0);
        if (chars > LINE_CHARS - 1 || bytes >= length) {
            FUN_000149a8(first, line);
            FUN_000149a8(second, text + bytes);
            break;
        }
    }
}
