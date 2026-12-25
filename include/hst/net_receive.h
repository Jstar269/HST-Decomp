/* Save-data receive job of the net install screen: its states, error codes and members (C++). */
#ifndef HST_NET_RECEIVE_H
#define HST_NET_RECEIVE_H

enum RecvState {
  RECV_STATE_CONNECT,      /* waiting for the peer handshake */
  RECV_STATE_AWAIT_ACK,
  RECV_STATE_CHECK_SPACE,  /* compares the needed size with the free space */
  RECV_STATE_AWAIT_START,
  RECV_STATE_TRANSFER,     /* worker thread running */
  RECV_STATE_SETTLE,       /* counts down `wait` */
  RECV_STATE_FINALIZE,
  RECV_STATE_ABORTING,
  RECV_STATE_END           /* terminal: waits for the dialog to close */
};

enum {
  BLOCK_SIZE = 0x8000,            /* save data is counted in whole blocks */
  RESERVE_KB = 0x60,              /* extra space needed on top of the blocks */
  RECV_SIZE_UNKNOWN = 0x7fffffff, /* total size not announced yet */
  RECV_ERR_NO_SPACE = (int)0x8001001c
};

struct RefObj {
  virtual void Release(int);
  virtual void Slot0();
};

struct Listener {
  virtual void V0();
  virtual void V1();
  virtual void V2();
  virtual void V3();
  virtual void V4();
  virtual void V5();
  virtual void V6();
  virtual void V7();
  virtual void V8();
  virtual void V9();
  virtual void V10();
  virtual void Notify();
};

struct MacAddr {
  char addr[6];
  MacAddr() {}
};

struct Recv {
  int state;               /* 0x00 */
  RefObj *obj;             /* 0x04 */
  int unk08, unk0c;
  int got;                 /* 0x10 */
  int total;               /* 0x14 */
  int extra;               /* 0x18 */
  int progress;            /* 0x1c */
  int error;               /* 0x20 */
  unsigned char failed;    /* 0x24 */
  unsigned char finished;  /* 0x25 */
  int thread;              /* 0x28 */
  char message[0x180];     /* 0x2c */
  int wait;                /* 0x1ac */
  Listener *listener;      /* 0x1b0 */
  char pad1b4[0x201c4 - 0x1b4];
  char text[0x400];        /* 0x201c4 */
};

#endif
