/* Gauge pane of the 0xf1b00 sources: a widget whose mode and colour follow a stepped time value, and a child node faded by a 0..1 level. */
#ifndef HST_GAUGE_PANE_H
#define HST_GAUGE_PANE_H

#include "hst/fade_pane.h"

#ifdef __cplusplus
/* Polymorphic widget; only the setters the gauge sources call are named, by vtable slot. */
struct GaugeWidget {
  virtual void slot0();
  virtual void SetMode(int mode);
  virtual void slot2();
  virtual void slot3();
  virtual void SetColor(unsigned color);
};

struct GaugePane {
  char pad00[0x54];
  FadeNode *child;        /* 0x54 node that receives the fade level (alpha at 0x78) */
  char pad58[0x10];
  GaugeWidget *widget;    /* 0x68 */
  char pad6c[8];
  int counter;            /* 0x74 updates run */
  unsigned char unk78;    /* 0x78 */
  unsigned char unk79;    /* 0x79 selects the fade target: 1.0f when set, else 0.0f */
  char pad7a[2];
  float value;            /* 0x7c 0..1 fade level, eased up, snapped down */
  char pad80[4];
  float limitLow;         /* 0x84 */
  float limitHigh;        /* 0x88 */
  char pad8c[4];
  float target;           /* 0x90 time the gauge steps toward */
  float current;          /* 0x94 stepped time shown by the widget */
};
#endif

#endif
