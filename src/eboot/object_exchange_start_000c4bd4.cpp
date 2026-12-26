/* HSTMATCH module=EBOOT.BIN start=0x000c4bd4 end=0x000c4eb8 symbol=FUN_000c4bd4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Start the online game's object exchange: give every member of the session its share of the objects, the own ones
   as the master and the others as copies. */
#include "hst/member_host.h"

struct SharedObj {            /* 464 bytes */
    bool master;              /* 0x000 */
    char pad001[0x1d0 - 0x001];
};

struct Channel;

struct ObjectExchange {
    char pad000[0x040];
    SharedObj objects[4];     /* 0x040 */
    int state;                /* 0x780 */
    Channel *channel;         /* 0x784 */
};

extern "C" {
extern MemberHost *DAT_00338ac4;
extern bool DAT_003417b8;             /* doubles */
extern int DAT_00338af4[];            /* number of objects of each member */
extern int DAT_002d5b08[];            /* first object of each member */
void *FUN_00000bcc(unsigned int size);
Channel *FUN_00285f28(void *);
void FUN_000c4a24(ObjectExchange *);
int FUN_000bd378(MemberHost *, void *data, int size);
int FUN_000bd480(MemberHost *, int member, void *data, int size);
}

extern "C" void FUN_000c4bd4(ObjectExchange *self)
{
    void *memory = FUN_00000bcc(200);
    if (memory != 0)
        memory = FUN_00285f28(memory);
    self->channel = (Channel *)memory;
    FUN_000c4a24(self);
    self->state = 1;
    const int own = DAT_00338ac4->cur;
    const int members = DAT_003417b8 == false ? 2 : 4;
    for (int i = 0; i < members; i++) {
        if (!DAT_00338ac4->members[i].used)
            continue;
        if (i == own) {
            const int count = DAT_00338af4[i];
            SharedObj *list = &self->objects[DAT_002d5b08[i]];
            FUN_000bd378(DAT_00338ac4, list, count * sizeof(SharedObj));
            for (int k = 0; k < count; k++)
                list[k].master = true;
        } else {
            const int count = DAT_00338af4[i];
            SharedObj *list = &self->objects[DAT_002d5b08[i]];
            FUN_000bd480(DAT_00338ac4, i, list, count * sizeof(SharedObj));
            for (int k = 0; k < count; k++)
                list[k].master = false;
        }
    }
}
