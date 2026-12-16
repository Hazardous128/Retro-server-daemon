# Compatible

Most of minimal versions of systems are untested, if you can help us in this, send your testing details to 
our gmail - kernelflare@gmail.com

##  Kernel  min-ver max-ver

-   Arch          BIT         Libs(V/?/!/X) comments

##  FreeBSD         10.0    Latest  BSDc    comments
-   X86             64,32   V
-   ARMv8/9         64      ?
-   ARMv7/6         32      ?
-   RISC-V          64      ?
-   PowerPCbe       64,32   ?
-   PowerPCle       64      ?
-   SPARC           64      ?               (up to 12.x)
-   MIPS            64,32   ?               (up to 13.x)


##  Linux   2.6.22  Latest      glibc   muslc   bionic  uclibc  comments
-   X86             64,32       ?       ?       !       ?       
-   ARMv8/9         64          V       ?       !       ?       (tested only bionic on linux 4.14.180)
-   ARMv4/5/6/7     32          ?       ?       !       ?
-   RISCV           64,32       ?       ?       !       ?       (bionic: 64-bit only)
-   PowerPCbe       64,32       ?       ?       X       ?
-   PowerPCle       64          ?       ?       X       ?
-   s390            64          ?       ?       X       X
-   LoongArch       64,32       ?       ?       X       X       (muslc: 64-bit only)
-   mips            64,32       ?       ?       X       ?
-   sparc           64,32       ?       X       X       ?
-   Alpha           64          ?       X       X       ?
-   PA-RISC         64,32       ?       X       X       X
-   m68k            32          ?       ?       X       ?
-   SuperH          32          ?       ?       X       ?
-   ARC             32          ?       X       X       ?
-   Xtensa          32          ?       X       X       ?
-   MicroBlaze      32          ?       ?       X       ?
-   OpenRISC        32          ?       ?       X       X
-   C-SKY           32          ?       X       X       ?

##  NetBSD  6.0     Latest      NetBSD libc comments
-   X86             64,32       !           (needs _NETBSD_SOURCE)
-   ARMv8/9         64          !
-   ARMv7/6/5       32          !
-   RISC-V          64          !
-   PowerPC         64,32       !
-   SPARC           64,32       !
-   Alpha           64          !
-   PA-RISC         32          !
-   MIPS            64,32       !
-   m68k            32          !
-   VAX             32          !

##  OpenBSD 5.0 Latest      OpenBSD libc    comments
-   X86             64,32   !               (needs _BSD_SOURCE)
-   ARMv8/9         64      !
-   ARMv7           32      !
-   RISC-V          64      !
-   PowerPC         64,32   !
-   SPARC           64      !
-   Alpha           64      !
-   PA-RISC         64      !
-   MIPS            64      !

##  DragonFly BSD   3.0 Latest  BSDc    comments
-   X86             64          ?

##  XNU (macOS) 10.7    Latest  libSystem   comments
-   X86             64,32       !           (drop _POSIX_C_SOURCE, run with -u)
-   ARMv8/9         64          !           (run with -u)

##  SunOS / illumos 11 / Latest Latest  Solaris libc    comments
-   X86             64,32               !               (needs -D__EXTENSIONS__)
-   SPARC           64,32               !               (needs -D__EXTENSIONS__)

##  Haiku   R1/beta4    Latest  libroot comments    
-   X86     64,32               !       (run with -u)

##  QNX Neutrino    6.5 Latest  QNX libc    comments
-   X86             64,32       !           (needs -lsocket)
-   ARMv8/9         64          !           (needs -lsocket)
-   ARMv7           32          !           (needs -lsocket)
