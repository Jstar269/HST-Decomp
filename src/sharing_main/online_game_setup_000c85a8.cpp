/* HSTMATCH module=hstp_trans_main.prx start=0x000c85a8 end=0x000c893c symbol=FUN_000c85a8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s2, Sonnet 5.6); exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s2, Sonnet 5.6); exact match verified; names and types await human review. */
struct Sync;
struct Record { bool local; char pad[0x1d0 - 1]; };
struct Member { unsigned char present; char pad[6]; };
struct Net { char pad0[0x5e]; Member members[4]; char pad1[0x198 - 0x5e - 28]; int self; };
struct OnlineGame {
    char pad0[0x40]; Record records[4];
    int state; Sync *sync;
};
extern "C" {
void *FUN_00000bcc(unsigned int size);
Sync *FUN_00297538(void *p);
void FUN_000c8330(OnlineGame *g);
void FUN_000c08c8(Net *n, Record *r, int size);
void FUN_000c09d0(Net *n, int member, Record *r, int size);
void FUN_000c7fa4(const char *fmt, ...);
extern Net *DAT_003e1e04;
extern bool DAT_003eaaf0;
extern int DAT_0037c4e8[];
extern int DAT_003e1e34[];
extern const char DAT_0037c478[], DAT_0037c548[], DAT_0037c4b8[], DAT_0037c554[];
}
#define HST_ASSERT(cond, expr, line) do { if (!(cond)) { FUN_000c7fa4(DAT_0037c478, expr, DAT_0037c4b8, line); for (;;) {} } } while (0)
extern "C" void FUN_000c85a8(OnlineGame *self)
{
    void *p = FUN_00000bcc(200);
    Sync *s = (Sync *)p;
    if (p)
        s = FUN_00297538(p);
    self->sync = s;
    FUN_000c8330(self);
    self->state = 1;
    int me = DAT_003e1e04->self;
    int count = DAT_003eaaf0 == false ? 2 : 4;
    for (int i = 0; i < count; i++) {
        if (DAT_003e1e04->members[i].present) {
            if (i == me) {
                HST_ASSERT(DAT_0037c4e8[i] >= 0, DAT_0037c548, 245);
                int num = DAT_003e1e34[i];
                HST_ASSERT(num > 0, DAT_0037c554, 247);
                Record *r = &self->records[DAT_0037c4e8[i]];
                FUN_000c08c8(DAT_003e1e04, r, num * sizeof(Record));
                for (int j = 0; j < num; j++)
                    r[j].local = true;
            } else {
                HST_ASSERT(DAT_0037c4e8[i] >= 0, DAT_0037c548, 258);
                int num = DAT_003e1e34[i];
                HST_ASSERT(num > 0, DAT_0037c554, 260);
                Record *r = &self->records[DAT_0037c4e8[i]];
                FUN_000c09d0(DAT_003e1e04, i, r, num * sizeof(Record));
                for (int j = 0; j < num; j++)
                    r[j].local = false;
            }
        }
    }
}
