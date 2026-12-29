/* HSTMATCH module=EBOOT.BIN start=0x001e7198 end=0x001e71c4 symbol=FUN_001e7198 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): follow the result part and value pointers with a shared missing-value return; exact match verified; names and types await human review. */
#include "hst/result_scene.h"

typedef struct ResultValue {
    char pad00[0x6c];
    int unk6c;
} ResultValue;

struct ResultPart {
    char pad00[0x16c];
    ResultValue *value;
};

int FUN_001e7198(ResultScene *self)
{
    struct ResultPart *part = self->part1d64;
    ResultValue *value;
    if (part != 0 && (value = part->value) != 0)
        return value->unk6c;
    return -1;
}
