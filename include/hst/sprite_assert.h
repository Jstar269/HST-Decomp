#ifndef HST_SPRITE_ASSERT_H
#define HST_SPRITE_ASSERT_H
/* sprite.h, lines 1014 and 1019 (const): the Sharing module checks each sprite index; the class needs a member `count`. */
extern "C" {
extern const char DAT_002d0090[], DAT_002d005c[], DAT_002d0050[]; /* the same texts, used by the const accessor */
extern const char DAT_002d1384[], DAT_002d1350[], DAT_002d1344[]; /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
void FUN_00110f4c(const char *, ...);
}
#define HST_ASSERT(format, text, file, cond, line) \
    do { if (!(cond)) { FUN_00110f4c(format, text, file, line); for (;;) {} } } while (0)
#define CHECK_SPRITE HST_ASSERT(DAT_002d1384, DAT_002d1350, DAT_002d1344, sprite_index >= 0 && sprite_index < count, 1014)
#define CHECK_SPRITE_CONST HST_ASSERT(DAT_002d0090, DAT_002d005c, DAT_002d0050, sprite_index >= 0 && sprite_index < count, 1019)

#endif
