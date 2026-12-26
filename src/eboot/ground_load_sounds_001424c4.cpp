/* HSTMATCH module=EBOOT.BIN start=0x001424c4 end=0x001428d4 symbol=FUN_001424c4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Ground (ClassGround.cpp) sound setup: reads the sound effects of the stage from a CSV file into a vector sorted by
   request number, then the positions that play them from a data file. */
#pragma inline_depth(8)

#include "hst/ground_sound.h"

struct EmitterFile {
    int count;
    EmitterRecord records[1]; /* count entries */
};

extern "C" {
extern const char DAT_002dbb34[];   /* "," */
void FUN_00003268(String *, const char *);
void FUN_000104e0(void *);
void *FUN_0004cad0(const char *path, int *size, int align, int flag);
bool FUN_00064bf4(CsvFile *, const char *path, int skip, const char *delimiter);
int FUN_000650e0(CsvFile *);
int FUN_00065104(CsvFile *, int row, int column);
float FUN_00065140(CsvFile *, int row, int column);
const char *FUN_0006517c(CsvFile *, int row, int column);
}

extern "C" void FUN_001424c4(Ground *self, const char *effectPath, const char *emitterPath)
{
    self->effects.clear();
    self->emitters.clear();
    CsvFile file;
    if (FUN_00064bf4(&file, effectPath, 1, DAT_002dbb34) == 0)
        return;
    for (int row = 0; row < FUN_000650e0(&file); row++) {
        SoundEffect effect;
        FUN_00003268(&effect.name, FUN_0006517c(&file, row, 0));
        effect.delayMin = FUN_00065104(&file, row, 1);
        effect.delayMax = FUN_00065104(&file, row, 2);
        effect.repeats = FUN_00065104(&file, row, 3);
        effect.continuous = FUN_00065104(&file, row, 4) != 0;
        effect.unk20 = FUN_00065140(&file, row, 5);
        effect.unk24 = FUN_00065140(&file, row, 6);
        effect.request = FUN_00065104(&file, row, 7);
        if (self->effects.empty()) {
            self->effects.push_back(effect);
        } else {
            Iter<SoundEffect> it = self->effects.begin();
            Iter<SoundEffect> at;
            if (it != self->effects.end()) {
                for (; it != self->effects.end(); ++it) {
                    if (it->request < effect.request)
                        at = it;
                }
            }
            self->effects.insert(at + 1, effect);
        }
    }
    int size = 0;
    EmitterFile *data = (EmitterFile *)FUN_0004cad0(emitterPath, &size, 16, 1);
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
