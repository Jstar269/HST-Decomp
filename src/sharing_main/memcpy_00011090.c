/* HSTMATCH module=hstp_trans_main.prx start=0x00011090 end=0x0001119c symbol=memcpy lang=c99 cc=gcc171a-O2 */
/* Library source: newlib 1.12.0 libc_machine_mips/memcpy.c function memcpy, preprocessed by an AI agent (comments kept; __mips64, NO_UNALIGNED_LOADSTORE and the size options undefined), built with the GCC profile in the header; exact match verified. */
/* newlib's memcpy.c has no copyright or licence notice of its own. The terms of the release are in its
 * COPYING.NEWLIB, entry (28), Red Hat Incorporated:
 *
 * Unless otherwise stated in each remaining newlib file, the remaining
 * files in the newlib subdirectory default to the following copyright.
 * It should be noted that Red Hat Incorporated now owns copyrights
 * belonging to Cygnus Solutions and Cygnus Support.
 *
 * Copyright (c) 1994, 1997, 2001, 2002, 2003, 2004 Red Hat Incorporated.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 *     Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *
 *     Redistributions in binary form must reproduce the above copyright
 *     notice, this list of conditions and the following disclaimer in the
 *     documentation and/or other materials provided with the distribution.
 *
 *     The name of Red Hat Incorporated may not be used to endorse
 *     or promote products derived from this software without specific
 *     prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED.  IN NO EVENT SHALL RED HAT INCORPORATED BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */
/*
FUNCTION
        <<memcpy>>---copy memory regions, optimized for the mips processors

ANSI_SYNOPSIS
        #include <string.h>
        void* memcpy(void *<[out]>, const void *<[in]>, size_t <[n]>);

TRAD_SYNOPSIS
        void *memcpy(<[out]>, <[in]>, <[n]>
        void *<[out]>;
        void *<[in]>;
        size_t <[n]>;

DESCRIPTION
        This function copies <[n]> bytes from the memory region
        pointed to by <[in]> to the memory region pointed to by
        <[out]>.

        If the regions overlap, the behavior is undefined.

RETURNS
        <<memcpy>> returns a pointer to the first byte of the <[out]>
        region.

PORTABILITY
<<memcpy>> is ANSI C.

<<memcpy>> requires no supporting OS subroutines.

QUICKREF
        memcpy ansi pure
	*/

typedef unsigned int size_t;

#define wordtype long

/* Nonzero if either X or Y is not aligned on a "long" boundary.  */
#define UNALIGNED(X, Y) \
  (((long)X & (sizeof (wordtype) - 1)) | ((long)Y & (sizeof (wordtype) - 1)))

/* How many bytes are copied each iteration of the 4X unrolled loop.  */
#define BIGBLOCKSIZE    (sizeof (wordtype) << 2)

/* How many bytes are copied each iteration of the word copy loop.  */
#define LITTLEBLOCKSIZE (sizeof (wordtype))

/* Threshhold for punting to the byte copier.  */
#define TOO_SMALL(LEN)  ((LEN) < BIGBLOCKSIZE)

void *
memcpy (void *dst0, const void *src0, size_t len0)
{
  char *dst = dst0;
  const char *src = src0;
  wordtype *aligned_dst;
  const wordtype *aligned_src;
  int   len =  len0;
  size_t iter;

  /* Handle aligned moves here.  */
  if (!UNALIGNED (src, dst))
    {
      iter = len / BIGBLOCKSIZE;
      len = len % BIGBLOCKSIZE;
      aligned_dst = (wordtype *)dst;
      aligned_src = (wordtype *)src;

	  /* Copy 4X long or long long words at a time if possible.  */
      while (iter > 0)
	{
	  wordtype tmp0 = aligned_src[0];
	  wordtype tmp1 = aligned_src[1];
	  wordtype tmp2 = aligned_src[2];
	  wordtype tmp3 = aligned_src[3];

	  aligned_dst[0] = tmp0;
	  aligned_dst[1] = tmp1;
	  aligned_dst[2] = tmp2;
	  aligned_dst[3] = tmp3;
	  aligned_src += 4;
	  aligned_dst += 4;
	  iter--;
	}

      /* Copy one long or long long word at a time if possible.  */
      iter = len / LITTLEBLOCKSIZE;
      len = len % LITTLEBLOCKSIZE;

      while (iter > 0)
	{
	  *aligned_dst++ = *aligned_src++;
	  iter--;
	}

      /* Pick up any residual with a byte copier.  */
      dst = (char*)aligned_dst;
      src = (char*)aligned_src;

      while (len > 0)
	{
	  *dst++ = *src++;
	  len--;
	}

      return dst0;
    }

  /* Handle unaligned moves here, using lwr/lwl and swr/swl where possible */
  else
    {
      int tmp;
      int *int_src = (int *)src;
      int *int_dst = (int *)dst;
      iter = len / 4;
      len = len % 4;
      while (iter > 0)
	{
	  __asm__ ("ulw %0,%1" : "=r" (tmp) : "m" (*int_src));
	  iter--;
	  int_src++;
	  __asm__ ("usw %1,%0" : "=m" (*int_dst) : "r" (tmp));
	  int_dst++;
	}

      /* Pick up any residual with a byte copier.  */
      dst = (char*)int_dst;
      src = (char*)int_src;

      while (len > 0)
	{
	  *dst++ = *src++;
	  len--;
	}

      return dst0;
    }
}
