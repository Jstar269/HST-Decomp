#!/bin/sh
# Build the FSF GCC 3.3.3 cross compiler (cc1 + driver) of the gcc333x-* profiles.
#
#   sh build.sh <variant> [jobs]
#
# variant  stock          : unpatched FSF 3.3.3, --target=mipsel-elf (the measured baseline)
#          psp-gcc-3.3.3x : FSF 3.3.3 + patches/*.diff in name order, --target=mipsallegrexel-psp-elf (the kit)
#
# Inputs: $HOME/hst-gcc33/dl/gcc-3.3.3.tar.bz2, verified with gpgv against the GNU keyring before every use
# (see PROVENANCE.json). Sources are unpacked per variant under $HOME/hst-gcc33/work/<variant>/src; the build goes to
# .../build. The kit installs next to the GCC 4 kits (hst-config "gcc4_home", $HOME/lbp-gcc4/psp-gcc-3.3.3x), the
# baseline to $HOME/hst-gcc33/stock. An existing work or install directory stops the script: move
# it away first. The assembler is the Sony 1.3.1 kit's (through lbp-decomp's sony-as wrapper, which drops -mno-pdr),
# the linker pspdev's; only cc1 output and the assembler are used by the matching tools.
# Host: Ubuntu (WSL) gcc 13, x86_64. Sony's cc1 is an i386 program with a 32-bit HOST_WIDE_INT, and the width changes
# the generated code (constants, costs), so this build sets it to 32 bits; patches/host/02-hwi32-on-lp64.diff makes
# that work on a 64-bit host (no 32-bit host libraries needed).
set -eu
VARIANT=${1:?variant: stock or psp-gcc-3.3.3x}
JOBS=${2:-3}
HERE=$(cd "$(dirname "$0")" && pwd)
TOP=$HOME/hst-gcc33
TARBALL=$TOP/dl/gcc-3.3.3.tar.bz2
SHA=9ac6618495b7dd2ff0cd50abd76fe3c51287efcc724340687407f9fc250bdc6a
SONY_AS=$HOME/lbp-gcc4/sony-as
PSP_LD=${PSP_LD:-/usr/local/pspdev/bin/psp-ld}

echo "$SHA  $TARBALL" | sha256sum -c -
gpgv --keyring "$TOP/gnu-keyring.gpg" "$TARBALL.sig" "$TARBALL"

case $VARIANT in
  stock)          TARGET=mipsel-elf; PREFIX=$TOP/stock ;;
  psp-gcc-3.3.3x) TARGET=mipsallegrexel-psp-elf; PREFIX=$HOME/lbp-gcc4/psp-gcc-3.3.3x ;;
  *) echo "unknown variant $VARIANT" >&2; exit 2 ;;
esac

W=$TOP/work/$VARIANT
for d in "$W" "$PREFIX"; do
  [ ! -e "$d" ] || { echo "$d exists: move it away first" >&2; exit 2; }
done
mkdir -p "$W/src" "$W/build"
tar xjf "$TARBALL" -C "$W/src"
S=$W/src/gcc-3.3.3

# Host-compatibility fixes: patches/host/*.diff.
for p in "$HERE"/patches/host/*.diff; do
  [ -e "$p" ] || continue
  echo "host patch $(basename "$p")"; patch -d "$S" -p1 --no-backup-if-mismatch < "$p"
done
if [ "$VARIANT" != stock ]; then
  for p in "$HERE"/patches/*.diff; do
    [ -e "$p" ] || continue
    echo "patch $(basename "$p")"; patch -d "$S" -p1 --no-backup-if-mismatch < "$p"
  done
fi

HF="-O1 -g0 -std=gnu89 -fcommon -fpermissive -fgnu89-inline -w -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0"
HWI="-DHOST_WIDE_INT=int -DHOST_BITS_PER_WIDE_INT=32"
cd "$W/build"
CC=gcc CFLAGS="$HF" "$S/configure" \
  --target=$TARGET --prefix="$PREFIX" --program-prefix=psp- \
  --enable-languages=c --disable-nls --with-newlib --without-headers --disable-shared --disable-threads \
  --disable-multilib --with-as="$SONY_AS" --with-ld="$PSP_LD" > configure.log 2>&1
# Only the compiler proper and the driver: libgcc is not needed (the matching tools compile single objects), and
# the Sony assembler rejects the MIPS16 double-float helpers libgcc would build.
make -j"$JOBS" all-libiberty CFLAGS="$HF" > make.log 2>&1 || { tail -n 40 make.log; exit 1; }
make -C gcc -j"$JOBS" cc1 xgcc specs CFLAGS="$HF $HWI" >> make.log 2>&1 || { tail -n 40 make.log; exit 1; }
LIBDIR=$PREFIX/lib/gcc-lib/$TARGET/3.3.3
mkdir -p "$PREFIX/bin" "$LIBDIR/include"
cp gcc/xgcc "$PREFIX/bin/psp-gcc"
cp gcc/cc1 gcc/specs "$LIBDIR/"
cp "$S"/gcc/ginclude/*.h "$LIBDIR/include/"
# configure leaves its header-copy scratch files in the prefix; they are no part of the kit.
[ ! -e "$PREFIX/$TARGET" ] || mv "$PREFIX/$TARGET" "$W/configure-leftovers"
echo "built $VARIANT"
sha256sum "$PREFIX/bin/psp-gcc" "$LIBDIR/cc1"
