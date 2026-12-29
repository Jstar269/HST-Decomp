/* HSTMATCH module=EBOOT.BIN start=0x00204c88 end=0x00204f18 symbol=FUN_00204c88 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared model type and prototypes in place of casts to int; the last parameter is a flag (_Bool); exact match verified; names and types await human review. */
#include "hst/char_model.h"
#include "hst/chrsel_unit.h"

/* Attribute value meaning "leave this one alone". */
#define ATTR_UNSET 0x7fffffff

extern char DAT_0030ebf4[];
extern const char DAT_002ef624[];
extern const char DAT_002ef640[];
extern const char DAT_002ef644[];
extern const int DAT_002c9398[]; /* kind of each attribute slot */
extern const char *const DAT_002ef520[]; /* name of each attribute slot, used in the load message */
extern void FUN_00092c38(CharModel *model, int slot);
extern int FUN_00092720(CharModel *model, int slot, int id, int, int);
extern void FUN_0001ca58(void *, const char *format, ...);
extern unsigned char FUN_00092790(CharModel *model, int slot, int id, int, unsigned char);
extern void FUN_0001cb88(void *);
extern void FUN_00092d10(CharModel *model, int bodyType);
extern void FUN_000931ec(CharModel *model, int, void *, unsigned char);

static inline int Kind(const int *kinds, int i)
{
    if (i >= 0 && i < CHRSEL_ATTR_COUNT) return kinds[i];
    return 0;
}

/* Applies the six attribute ids of a unit to its model: loads each changed attribute, reports the results of
   kinds 0, 2 and 5 through the out bytes, then sets the model's flag bytes. */
void FUN_00204c88(CharModel *model, unsigned char *out_kind0, unsigned char *out_kind2, unsigned char *out_kind5,
                  int *attrs, unsigned char byte_a, unsigned char byte_b, unsigned char byte_c,
                  int arg_a, int body_type, _Bool arg_c)
{
    *out_kind0 = 0;
    *out_kind2 = 0;
    *out_kind5 = 0;
    for (int i = 0; i < CHRSEL_ATTR_COUNT; i++) {
        int kind = Kind(DAT_002c9398, i);
        int value = attrs[i];
        if (value == ATTR_UNSET) {
            continue;
        }
        if (value >= 0) {
            if (kind == 5) {
                value = value / 10;
            }
            if ((unsigned int)(kind - 3) < 2 && value == 0) {
                FUN_00092c38(model, kind);
            }
            if (FUN_00092720(model, kind, value, arg_a, 0) == 0) {
                FUN_0001ca58(DAT_0030ebf4, DAT_002ef624, DAT_002ef520[i], DAT_002ef520[i], value, DAT_002ef640);
                unsigned char result = FUN_00092790(model, kind, value, arg_a, arg_c);
                if (kind == 2) {
                    *out_kind2 = result;
                } else if (kind == 0) {
                    *out_kind0 = result;
                } else if (kind == 5) {
                    *out_kind5 = result;
                }
                FUN_0001cb88(DAT_0030ebf4);
            }
        } else {
            FUN_00092c38(model, kind);
        }
        if (kind == 2 && body_type != model->body_type) {
            FUN_0001ca58(DAT_0030ebf4, DAT_002ef644, body_type);
            FUN_00092d10(model, body_type);
            FUN_0001cb88(DAT_0030ebf4);
        }
    }
    char pair[2] = {0};
    pair[0] = byte_a;
    pair[1] = byte_b;
    FUN_000931ec(model, 1, pair, byte_c);
}
