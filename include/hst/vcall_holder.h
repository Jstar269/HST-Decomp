/* Holder pairing a virtual target pointer with an integer state field. */
#ifndef HST_VCALL_HOLDER_H
#define HST_VCALL_HOLDER_H

struct VCallTarget {
  virtual void m0();
  virtual void m1();
  virtual void m2();
  virtual void m3();
};

struct VCallHolder {
  VCallTarget *target; /* 0x0 */
  int state;           /* 0x4 */
};

#endif
