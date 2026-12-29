/* HSTMATCH module=EBOOT.BIN start=0x00294564 end=0x00294684 symbol=FUN_00294564 lang=c99 */
/* Reconstruction by an AI agent (external matching lane); readability pass; corrected by an AI agent (Claude Code, claude-opus-5-6): the reader is the shared buffer object, the base constructor gets the object, and the job is stored once; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/install_job.h"

extern const char DAT_00309e48[];
extern const char DAT_002cac84[];

enum { READER_BUFFER_SIZE = 0x40000 };

/* Manager object: only the install job pointer is used here. */
typedef struct InstallManager {
    const void *vtable;  /* 0x00 */
    char pad04[0x38];    /* 0x04 */
    InstallJob *job;     /* 0x3c */
} InstallManager;

extern InstallManager *DAT_0034a850;  /* the live manager object */
extern void FUN_0001f06c(InstallManager *self);
extern void *FUN_00000bcc(int size);
extern void FUN_00294684(const char *, ...);
extern BufferObj *FUN_000ff4fc(BufferObj *self, u32 size);
extern void *FUN_00010184(int align, int size);
extern void FUN_000114c0(void *, int, int);

/* Constructor: allocates and initialises the install job and its work buffer. */
InstallManager *FUN_00294564(InstallManager *self)
{
    InstallJob *job;
    BufferObj *reader;

    FUN_0001f06c(self);
    self->vtable = DAT_00309e48;
    self->job = 0;
    DAT_0034a850 = self;
    job = (InstallJob *)FUN_00000bcc(INSTALL_JOB_SIZE);
    if (job != 0) {
        job->state = 0;
        job->unk04 = 0;
        job->unk08 = 0;
        job->unk0c = 0;
        job->unk10 = INSTALL_UNSET;
        job->unk14 = INSTALL_UNSET;
        job->unk18 = 0;
        job->unk1c = 0;
        job->unk20 = 0;
        job->unk21 = 0;
        job->thread = INSTALL_NONE;
        job->timer = 0;
        job->fd = INSTALL_NONE;
        job->async = 0;
        job->unk331 = 1;
        job->unk334 = 0;
        job->unk7738 = 0;
        job->unkeb3c = 0;
        job->unkeb40 = 0;
        FUN_00294684(DAT_002cac84);
        reader = (BufferObj *)FUN_00000bcc(sizeof(BufferObj));
        if (reader != 0) {
            reader = FUN_000ff4fc(reader, READER_BUFFER_SIZE);
        }
        job->unk334 = reader;
        reader->unk10 = 0;
        reader->unkc = 0;
        job->unk04 = FUN_00010184(0x40, INSTALL_WORK_SIZE);
        FUN_000114c0(job->unk04, 0, INSTALL_WORK_SIZE);
    }
    self->job = job;
    return self;
}
