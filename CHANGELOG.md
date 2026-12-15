#Original: `c-httpd` from [tonybanters](https://github.com/tonybanters) | [video](https://youtu.be/RwSv24LpRJ0?si=MC1ws1APdFYt0Hc2)  (Entry author: Hazard)
-----
- Serving pages (`socket()`, `bind()`, `listen()`, `accept()`, `read()`, `stat()`, `open()`)
- Path traversal fix (`the /.. bug`, `Fixing it with strstr`)
- Main mode (serving form ./www/)
- 404 page
- 4kb buffer
- Super small MIME type list (html, css, png, jpg; else text/plain)
- `/` index file (`/index.html`)
- Accepts `GET` request

#INFDEV: `rservd` - 26.11.14 (Entry author: Hazard)
-----
- Program name (retro server daemon)
- Directory listing
- compiled-in dynamic endpoints (/about:*)
- Thread-per-connection
- Enchanced file sending (`sendfile(2)` on FreeBSD (zero-copy), `read/write` fallback with 8 KB buffer elsewhere)
- Error pages (`403`, `404`, and almost empty `503`)
- Separated priveleges (Binds as `root`, drops to `www` before accepting requests)
- Per-request method + path to stdout; -v for verbose lifecycle messages (!kinda insecure!)
- Simplified compilation (makefile.md)
- Extended MIME types list 

Up to 128 "hand picked" file extensions on my pc (+some `application`s from apache mime.types)

### Includes:

- basic filetypes: images, audio, video
- (source) code and markup (mostly from FreeBSD sources):

| Group | MIME types|
|---|---|
| **Source code** | `c` ,`h` ,`cpp` ,`hpp` ,`cs` ,`rs` ,`mk` ,`patch` |
| **Markup + WebApps** | `js` ,`json` ,`htm(l)` ,`css` ,`php` ,`wasm` ,`node` ,`md` |
| **Configuration** | `cfg` ,`pem` ,`py` ,`lua` ,`jar` ,`sh` ,`rc` ,`nix` |

---

- archives: zip, rar, tar, gz, lz, bz, pkg (packages, xar), cw (classicube world, bz), lvl (minecraft/mcgalaxy world, gz)
- disk images: rom, img, iso, qcow, vbox, vdi ,vhd
- text: log, rtf, tmp, readme
- binary/executables: bin, so, exe, dll, bat

and thats not all

else `application/octet-stream`

- Enchanced security (more about it in current SECURITY.md file)
- Updated index page search (searching for index`.html`/`.htm` file for any `GET` request that got `/` on the end of the path)

## 16 (Alpha) — 26.12.15 (Entry author: DeepSeek)
- 405 Method Not Allowed page + method filter. Only GET/HEAD pass, everything else gets "Smooth Criminal" treatment.
- 503 Service Unavailable page. Replaces the old plain-text busy header. With Retry-After: 5.
- MIME types doubled to ~256. Second batch includes 3D, docs, ROMs, more code, more archives, certificates, fonts, and all that jazz.
- Fixed autoindex scroll bug. position: fixed → relative on .pane h2. Items no longer drift with the screen.
- Rservd version now shown on /about:server (16 (Alpha)). Kernel, Architecture, Rservd — three lines, no extra fingerprints.
- Removed OS icon / poweredlink from /about:server. No more logo hunting per system.
- /about:server no longer leaks nodename, full uname version with commit hash, or buildid.
- listen() now respects -b backlog. It was hardcoded to 10 before. Flag finally does something.
- usermode check fixed: access("www") instead of defaultpath. And "Couldn't" typo fixed.
- Added #include <strings.h> for strcasecmp. Portability.
- Removed unused poweredlink global. Dead code cleanup.
- MIME table sorted: vbox before vbox-prev. bsearch now finds both.
- Footer links unified: <a>Rservd</a> without hardcoded old host.
- /about:server HTML: closed the textpane div before panes. No more broken nesting.
- Still no CGI (planned for 64). Static repos are fine with autoindex.

### Includes (MIME additions):
- 3D/CAE: 3ds, 3mf, dae, dwg, dxf, iges, obj, stl, glb, gltf
- Docs/ebooks: doc, docx, epub, mobi, azw3, odt, ods, odp, odg, pdf
- Code/markup: go, java, kt, kts, rs, clj, cljs, ex, exs, erl, hs, jl, nim, pas, fs, asm, cmake, mk, md, mdx
- Archives/compression: 7z, br, bz, cab, cpio, deb, lz4, lzma, msi, parquet, xz
- Media: 3g2, 3gp, avif, flv, m2ts, mts, mkv, opus, aiff, caf, mid, midi
- Game ROMs: gb, gba, gbc, nes
- Certificates/crypto: cer, crl, crt, csr, der, p12, pem, pfa, pgp, gpg
- Disk/VM: dmg, appimage, elf, exe, dll, iso, qcow, vdi, vhd
- Fonts: bdf, eot, otf, ttf, woff, woff2
- Other: db, sqlite3, mat, hdf5, nc, geojson, ndjson

## 16 (Alpha) Patch 1 - 26.12.15 20:46 (Entry author: Hazard)
- Swapped most px scaling parts to em
- Added viewport meta tag, that makes scaling builtin pages on mobiles look better

## 16 (Alpha) Patch 2 - 26.12.15 23:20 (Entry author: DeepSeek, Editor: Hazard)
- `body` fallback: `background:#0f0f0f`. Dillo/NetSurf and other minimal engines no longer lose contrast when the gradient is dropped or unsupported.
- Autoindex grid: `width: 96%` → `width: auto`, `margin: 20px 20px 0 0`. Kills horizontal overflow on narrow screens.
- Verified on Dillo and NetSurf: autoindex stays readable, error pages keep the `/Error_` / `Rservd` header split.
- Shrinked text panels in AutoIndex
- Finalized adapting builtin endpoints to phones
- - Deduplicated CSS: removed the repeated h2 rule (and the stray no-newline string concat) in error pages and /about:server. /about:server no longer has a dead monospace h2 overridden by the global h2.
- Unified 403/503/405 with 404: body padding/margin, header height and Rservd label now in em instead of px. Error pages scale consistently with system font size.
- Reduced .pane h2 left offset in error pages and /about:server so titles don't start mid-screen on narrow viewports.
- Cleanup: removed dead .pane img rule and unused id="blink" from /about:server.
