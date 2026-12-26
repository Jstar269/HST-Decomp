/* HSTMATCH module=hstp_trans_main.prx start=0x000bfc74 end=0x000bfe40 symbol=FUN_000bfc74 lang=c++ helpers=FUN_000bd6f0@0x000bd6f0-0x000bd71c */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. The local logger is placed by helpers=. */
enum { MEMBER_COUNT = 16 };

struct EtherAddr {
    char byte[6];
};
struct Clock {                  /* two words, copied as a pair */
    int word[2];
};
struct Member {
    EtherAddr address;      /* 0x00 */
    unsigned char used;     /* 0x06 */
};
struct ListHeader {
    int kind;               /* 0x00 */
    int size;               /* 0x04 */
    Clock clock;            /* 0x08 */
    int count;              /* 0x10 */
};
struct ListEntry {
    EtherAddr address;      /* 0x00 */
    int slot;               /* 0x08 */
    unsigned char flag;     /* 0x0c */
};
struct MemberSession {
    char pad000[0x10];
    unsigned short port;    /* 0x010 */
    char pad012[0x58 - 0x12];
    Member member[MEMBER_COUNT]; /* 0x058 */
    char pad0c8[0x17c - 0xc8];
    int socket;             /* 0x17c */
    char pad180[0x188 - 0x180];
    char *buffer;           /* 0x188 */
    char pad18c[0x198 - 0x18c];
    int self;               /* 0x198 slot of this console */
    char pad19c[0x21c - 0x19c];
    unsigned char flag[MEMBER_COUNT]; /* 0x21c */
    char pad22c[0x27c - 0x22c];
    Clock clock;            /* 0x27c */
};
extern "C" {
extern const char DAT_0037bcd8[];
extern const char DAT_0037bcf8[];
extern const char DAT_0037b7e4[];
extern const char DAT_0037bcb0[];
extern const char DAT_0037b818[];
void *FUN_00011090(void *dst, const void *src, unsigned size);
static void FUN_000bd6f0(...) {}
int FUN_000c1090(MemberSession *session, int socket, const EtherAddr *to, unsigned port, const void *data, int size, int timeout, int flag);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_000bd6f0(DAT_0037b7e4, txt, DAT_0037b818, line); for (;;) {} } } while (0)

extern "C" void FUN_000bfc74(MemberSession *session)
{
    if (session->buffer == 0)
        return;
    int count = 0;
    for (int i = 0; i < MEMBER_COUNT; i++) {
        if (session->member[i].used)
            count++;
    }
    ListHeader header;
    header.kind = 0;
    header.clock = session->clock;
    header.count = count;
    int size = sizeof(ListHeader) + count * sizeof(ListEntry);
    header.size = size;
    char *out = session->buffer;
    FUN_00011090(out, &header, sizeof(header));
    out += sizeof(header);
    for (int i = 0; i < MEMBER_COUNT; i++) {
        if (session->member[i].used) {
            ListEntry entry;
            entry.address = session->member[i].address;
            entry.slot = i;
            entry.flag = session->flag[i];
            FUN_00011090(out, &entry, sizeof(entry));
            out += sizeof(entry);
        }
    }
    for (int i = 0; i < MEMBER_COUNT; i++) {
        if (session->member[i].used && i != session->self) {
            HST_ASSERT(size == (out - session->buffer), DAT_0037bcb0, 1037);
            int error = FUN_000c1090(session, session->socket, &session->member[i].address, session->port, session->buffer, size, 0, 1);
            if (error < 0)
                FUN_000bd6f0(DAT_0037bcd8, error);
        }
    }
    FUN_000bd6f0(DAT_0037bcf8);
}
