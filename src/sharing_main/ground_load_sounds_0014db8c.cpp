/* HSTMATCH module=hstp_trans_main.prx start=0x0014db8c end=0x0014dfbc symbol=FUN_0014db8c lang=c++ */
/* Reconstruction by an AI agent: port of ground_load_sounds_001424c4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Ground (ClassGround.cpp) sound setup: reads the sound effects of the stage from a CSV file into a vector sorted by
   request number, then the positions that play them from a data file. */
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
extern const char DAT_00382e00[];   /* "(*it).m_ReqNum!=se_data.m_ReqNum" */
extern const char DAT_00382d94[];   /* "," */
void FUN_00003268(String *, const char *);
void FUN_000104e0(void *);
void *FUN_0004cd8c(const char *path, int *size, int align, int flag);
bool FUN_00065ab8(CsvFile *, const char *path, int skip, const char *delimiter);
int FUN_00065fa4(CsvFile *);
int FUN_00066038(CsvFile *, int row, int column);
float FUN_000660f0(CsvFile *, int row, int column);
const char *FUN_000661a8(CsvFile *, int row, int column);
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_0014db60(DAT_00382db8, text, DAT_00382df0, line); for (;;) {} } } while (0)

extern "C" void FUN_0014db8c(Ground *self, const char *effectPath, const char *emitterPath)
{
    self->effects.clear();
    self->emitters.clear();
    CsvFile file;
    if (FUN_00065ab8(&file, effectPath, 1, DAT_00382d94) == 0)
        return;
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
                HST_ASSERT(effect.request != it->request, DAT_00382e00, 525);
                if (it->request < effect.request)
                    at = it;
            }
            self->effects.insert(at + 1, effect);
        }
    }
    int size = 0;
    EmitterFile *data = (EmitterFile *)FUN_0004cd8c(emitterPath, &size, 16, 1);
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
