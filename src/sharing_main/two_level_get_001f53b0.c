/* HSTMATCH module=hstp_trans_main.prx start=0x001f53b0 end=0x001f53dc symbol=FUN_001f53b0 lang=c99 */
/* Clone of src/eboot/two_level_get_001e7198.c (hstclone.py tag c064507): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): follow the result part and value pointers with a shared missing-value return; exact match verified; names and types await human review. */
#include "hst/result_scene.h"

typedef struct ResultValue {
    char pad00[0x6c];
    int unk6c;
} ResultValue;

struct ResultPart {
    char pad00[0x16c];
    ResultValue *value;
};

int FUN_001f53b0(ResultScene *self)
{
    struct ResultPart *part = self->part1d64;
    ResultValue *value;
    if (part != 0 && (value = part->value) != 0)
        return value->unk6c;
    return -1;
}
