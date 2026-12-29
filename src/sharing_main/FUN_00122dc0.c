/* HSTMATCH module=hstp_trans_main.prx start=0x00122dc0 end=0x00122e94 symbol=FUN_00122dc0 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): walk the nine 0x70-byte pages and update the cursor fields; exact match verified; names and types await human review. */
extern void FUN_00121eb4();
extern const char DAT_0038024c[], DAT_00380360[], DAT_00380298[], DAT_00380370[];
#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00121eb4(DAT_0038024c, txt, DAT_00380298, line); for (;;) {} } } while (0)

typedef struct Page {
    char pad00[0x60];
    unsigned char unk60;
    char pad61[0x70 - 0x61];
} Page;

typedef struct PageCursor {
    char pad00[0x44];
    int unk44;
    int unk48;
    char pad4c[0x5c - 0x4c];
    int first;
    int last;
    char pad64[0x80 - 0x64];
    Page pages[9];
} PageCursor;

void FUN_00122dc0(PageCursor *o, int a, int b, int flag)
{
    HST_ASSERT(a >= 0, DAT_00380360, 580);
    HST_ASSERT(a > 0 || b <= 0, DAT_00380370, 581);
    if (flag) {
        int i = o->first;
        if (i >= 0) {
            for (;;) {
                if (o->pages[i].unk60) break;
                if (i == o->last) break;
                i = (i + 8) % 9;
                a++;
            }
        }
    }
    o->unk44 = a;
    o->unk48 = b;
}
