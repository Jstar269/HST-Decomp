/* HSTMATCH module=hstp_trans_main.prx start=0x000c0ef8 end=0x000c0fbc symbol=FUN_000c0ef8 lang=c99 */
/* Clone of src/eboot/check_entry_count_000bd97c.c (hstclone.py tag s10172123g8r1s) corrected by an AI agent (Codex, gpt-6.3-astra): matched the session key at offset 0x3e against occupied member slots; exact match verified; names and types await human review. */
#include "hst/member_session.h"

extern int FUN_0001100c(const void *s1, const void *s2, int n);

static inline int FindMatch(MemberSession *obj, const char *target) {
    int i = 0;
    for (; i < MEMBER_MAX; i++) {
        if (obj->members[i].used == 0)
            continue;
        if (FUN_0001100c(obj->members[i].name.c, target, 6) != 0)
            continue;
        return i;
    }
    return -1;
}

int FUN_000c0ef8(MemberSession *obj) {
    const char *target = obj->unk3e;
    int match = FindMatch(obj, target);
    int count = 0;
    int j = 0;
    do {
        if (obj->flags[j] != 0 || j == match) {
            count++;
        }
        j++;
    } while (j < MEMBER_MAX);

    return obj->count == count;
}
