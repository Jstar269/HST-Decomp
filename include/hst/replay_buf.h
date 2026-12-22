/* Replay buffer layout shared by Replay.cpp frame accessors. */
#ifndef HST_REPLAY_BUF_H
#define HST_REPLAY_BUF_H

typedef struct ReplayTrackInfo {
  char pad00[0x4c];
  int frame_count;      /* +0x4c -> +0xc0 for track 0 */
  char pad50[0x1c];
  unsigned char flag6c; /* +0x6c -> +0xe0 for track 0 */
  char pad6d[3];
} ReplayTrackInfo; /* 0x70 (112) bytes */

typedef struct ReplayBallFrame {
  char data[48];
} ReplayBallFrame;

typedef struct ReplayPlayerFrame {
  char data[96];
} ReplayPlayerFrame;

typedef struct ReplayState {
  char pad00[0x44];
  int w44;            /* +0x44 */
  int w48;            /* +0x48 */
  unsigned char b4c;  /* +0x4c */
  char pad4d[3];
  int w50;            /* +0x50 */
  unsigned char b54;  /* +0x54 */
  char pad55[3];
  int w58;            /* +0x58 */
  int cur_track;      /* +0x5c */
  int stop_track;     /* +0x60 */
  int w64;            /* +0x64 */
  int track_idx;      /* +0x68 */
  int w6c;            /* +0x6c */
  int frame_idx;      /* +0x70 */
  ReplayTrackInfo tracks[9]; /* +0x74 .. +0x464 */
  char pad464[0x470 - 0x464];
  ReplayPlayerFrame *player_frames[4][9]; /* +0x470 .. +0x500 */
  ReplayBallFrame *ball_frames[9]; /* +0x500 */
} ReplayState;

#endif
