#ifndef HST_MENU_PAGE_H
#define HST_MENU_PAGE_H
/* Base of the menu pages; the Sharing module has it at another address. */
#ifndef MENU_PAGE
#define MENU_PAGE B_00102e38
#endif
struct MENU_PAGE {
  MENU_PAGE();
  virtual ~MENU_PAGE();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void Reset();
  char pad4[0x54 - 4];
};

#endif
