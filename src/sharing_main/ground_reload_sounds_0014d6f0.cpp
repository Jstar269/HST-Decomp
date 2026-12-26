/* HSTMATCH module=hstp_trans_main.prx start=0x0014d6f0 end=0x0014db60 symbol=FUN_0014d6f0 lang=c++ */
/* Reconstruction by an AI agent: port of ground_reload_sounds_001420a4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Ground (ClassGround.cpp) sound setup of the current stage and course: reads the sound effects from the course's CSV
   file into a vector sorted by request number, then the positions that play them from the stage's data file. */
#pragma inline_depth(8)

#define HST_SHARING_MAIN
#include "hst/ground_sound.h"

struct EmitterFile {
    int count;
    EmitterRecord records[1]; /* count entries */
};

extern "C" {
void FUN_0014db60(const char *format, ...);
extern const char DAT_00382db8[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00382df0[];   /* source file name */
extern const char DAT_00382de4[];   /* "readflag" */
extern const char DAT_00382e00[];   /* "(*it).m_ReqNum!=se_data.m_ReqNum" */
extern const char DAT_00382d94[];   /* "," */
extern const char DAT_00382d9c[];   /* "%s%s/setting/c%02d_se.csv" */
extern const char DAT_00382e24[];   /* "%s%s/sedata.dat" */
void FUN_00003268(String *, const char *);
void FUN_000104e0(void *);
void *FUN_0004cd8c(const char *path, int *size, int align, int flag);
int FUN_000143b0(char *out, const char *format, ...);
bool FUN_00065ab8(CsvFile *, const char *path, int skip, const char *delimiter);
int FUN_00065fa4(CsvFile *);
int FUN_00066038(CsvFile *, int row, int column);
float FUN_000660f0(CsvFile *, int row, int column);
const char *FUN_000661a8(CsvFile *, int row, int column);
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_0014db60(DAT_00382db8, text, DAT_00382df0, line); for (;;) {} } } while (0)

extern "C" void FUN_0014d6f0(Ground *self)
{
    self->effects.clear();
    self->emitters.clear();
    char path[256];
    FUN_000143b0(path, DAT_00382d9c, self->base, self->dir, self->course);
    CsvFile file;
    bool readflag = FUN_00065ab8(&file, path, 1, DAT_00382d94);
    HST_ASSERT(readflag, DAT_00382de4, 427);
    for (int row = 0; row < FUN_00065fa4(&file); row++) {
        SoundEffect effect;
        FUN_00003268(&effect.name, FUN_000661a8(&file, row, 0));
        effect.delayMin = FUN_00066038(&file, row, 1);
        effect.delayMax = FUN_00066038(&file, row, 2);
        effect.repeats = FUN_00066038(&file, row, 3);
        effect.continuous = FUN_00066038(&file, row, 4) != 0;
        effect.unk20 = FUN_000660f0(&file, row, 5);
        effect.unk24 = FUN_000660f0(&file, row, 6);
        effect.request = FUN_00066038(&file, row, 7);
        if (self->effects.empty()) {
            self->effects.push_back(effect);
        } else {
            Iter<SoundEffect> it = self->effects.begin();
            Iter<SoundEffect> at;
            for (; it != self->effects.end(); ++it) {
                HST_ASSERT(effect.request != it->request, DAT_00382e00, 448);
                if (it->request < effect.request)
                    at = it;
            }
            self->effects.insert(at + 1, effect);
        }
    }
    FUN_000143b0(path, DAT_00382e24, self->base, self->dir);
    int size = 0;
    EmitterFile *data = (EmitterFile *)FUN_0004cd8c(path, &size, 16, 1);
    if (data != 0) {
        int count = data->count;
        const EmitterRecord *record = data->records;
        for (int i = 0; i < count; i++) {
            Emitter emitter;
            emitter.effect = record->effect;
            emitter.pos.x = record->x;
            emitter.pos.y = record->y;
            emitter.pos.z = record->z;
            emitter.pos.w = 1.0f;
            emitter.radius = record->radius;
            emitter.waiting = true;
            emitter.timer = 0;
            emitter.playCount = 0;
            record++;
            self->emitters.push_back(emitter);
        }
        FUN_000104e0(data);
    }
}
