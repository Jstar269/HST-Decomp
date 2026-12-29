#ifndef HST_EH_RUNTIME_H
#define HST_EH_RUNTIME_H

/* The exception runtime of the game's compiler: the records its functions at 0xc7c to 0x29e8 pass to each other.
   The layouts are read from those functions; the names describe what the code does with each word. */

/* A handler the runtime calls through a variable (probably what std::set_terminate and std::set_unexpected set). */
typedef void (*ExceptionHandler)();

/* Where one function's exception data lies, as 0x00002408 finds it. */
typedef struct ActionInfo {       /* 24 bytes */
    unsigned int start;           /* 0x00 start of the function */
    char *frame;                  /* 0x04 its frame record */
    unsigned char *action;        /* 0x08 current action, 0 when there is none */
    unsigned int table_begin;     /* 0x0c the table of ExceptionEntry records */
    unsigned int table_end;       /* 0x10 */
    float unk14;                  /* 0x14 copied as a float, not read by the functions here */
} ActionInfo;

/* One entry of the table, sorted by start. */
typedef struct ExceptionEntry {   /* 12 bytes */
    unsigned int start;           /* 0x0 */
    unsigned int size;            /* 0x4 bit 0: the frame record is stored in the entry itself */
    unsigned int frame;           /* 0x8 the frame record, or its address */
} ExceptionEntry;

/* What a catch block keeps in its frame about the exception it handles. */
typedef struct CatchRecord {
    char *object;                 /* 0x0 */
    char *type;                   /* 0x4 */
    void *dtor;                   /* 0x8 */
} CatchRecord;

/* The registers a frame record says how to restore. */
typedef struct SavedRegs {        /* 280 bytes */
    int gpr[32];                  /* 0x00 */
    int frame_size;               /* 0x80 */
    int save_offset;              /* 0x84 */
    unsigned int gpr_count;       /* 0x88 */
    int unk8c;                    /* 0x8c */
    int has_fp;                   /* 0x90 */
    unsigned int fpr_count;       /* 0x94 */
    int fpr[32];                  /* 0x98 */
} SavedRegs;

/* The state of a throw while the stack is unwound. */
typedef struct ThrowContext {     /* 312 bytes */
    char *type;                   /* 0x00 */
    char *object;                 /* 0x04 */
    void *dtor;                   /* 0x08 */
    CatchRecord *caught;          /* 0x0c the caught exception that is thrown again */
    unsigned int pc;              /* 0x10 */
    char *sp;                     /* 0x14 */
    char *fp;                     /* 0x18 the frame base that record offsets count from */
    int unk1c;                    /* 0x1c */
    SavedRegs regs;               /* 0x20 */
} ThrowContext;

/* What 0x00002110 steps from one action to the next. */
typedef struct ActionIterator {   /* 336 bytes */
    ActionInfo info;              /* 0x00 */
    ThrowContext context;         /* 0x18 */
} ActionIterator;

/* What the catch block of a function keeps when an exception broke the function's specification. */
typedef struct UnexpectedRecord { /* 24 bytes */
    CatchRecord caught;           /* 0x00 */
    int unk0c[2];
    unsigned char *action;        /* 0x14 the specification's action */
} UnexpectedRecord;

/* An exception specification, read from its action. */
typedef struct Specification {    /* 16 bytes */
    unsigned int count;           /* 0x0 number of allowed types */
    unsigned int offset;          /* 0x4 of the landing pad in the function */
    unsigned int target;          /* 0x8 frame offset of the UnexpectedRecord */
    unsigned char *types;         /* 0xc addresses of the types' names, not aligned */
} Specification;

#ifdef __cplusplus
extern "C" int FUN_00000c7c(const char *thrown, const char *caught, int *offset);  /* may the type be caught as the other */

/* An address that is stored without alignment. */
static inline unsigned ReadAddress(const unsigned char *p)
{
    return p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
}

static inline bool IsOtherType(const char *type, const char *const *caught, int *offset)
{
    return !(FUN_00000c7c(type, *caught, offset) != 0);
}

/* Whether the specification allows the thrown type. */
static inline bool IsAllowed(const Specification *spec, const char *type)
{
    unsigned char *p = spec->types;
    for (unsigned i = 0; i < spec->count; i++) {
        const char *allowed = (const char *)ReadAddress(p);
        int offset;
        if (!IsOtherType(type, &allowed, &offset))
            return true;
        p += 4;
    }
    return false;
}
#endif

#endif
