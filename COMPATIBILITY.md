# Compatible

Most of minimal versions of systems are untested, if you can help us in this, send your testing details to 
our gmail - kernelflare@gmail.com

###  Kernel Min-Max Libc(X/?/!/V)
- Comment

---
### FreeBSD 7.0-Latest BSDlibc(V)

### Linux 2.6.22-6.0.0 glibc(V) muslc(?) bionic(V) uclibc(?)

### NetBSD 5.0-Latest NetBSD-libc

### OpenBSD 6.2-Latest OpenBSD-libc(?)
- (needs _BSD_SOURCE)

### DragonFlyBSD 3.0-Latest BSDc(?)

### XNU(macOS) 10.7-Latest  libSystem(?)
- drop _POSIX_C_SOURCE, run with -u (usermode)

### SunOS / illumos 11-Latest  Solaris-libc(?)
- needs -D__EXTENSIONS__

### Haiku   R1/beta4    Latest  libroot(?)    
- run with -u (usermode)

### QNX-Neutrino 6.5-Latest  QNX-libc(?)
- needs -lsocket
