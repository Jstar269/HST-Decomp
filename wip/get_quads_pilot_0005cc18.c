/* HSTMATCH module=EBOOT.BIN start=0x0005cc18 end=0x0005ccac symbol=FUN_0005cc18 lang=c99 */
void FUN_0005cc18(int param_1, int param_2, float *param_3, int *param_4)
{
  int iVar1;
  float fVar2;

  if (param_3 != 0) {
    int off = param_2 * 0x20;
    iVar1 = off + param_1;
    float f0v;
    float f1v;
    float f2v;
    *param_3 = *(float *)(iVar1 + 0x90);
    param_3[1] = *(float *)(iVar1 + 0x94);
    param_3[2] = *(float *)(iVar1 + 0x98);
    fVar2 = *(float *)(iVar1 + 0x9c);
    param_3[3] = fVar2;
    float n3 = -param_3[3];
    param_3[0] = -param_3[0];
    param_3[2] = -param_3[2];
    param_3[1] = -param_3[1];
    param_3[3] = n3;
  }
  if (param_4 != 0) {
    int off2 = param_2 * 0x20;
    float *src = (float *)(off2 + param_1 + 0xa0);
    float *dst = (float *)param_4;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
  }
}
// NEAR 10 words (earlier lane's source reproduced: hstmatch 37/37 words, 10 differ, first at +0x30; unchanged by this lane).
// Pilot lane pilot-hst8-sonnet (5 compiles) tried typed Vec4 forms: struct assignment + in-place Negate() member (26 differ), field-wise copy + Negate() (27), field-wise copy + `*plane = -*plane` with an inline by-value operator- (28), struct copy + operator- (27): all far worse than the earlier pseudocode-style source, so this file keeps that one.
// Remaining diff (unchanged): retail negates element w into $f3 from the copy's last loaded f0 (neg.s $f3,$f0), then batches loads x,z,y and stores x,y,z,$f3; ours negates sequentially in $f0/$f1.
// near miss from lane pilot-hst8-sonnet (unreviewed)
