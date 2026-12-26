/* HSTMATCH module=EBOOT.BIN start=0x000bc800 end=0x000bc99c symbol=FUN_000bc800 lang=c++ helpers=FUN_000ba3ac@0x000ba3ac-0x000ba3d8 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lanes sy4 and terraflex); exact match verified; names and types await human review. */
/* Sends the list of the members in use (address, slot number, flag) to every other member over the PTP link. */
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
extern const char DAT_002d53a4[];
extern const char DAT_002d53c4[];
void *FUN_00011090(void *dst, const void *src, unsigned size);
static void FUN_000ba3ac(...) {}
int FUN_000bdb14(MemberSession *session, int socket, const EtherAddr *to, unsigned port, const void *data, int size, int timeout, int flag);
}

extern "C" void FUN_000bc800(MemberSession *session)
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
            int error = FUN_000bdb14(session, session->socket, &session->member[i].address, session->port, session->buffer, size, 0, 1);
            if (error < 0)
                FUN_000ba3ac(DAT_002d53a4, error);
        }
    }
    FUN_000ba3ac(DAT_002d53c4);
}
