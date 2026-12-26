/* HSTMATCH module=hstp_trans_main.prx start=0x00002110 end=0x00002408 symbol=FUN_00002110 lang=c++ rodata=0x002c8f4c */
/* Clone of src/eboot/exception_next_action_00002110.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6); exact match verified; names and types await human review. MATCH-PENDING matching idiom: steer=pragma:opt_loop_invariants (loop-invariant motion off), as the retail loop reads the action again each time. */
/* Exception runtime: step the iterator over the current action to the next one, leaving the frame when its list of
   actions ends; branch actions are followed at once. */
#include "hst/eh_runtime.h"

enum ActionKind {
    ACTION_BRANCH = 1,
    ACTION_DESTROY_LOCAL,
    ACTION_DESTROY_LOCAL_COND,
    ACTION_DESTROY_LOCAL_POINTER,
    ACTION_DESTROY_LOCAL_ARRAY,
    ACTION_DESTROY_BASE,
    ACTION_DESTROY_MEMBER,
    ACTION_DESTROY_MEMBER_COND,
    ACTION_DESTROY_MEMBER_ARRAY,
    ACTION_DELETE_POINTER,
    ACTION_DELETE_POINTER_COND,
    ACTION_CATCH_BLOCK,
    ACTION_ACTIVE_CATCH_BLOCK,
    ACTION_SPECIFICATION = 15,
};

#define ACTION_KIND 0x1f
#define ACTION_LAST 0x80

extern "C" {
unsigned char *FUN_000010dc(unsigned char *p, unsigned *out);                       /* unsigned number of 1 to 4 bytes */
unsigned char *FUN_00001040(unsigned char *p, unsigned *out);                       /* the other kind of number, the same length */
unsigned int FUN_00002870(ThrowContext *context, ActionInfo *info);   /* unwind one frame */
void FUN_00002408(unsigned int address, ActionInfo *info);        /* find the actions of an address */
void FUN_00000ec0();                                              /* terminate */
void FUN_000027d4(ThrowContext *context, ActionInfo *info);       /* set up the frame registers */
}

static inline bool HasAction(const unsigned char *p) { return p != 0; }

#pragma push
#pragma opt_loop_invariants off
extern "C" unsigned char FUN_00002110(ActionIterator *it)
{
    ThrowContext *context = &it->context;
    for (;;) {
        unsigned char *action = it->info.action;
        const bool none = !HasAction(action);
        if (none || (*action & ACTION_LAST)) {
            FUN_00002408(FUN_00002870(context, &it->info), &it->info);
            if (it->info.frame == 0)
                FUN_00000ec0();
            FUN_000027d4(context, &it->info);
            if (it->info.action == 0)
                continue;
        } else {
            switch (*action & ACTION_KIND) {
            case ACTION_DESTROY_LOCAL: {
                unsigned a;
                unsigned char *p = FUN_000010dc(action + 1, &a);
                it->info.action = p + 4;
                break;
            }
            case ACTION_DESTROY_LOCAL_COND: {
                unsigned a, b;
                unsigned char *p = FUN_000010dc(action + 1, &a);
                p = FUN_000010dc(p, &b);
                it->info.action = p + 4;
                break;
            }
            case ACTION_DESTROY_LOCAL_POINTER: {
                unsigned a;
                unsigned char *p = FUN_000010dc(action + 1, &a);
                it->info.action = p + 4;
                break;
            }
            case ACTION_DESTROY_LOCAL_ARRAY: {
                unsigned a, b, c;
                unsigned char *p = FUN_000010dc(action + 1, &a);
                p = FUN_00001040(p, &b);
                p = FUN_00001040(p, &c);
                it->info.action = p + 4;
                break;
            }
            case ACTION_DESTROY_BASE: {
                unsigned a, b;
                unsigned char *p = FUN_000010dc(action + 1, &a);
                p = FUN_000010dc(p, &b);
                it->info.action = p + 4;
                break;
            }
            case ACTION_DESTROY_MEMBER: {
                unsigned a, b;
                unsigned char *p = FUN_000010dc(action + 1, &a);
                p = FUN_000010dc(p, &b);
                it->info.action = p + 4;
                break;
            }
            case ACTION_DESTROY_MEMBER_COND: {
                unsigned a, b, c;
                unsigned char *p = FUN_000010dc(action + 1, &a);
                p = FUN_000010dc(p, &b);
                p = FUN_000010dc(p, &c);
                it->info.action = p + 4;
                break;
            }
            case ACTION_DESTROY_MEMBER_ARRAY: {
                unsigned a, b, c, d;
                unsigned char *p = FUN_000010dc(action + 1, &a);
                p = FUN_000010dc(p, &b);
                p = FUN_00001040(p, &c);
                p = FUN_00001040(p, &d);
                it->info.action = p + 4;
                break;
            }
            case ACTION_DELETE_POINTER: {
                unsigned a;
                unsigned char *p = FUN_000010dc(action + 1, &a);
                it->info.action = p + 4;
                break;
            }
            case ACTION_DELETE_POINTER_COND: {
                unsigned a, b;
                unsigned char *p = FUN_000010dc(action + 1, &a);
                p = FUN_000010dc(p, &b);
                it->info.action = p + 4;
                break;
            }
            case ACTION_CATCH_BLOCK: {
                struct Catch { unsigned target, offset; char *type; } c;
                unsigned char *p = FUN_00001040(action + 5, &c.offset);
                p = FUN_000010dc(p, &c.target);
                it->info.action = p;
                break;
            }
            case ACTION_ACTIVE_CATCH_BLOCK: {
                unsigned a;
                unsigned char *p = FUN_000010dc(action + 1, &a);
                it->info.action = p;
                break;
            }
            case ACTION_SPECIFICATION: {
                unsigned count, offset, target;
                unsigned char *p = FUN_00001040(action + 1, &count);
                p = FUN_00001040(p, &offset);
                p = FUN_000010dc(p, &target);
                it->info.action = p + count * 4;
                break;
            }
            default:
                FUN_00000ec0();
                break;
            }
        }
        unsigned char kind = *it->info.action & ACTION_KIND;
        while (kind == ACTION_BRANCH) {
            unsigned distance;
            FUN_000010dc(it->info.action + 1, &distance);
            kind = *(it->info.action += distance) & ACTION_KIND;
        }
        return kind;
    }
}
#pragma pop
