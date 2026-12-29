/* HSTMATCH module=hstp_trans_main.prx start=0x001ce4f4 end=0x001ce840 symbol=FUN_001ce4f4 lang=c99 rodata=0x002d67f8 */
/* Clone of src/eboot/getter_switch_001c02e0.c (hstclone.py tag c21sn1s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use typed flag arrays and per-kind byte getters; exact match verified; names and types await human review. */
#include "hst/record_table.h"

static inline unsigned char GetSubMark(FlagLookup *self, int idx)
{
    unsigned char *p;
    unsigned char r = 0;
    if (idx >= 0 && idx < 15) {
        p = &self->subs[idx].a;
    } else {
        p = 0;
    }
    if (p != 0) r = *p;
    return r;
}
static inline unsigned char GetMark1(FlagLookup *self, int idx)
{
    unsigned char *p;
    unsigned char r = 0;
    if (idx >= 0 && idx < 640) {
        p = &self->marks1[idx];
    } else {
        p = 0;
    }
    if (p != 0) r = *p;
    return r;
}
static inline unsigned char GetMark2(FlagLookup *self, int idx)
{
    unsigned char *p;
    unsigned char r = 0;
    if (idx >= 0 && idx < 640) {
        p = &self->marks2[idx];
    } else {
        p = 0;
    }
    if (p != 0) r = *p;
    return r;
}
static inline unsigned char GetMark3(FlagLookup *self, int idx)
{
    unsigned char *p;
    unsigned char r = 0;
    if (idx >= 0 && idx < 640) {
        p = &self->marks3[idx];
    } else {
        p = 0;
    }
    if (p != 0) r = *p;
    return r;
}
static inline unsigned char GetPairMark(FlagLookup *self, int idx)
{
    unsigned char *p;
    unsigned char r = 0;
    if (idx >= 0 && idx < 640) {
        p = &self->pairs[idx].a;
    } else {
        p = 0;
    }
    if (p != 0) r = *p;
    return r;
}
static inline unsigned char GetFlagA(FlagLookup *self, int idx)
{
    unsigned char *p;
    unsigned char r = 0;
    if (idx >= 0 && idx < 21) {
        p = &self->flag_a[idx];
    } else {
        p = 0;
    }
    if (p != 0) r = *p;
    return r;
}
static inline unsigned char GetFlagB(FlagLookup *self, int idx)
{
    unsigned char *p;
    unsigned char r = 0;
    if (idx >= 0 && idx < 8) {
        p = &self->flag_b[idx];
    } else {
        p = 0;
    }
    if (p != 0) r = *p;
    return r;
}
unsigned char FUN_001ce4f4(FlagLookup *self, unsigned kind, int idx)
{
    unsigned char r = 0;
    unsigned char *p;
    switch (kind) {
    case 0:
        return GetSubMark(self, idx);
    case 1:
        return GetMark1(self, idx);
    case 2:
        return GetMark2(self, idx);
    case 3:
        return GetMark3(self, idx);
    case 4:
        return GetPairMark(self, idx);
    case 5:
        return GetFlagA(self, idx);
    case 6:
        return GetFlagB(self, idx);
    case 7:
        if (idx >= 0 && idx < 10) {
            p = &self->unkfe9[idx];
        } else {
            p = 0;
        }
        if (p != 0) {
            r = *p;
        }
        break;
    case 8:
        if (idx >= 0 && idx < 10) {
            p = &self->unkff3[idx];
        } else {
            p = 0;
        }
        if (p != 0) {
            r = *p;
        }
        break;
    case 9:
        if (idx >= 0 && idx < 15) {
            p = &self->unkffd[idx];
        } else {
            p = 0;
        }
        if (p != 0) {
            r = *p;
        }
        break;
    case 10:
        if (idx >= 0 && idx < 10) {
            p = &self->unk100c[idx];
        } else {
            p = 0;
        }
        if (p != 0) {
            r = *p;
        }
        break;
    case 11:
        if (idx >= 0 && idx < 10) {
            p = &self->unk1016[idx];
        } else {
            p = 0;
        }
        if (p != 0) {
            r = *p;
        }
        break;
    case 12:
        r = self->unk1024;
        break;
    case 13:
        if (idx >= 0 && idx < 12) {
            p = &self->cells[idx].kind;
        } else {
            p = 0;
        }
        if (p != 0) {
            r = *p;
        }
        break;
    case 15:
        if (idx >= 0 && idx < 40) {
            p = &self->kind15[idx].value;
        } else {
            p = 0;
        }
        if (p != 0) {
            r = *p;
        }
        break;
    }
    return r;
}
