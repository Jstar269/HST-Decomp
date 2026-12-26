/* HSTMATCH module=hstp_trans_main.prx start=0x00001960 end=0x00002110 symbol=FUN_00001960 lang=c++ rodata=0x002c8f0c */
/* Clone of src/eboot/exception_unwind_00001960.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (Claude Code, claude-opus-5-6); exact match verified; names and types await human review. */
/* Exception runtime: runs the actions of each frame (destructors, deletes) while the stack is unwound, until it reaches the action `stop`, the
   catch block or exception specification that handles the throw. */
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
#define ACTION_POINTER_IN_REGISTER 0x20
#define ACTION_CONDITION_IN_REGISTER 0x40
#define ACTION_LAST 0x80

#define DESTROY_COMPLETE (-1) /* the second argument of a destructor: the whole object, */
#define DESTROY_BASE 0        /* or only its part as a base */

typedef void (*Destructor)(void *object, int mode);
typedef void (*Deleter)(void *object);

extern "C" {
unsigned char *FUN_000010dc(unsigned char *p, unsigned *out);         /* unsigned number of 1 to 4 bytes */
unsigned char *FUN_00001040(unsigned char *p, unsigned *out);         /* the other kind of number, the same length */
unsigned int FUN_00002870(ThrowContext *context, ActionInfo *info);   /* unwind one frame */
void FUN_00002408(unsigned int address, ActionInfo *info);            /* find the actions of an address */
void FUN_00000ec0();                                                  /* terminate */
void FUN_000027d4(ThrowContext *context, ActionInfo *info);           /* set up the frame registers */
}

/* An address that is stored without alignment. */
static inline unsigned ReadAddress(const unsigned char *p)
{
    return p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
}

extern "C" void FUN_00001960(ThrowContext *context, ActionInfo *info, unsigned char *stop)
{
    int in_register;
    for (;;) {
        if (info->action == 0) {
            FUN_00002408(FUN_00002870(context, info), info);
            if (info->frame == 0)
                FUN_00000ec0();
            FUN_000027d4(context, info);
            if (info->action == 0)
                continue;
        }
        unsigned char action = *info->action;
        switch (action & ACTION_KIND) {
        case ACTION_BRANCH: {
            unsigned distance;
            FUN_000010dc(info->action + 1, &distance);
            info->action += distance;
            break;
        }
        case ACTION_DESTROY_LOCAL: {
            unsigned local;
            unsigned char *p = FUN_000010dc(info->action + 1, &local);
            Destructor destroy = (Destructor)ReadAddress(p);
            destroy(context->fp + local, DESTROY_COMPLETE);
            info->action = p + 4;
            break;
        }
        case ACTION_DESTROY_LOCAL_COND: {
            unsigned cond, local;
            in_register = (action & ACTION_CONDITION_IN_REGISTER);
            unsigned char *p = FUN_000010dc(info->action + 1, &cond);
            p = FUN_000010dc(p, &local);
            Destructor destroy = (Destructor)ReadAddress(p);
            unsigned char *next = p + 4;
            char alive = in_register ? *(char *)&context->regs.gpr[cond] : *(char *)(context->fp + cond);
            if (alive)
                destroy(context->fp + local, DESTROY_COMPLETE);
            info->action = next;
            break;
        }
        case ACTION_DESTROY_LOCAL_POINTER: {
            unsigned pointer;
            in_register = (action & ACTION_POINTER_IN_REGISTER);
            unsigned char *p = FUN_000010dc(info->action + 1, &pointer);
            Destructor destroy = (Destructor)ReadAddress(p);
            unsigned char *next = p + 4;
            char *object = in_register ? (char *)context->regs.gpr[pointer] : *(char **)(context->fp + pointer);
            destroy(object, DESTROY_COMPLETE);
            info->action = next;
            break;
        }
        case ACTION_DESTROY_LOCAL_ARRAY: {
            unsigned local, count, size;
            unsigned char *p = FUN_000010dc(info->action + 1, &local);
            p = FUN_00001040(p, &count);
            p = FUN_00001040(p, &size);
            Destructor destroy = (Destructor)ReadAddress(p);
            unsigned char *next = p + 4;
            unsigned n = count;
            char *element = context->fp + local + n * size;
            while (n) {
                element -= size;
                destroy(element, DESTROY_COMPLETE);
                n--;
            }
            info->action = next;
            break;
        }
        case ACTION_DESTROY_BASE: {
            unsigned pointer, offset;
            in_register = (action & ACTION_POINTER_IN_REGISTER);
            unsigned char *p = FUN_000010dc(info->action + 1, &pointer);
            p = FUN_000010dc(p, &offset);
            Destructor destroy = (Destructor)ReadAddress(p);
            unsigned char *next = p + 4;
            char *object = in_register ? (char *)context->regs.gpr[pointer] : *(char **)(context->fp + pointer);
            destroy(object + offset, DESTROY_BASE);
            info->action = next;
            break;
        }
        case ACTION_DESTROY_MEMBER: {
            unsigned pointer, offset;
            in_register = (action & ACTION_POINTER_IN_REGISTER);
            unsigned char *p = FUN_000010dc(info->action + 1, &pointer);
            p = FUN_000010dc(p, &offset);
            Destructor destroy = (Destructor)ReadAddress(p);
            unsigned char *next = p + 4;
            char *object = in_register ? (char *)context->regs.gpr[pointer] : *(char **)(context->fp + pointer);
            destroy(object + offset, DESTROY_COMPLETE);
            info->action = next;
            break;
        }
        case ACTION_DESTROY_MEMBER_COND: {
            unsigned cond, pointer, offset;
            in_register = (action & ACTION_POINTER_IN_REGISTER);
            unsigned char *p = FUN_000010dc(info->action + 1, &cond);
            p = FUN_000010dc(p, &pointer);
            p = FUN_000010dc(p, &offset);
            Destructor destroy = (Destructor)ReadAddress(p);
            unsigned char *next = p + 4;
            char alive = (action & ACTION_CONDITION_IN_REGISTER) ? *(char *)&context->regs.gpr[cond] : *(char *)(context->fp + cond);
            if (alive) {
                char *object = in_register ? (char *)context->regs.gpr[pointer] : *(char **)(context->fp + pointer);
                destroy(object + offset, DESTROY_COMPLETE);
            }
            info->action = next;
            break;
        }
        case ACTION_DESTROY_MEMBER_ARRAY: {
            unsigned pointer, offset, count, size;
            in_register = (action & ACTION_POINTER_IN_REGISTER);
            unsigned char *p = FUN_000010dc(info->action + 1, &pointer);
            p = FUN_000010dc(p, &offset);
            p = FUN_00001040(p, &count);
            p = FUN_00001040(p, &size);
            Destructor destroy = (Destructor)ReadAddress(p);
            unsigned char *next = p + 4;
            unsigned n;
            char *element;
            if (in_register)
                element = (char *)context->regs.gpr[pointer] + offset;
            else
                element = *(char **)(context->fp + pointer) + offset;
            n = count;
            element += n * size;
            while (n) {
                element -= size;
                destroy(element, DESTROY_COMPLETE);
                n--;
            }
            info->action = next;
            break;
        }
        case ACTION_DELETE_POINTER: {
            unsigned pointer;
            in_register = (action & ACTION_POINTER_IN_REGISTER);
            unsigned char *p = FUN_000010dc(info->action + 1, &pointer);
            Deleter release = (Deleter)ReadAddress(p);
            unsigned char *next = p + 4;
            char *object = in_register ? (char *)context->regs.gpr[pointer] : *(char **)(context->fp + pointer);
            release(object);
            info->action = next;
            break;
        }
        case ACTION_DELETE_POINTER_COND: {
            unsigned cond, pointer;
            in_register = (action & ACTION_POINTER_IN_REGISTER);
            unsigned char *p = FUN_000010dc(info->action + 1, &cond);
            p = FUN_000010dc(p, &pointer);
            Deleter release = (Deleter)ReadAddress(p);
            unsigned char *next = p + 4;
            char alive = (action & ACTION_CONDITION_IN_REGISTER) ? *(char *)&context->regs.gpr[cond] : *(char *)(context->fp + cond);
            if (alive) {
                char *object = in_register ? (char *)context->regs.gpr[pointer] : *(char **)(context->fp + pointer);
                release(object);
            }
            info->action = next;
            break;
        }
        case ACTION_CATCH_BLOCK: {
            if (stop == info->action)
                return;
            struct Catch { unsigned target, offset; char *type; } c;
            unsigned char *p = FUN_00001040(info->action + 5, &c.offset);
            info->action = FUN_000010dc(p, &c.target);
            break;
        }
        case ACTION_ACTIVE_CATCH_BLOCK: {
            unsigned local;
            unsigned char *p = FUN_000010dc(info->action + 1, &local);
            CatchRecord *record = (CatchRecord *)(context->fp + local);
            if (record->dtor) {
                if (context->object == record->object)
                    context->dtor = record->dtor;
                else
                    ((Destructor)record->dtor)(record->object, DESTROY_COMPLETE);
            }
            info->action = p;
            break;
        }
        case ACTION_SPECIFICATION: {
            if (stop == info->action)
                return;
            unsigned count, offset, target;
            unsigned char *p = FUN_00001040(info->action + 1, &count);
            p = FUN_00001040(p, &offset);
            p = FUN_000010dc(p, &target);
            info->action = p + count * 4;
            break;
        }
        default:
            FUN_00000ec0();
            break;
        }
        if (action & ACTION_LAST)
            info->action = 0;
    }
}
