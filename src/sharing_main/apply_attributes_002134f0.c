/* HSTMATCH module=hstp_trans_main.prx start=0x002134f0 end=0x00213780 symbol=FUN_002134f0 lang=c99 */
/* Clone of src/eboot/apply_attributes_00204c88.c (hstclone.py tag c072907): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared model type and prototypes in place of casts to int; the last parameter is a flag (_Bool); exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/char_model.h"
#include "hst/chrsel_unit.h"

/* Attribute value meaning "leave this one alone". */
#define ATTR_UNSET 0x7fffffff

extern char DAT_003b7ebc[];
extern const char DAT_00397718[];
extern const char DAT_00397734[];
extern const char DAT_00397738[];
extern const int DAT_002d9830[]; /* kind of each attribute slot */
extern const char *const DAT_00397614[]; /* name of each attribute slot, used in the load message */
extern void FUN_00094a98(CharModel *model, int slot);
extern int FUN_000943b8(CharModel *model, int slot, int id, int, int);
extern void FUN_0001c5f4(void *, const char *format, ...);
extern unsigned char FUN_000944c0(CharModel *model, int slot, int id, int, unsigned char);
extern void FUN_0001c73c(void *);
extern void FUN_00094ba4(CharModel *model, int bodyType);
extern void FUN_00095080(CharModel *model, int, void *, unsigned char);

static inline int Kind(const int *kinds, int i)
{
    if (i >= 0 && i < CHRSEL_ATTR_COUNT) return kinds[i];
    return 0;
}

/* Applies the six attribute ids of a unit to its model: loads each changed attribute, reports the results of
   kinds 0, 2 and 5 through the out bytes, then sets the model's flag bytes. */
void FUN_002134f0(CharModel *model, unsigned char *out_kind0, unsigned char *out_kind2, unsigned char *out_kind5,
                  int *attrs, unsigned char byte_a, unsigned char byte_b, unsigned char byte_c,
                  int arg_a, int body_type, _Bool arg_c)
{
    *out_kind0 = 0;
    *out_kind2 = 0;
    *out_kind5 = 0;
    for (int i = 0; i < CHRSEL_ATTR_COUNT; i++) {
        int kind = Kind(DAT_002d9830, i);
        int value = attrs[i];
        if (value == ATTR_UNSET) {
            continue;
        }
        if (value >= 0) {
            if (kind == 5) {
                value = value / 10;
            }
            if ((unsigned int)(kind - 3) < 2 && value == 0) {
                FUN_00094a98(model, kind);
            }
            if (FUN_000943b8(model, kind, value, arg_a, 0) == 0) {
                FUN_0001c5f4(DAT_003b7ebc, DAT_00397718, DAT_00397614[i], DAT_00397614[i], value, DAT_00397734);
                unsigned char result = FUN_000944c0(model, kind, value, arg_a, arg_c);
                if (kind == 2) {
                    *out_kind2 = result;
                } else if (kind == 0) {
                    *out_kind0 = result;
                } else if (kind == 5) {
                    *out_kind5 = result;
                }
                FUN_0001c73c(DAT_003b7ebc);
            }
        } else {
            FUN_00094a98(model, kind);
        }
        if (kind == 2 && body_type != model->body_type) {
            FUN_0001c5f4(DAT_003b7ebc, DAT_00397738, body_type);
            FUN_00094ba4(model, body_type);
            FUN_0001c73c(DAT_003b7ebc);
        }
    }
    char pair[2] = {0};
    pair[0] = byte_a;
    pair[1] = byte_b;
    FUN_00095080(model, 1, pair, byte_c);
}
