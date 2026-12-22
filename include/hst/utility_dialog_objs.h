/* Dialog objects that wrap the utility parameter blocks: the game-data install block and the net-configuration pair. */
#ifndef HST_UTILITY_DIALOG_OBJS_H
#define HST_UTILITY_DIALOG_OBJS_H

#include "hst/utility_params.h"

/* Game-data install block (size 0x590). */
typedef struct GamedataInstallParams {
  UtilityDialogCommon base; /* 0x000 */
  int unk30;                /* 0x030 */
  char text34[0x10];        /* 0x034 */
  char text44[0x14];        /* 0x044 */
  char text58[0x80];        /* 0x058 */
  char textd8[0x80];        /* 0x0d8 */
  char text158[0x400];      /* 0x158 */
  unsigned char unk558;     /* 0x558 */
  char pad559[0x590 - 0x559];
} GamedataInstallParams;    /* size 0x590 */

/* Net-configuration block together with its ad-hoc parameter. */
typedef struct NetconfObj {
  NetconfAdhocParam adhoc;
  NetconfParams cfg;
} NetconfObj;

#endif
