#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdint.h>
#include <fcntl.h>
#include <pwd.h>
#include <strings.h>
#include <sys/utsname.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <pthread.h>
#include <grp.h>
#include <errno.h>
#include <dirent.h>
#include <limits.h>

char *headOK = "HTTP/1.1 200 OK\r\n"
                "Server: rservd 16 (Alpha)\r\n"
                "Connection: close\r\n"
                "Content-Type: text/html\r\n"
                "\r\n";
char *head404 = "HTTP/1.1 404 not found\r\n"
                "Server: rservd 16 (Alpha)\r\n"
                "Connection: close\r\n"
                "Content-Type: text/html\r\n"
                "\r\n";
char *head503 = "HTTP/1.1 503 Service Unavailable\r\n"
                "Server: rservd 16 (Alpha)\r\n"
                "Retry-After: 5\r\n"
                "Connection: close\r\n"
                "Content-Type: text/html\r\n"
                "\r\n";
char *head403 = "HTTP/1.1 403 forbidden\r\n"
                "Server: rservd 16 (Alpha)\r\n"
                "Connection: close\r\n"
                "Content-Type: text/html\r\n"
                "\r\n";
char *head405 = "HTTP/1.1 405 Method Not Allowed\r\n"
                "Server: rservd 16 (Alpha)\r\n"
                "Allow: GET, HEAD\r\n"
                "Connection: close\r\n"
                "Content-Type: text/html; charset=utf-8\r\n"
                "\r\n";

char *page404 = "<!DOCTYPE html><html>"
"    <head>"
"        <title>Rservd</title>"
"        <meta charset=\"UTF-8\">"
"<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">"
"        <style>"
"            .pane{position: relative;background: #00000000;left: 0;width: 96%;min-height: 4em;transition:transform 0.3s ease;margin: 0.0625em 0.94em 0.0625em 0.94em;color: #FF4444;align-content: left;outline: #440000;border-top: 0.0625em #353535 solid;display: inline-block;}"
"            .pane h2{position: relative;z-index: 3;font-size: 2em;margin: 0.5em 0;padding: 0;left: 1em;font-family: monospace;text-align: left;}"
"            .textpane{position: relative;background: #00000000;left: 0%;margin: 0 1.25em;color: #bbbbbb;font-size: 1.375em;font-family: monospace;text-align: left;outline: #440000;border-bottom: 0.125em #555555 solid;}"
"            h2 {position: relative;z-index: 3;align-self: right;text-align:right;margin-top: 0px;padding-top: 30px;color: #dbdbdb;font-family: monospace;}"
"            @keyframes blink {"
"                0% {filter: brightness(0);}"
"                50% {filter: brightness(1);}"
"                100% {filter: brightness(0);}"
"            }"
"        </style>"
"    </head>"
"    <body style=\"background:#0f0f0f;background: linear-gradient(#0f0f0f, #272727);background-attachment: fixed;min-height: 100%;padding-top: 3.4em;margin: 1em;align-content: center;\">""        <header style=\"background: #0f0f0f;position: absolute;top: 0%;left: 0%;width: 100%;height: 52px;box-shadow: 0 2px 1px #ff0000;display: flex;\">"
"            <div style=\"padding: 6px;margin: 2px;position: absolute;text-align: center;top: 4px;height: 30px;left: 64px;font-family: monospace;margin: 2px 2px 2px 0px;background-color: black;color: #FF4444;\">"
"                <h2 style=\"position: relative;z-index: 3;font-size: 30px;margin-top: 0px;padding: 0px;font-family:monospace;color: #FF4444;\">/Error<span style=\"position: relative;z-index: 3;margin-top: 0px;font-family:monospace;animation: blink 1s infinite steps(1);\">_</span></h2>"
"            </div>"
"            <h2 style=\"padding: 4px;font-size: 32px;border: 1.5px #a4a4a457 solid;display: inline-block;border-radius: 2px;position: absolute;right: 8px;top: 4px;text-shadow: 0px 0px 7px #000000;color: #d9d9d9;background: #3A3A3A;font-family: 'title', Roboto, monospace;\">Rservd</h2>"
"        </header>"
"        <div class=\"textpane\">"
"            Uh-oh, thats not your fault"
"        </div>"
"        <div class=\"pane\">"
"            <h2>404 - not found</h2>"
"        </div>"
"        <div class=\"textpane\">Served using <a>Rservd</a></div>"
"    </body>"
"</html>\n";
char *page403 = "<!DOCTYPE html><html>"
"    <head>"
"        <title>Rservd</title>"
"        <meta charset=\"UTF-8\">"
"<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">"
"        <style>"
"            .pane{position: relative;background: #00000000;left: 0;width: 96%;min-height: 4em;transition:transform 0.3s ease;margin: 0.0625em 0.94em 0.0625em 0.94em;color: #FF4444;align-content: left;outline: #440000;border-top: 0.0625em #353535 solid;display: inline-block;}"
"            .pane h2{position: relative;z-index: 3;font-size: 2em;margin: 0.5em 0;padding: 0;left: 1em;font-family: monospace;text-align: left;}"
"            .textpane{position: relative;background: #00000000;left: 0%;margin: 0 1.25em;color: #bbbbbb;font-size: 1.375em;font-family: monospace;text-align: left;outline: #440000;border-bottom: 0.125em #555555 solid;}"
"            h2 {position: relative;z-index: 3;align-self: right;text-align:right;margin-top: 0px;padding-top: 30px;color: #dbdbdb;font-family: monospace;}"
"            @keyframes blink {"
"                0% {filter: brightness(0);}"
"                50% {filter: brightness(1);}"
"                100% {filter: brightness(0);}"
"            }"
"        </style>"
"    </head>"
"    <body style=\"background:#0f0f0f;background: linear-gradient(#0f0f0f, #272727);background-attachment: fixed;min-height: 100%;padding-top: 54px;margin: 16px;align-content: center;\">"
"        <header style=\"background: #0f0f0f;position: absolute;top: 0%;left: 0%;width: 100%;height: 52px;box-shadow: 0 2px 1px #ff0000;display: flex;\">"
"            <div style=\"padding: 6px;margin: 2px;position: absolute;text-align: center;top: 4px;height: 30px;left: 64px;font-family: monospace;margin: 2px 2px 2px 0px;background-color: black;color: #FF4444;\">"
"                <h2 style=\"position: relative;z-index: 3;font-size: 30px;margin-top: 0px;padding: 0px;font-family:monospace;color: #FF4444;\">/Error<span style=\"position: relative;z-index: 3;margin-top: 0px;font-family:monospace;animation: blink 1s infinite steps(1);\">_</span></h2>"
"            </div>"
"            <h2 style=\"padding: 4px;font-size: 32px;border: 1.5px #a4a4a457 solid;display: inline-block;border-radius: 2px;position: absolute;right: 8px;top: 4px;text-shadow: 0px 0px 7px #000000;color: #d9d9d9;background: #3A3A3A;font-family: 'title', Roboto, monospace;\">Rservd</h2>"
"        </header>"
"        <div class=\"textpane\">"
"            Hold on there pardner, you can't use '..' on this website<br>You think that you're hacker or somethin'?"
"        </div>"
"        <div class=\"pane\">"
"            <h2>403 - forbidden</h2>"
"        </div>"
"        <div class=\"textpane\">Served using <a>Rservd</a></div>"
"    </body>"
"</html>\n";
char *page503 = "<!DOCTYPE html><html>"
"    <head>"
"        <title>Rservd</title>"
"        <meta charset=\"UTF-8\">"
"<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">"
"        <style>"
"            .pane{position: relative;background: #00000000;left: 0;width: 96%;min-height: 4em;transition:transform 0.3s ease;margin: 0.0625em 0.94em 0.0625em 0.94em;color: #FF4444;align-content: left;outline: #440000;border-top: 0.0625em #353535 solid;display: inline-block;}"
"            .pane h2{position: relative;z-index: 3;font-size: 2em;margin: 0.5em 0;padding: 0;left: 1em;font-family: monospace;text-align: left;}"
"            .textpane{position: relative;background: #00000000;left: 0%;margin: 0 1.25em;color: #bbbbbb;font-size: 1.375em;font-family: monospace;text-align: left;outline: #440000;border-bottom: 0.125em #555555 solid;}"
"            h2 {position: relative;z-index: 3;align-self: right;text-align:right;margin-top: 0px;padding-top: 30px;color: #dbdbdb;font-family: monospace;}"
"            @keyframes blink {"
"                0% {filter: brightness(0);}"
"                50% {filter: brightness(1);}"
"                100% {filter: brightness(0);}"
"            }"
"        </style>"
"    </head>"
"    <body style=\"background:#0f0f0f;background: linear-gradient(#0f0f0f, #272727);background-attachment: fixed;min-height: 100%;padding-top: 54px;margin: 16px;align-content: center;\">"
"        <header style=\"background: #0f0f0f;position: absolute;top: 0%;left: 0%;width: 100%;height: 52px;box-shadow: 0 2px 1px #ff0000;display: flex;\">"
"            <div style=\"padding: 6px;margin: 2px;position: absolute;text-align: center;top: 4px;height: 30px;left: 64px;font-family: monospace;margin: 2px 2px 2px 0px;background-color: black;color: #FF4444;\">"
"                <h2 style=\"position: relative;z-index: 3;font-size: 30px;margin-top: 0px;padding: 0px;font-family:monospace;color: #FF4444;\">/Error<span style=\"position: relative;z-index: 3;margin-top: 0px;font-family:monospace;animation: blink 1s infinite steps(1);\">_</span></h2>"
"            </div>"
"            <h2 style=\"padding: 4px;font-size: 32px;border: 1.5px #a4a4a457 solid;display: inline-block;border-radius: 2px;position: absolute;right: 8px;top: 4px;text-shadow: 0px 0px 7px #000000;color: #d9d9d9;background: #3A3A3A;font-family: 'title', Roboto, monospace;\">Rservd</h2>"
"        </header>"
"        <div class=\"textpane\">"
"            Sorry pal, this server is busy..."
"        </div>"
"        <div class=\"pane\">"
"            <h2>503 - Service Unavailable</h2>"
"        </div>"
"        <div class=\"textpane\">Served using <a>Rservd</a></div>"
"    </body>"
"</html>\n";
char *page405 = "<!DOCTYPE html><html>"
"    <head>"
"        <title>Rservd</title>"
"        <meta charset=\"UTF-8\">"
"<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">"
"        <style>"
"            .pane{position: relative;background: #00000000;left: 0;width: 96%;min-height: 4em;transition:transform 0.3s ease;margin: 0.0625em 0.94em 0.0625em 0.94em;color: #FF4444;align-content: left;outline: #440000;border-top: 0.0625em #353535 solid;display: inline-block;}"
"            .pane h2{position: relative;z-index: 3;font-size: 2em;margin: 0.5em 0;padding: 0;left: 1em;font-family: monospace;text-align: left;}"
"            .textpane{position: relative;background: #00000000;left: 0%;margin: 0 1.25em;color: #bbbbbb;font-size: 1.375em;font-family: monospace;text-align: left;outline: #440000;border-bottom: 0.125em #555555 solid;}"
"            h2 {position: relative;z-index: 3;align-self: right;text-align:right;margin-top: 0px;padding-top: 30px;color: #dbdbdb;font-family: monospace;}"
"            @keyframes blink {"
"                0% {filter: brightness(0);}"
"                50% {filter: brightness(1);}"
"                100% {filter: brightness(0);}"
"            }"
"        </style>"
"    </head>"
"    <body style=\"background:#0f0f0f;background: linear-gradient(#0f0f0f, #272727);background-attachment: fixed;min-height: 100%;padding-top: 54px;margin: 16px;align-content: center;\">"
"        <header style=\"background: #0f0f0f;position: absolute;top: 0%;left: 0%;width: 100%;height: 52px;box-shadow: 0 2px 1px #ff0000;display: flex;\">"
"            <div style=\"padding: 6px;margin: 2px;position: absolute;text-align: center;top: 4px;height: 30px;left: 64px;font-family: monospace;margin: 2px 2px 2px 0px;background-color: black;color: #FF4444;\">"
"                <h2 style=\"position: relative;z-index: 3;font-size: 30px;margin-top: 0px;padding: 0px;font-family:monospace;color: #FF4444;\">/Error<span style=\"position: relative;z-index: 3;margin-top: 0px;font-family:monospace;animation: blink 1s infinite steps(1);\">_</span></h2>"
"            </div>"
"            <h2 style=\"padding: 4px;font-size: 32px;border: 1.5px #a4a4a457 solid;display: inline-block;border-radius: 2px;position: absolute;right: 8px;top: 4px;text-shadow: 0px 0px 7px #000000;color: #d9d9d9;background: #3A3A3A;font-family: 'title', Roboto, monospace;\">Rservd</h2>"
"        </header>"
"        <div class=\"textpane\">"
"            This server is read-only, so that wasnt smooth, criminal."
"        </div>"
"        <div class=\"pane\">"
"            <h2>405 - Method not allowed</h2>"
"        </div>"
"        <div class=\"textpane\">Served using <a>Rservd</a></div>"
"    </body>"
"</html>\n";

char *version = "16 (Alpha)";
int usermode = 0;
struct utsname buffer;
const char *defaultpath = "/etc/rserv/www";
int active_threads = 0;
pthread_mutex_t thread_mutex = PTHREAD_MUTEX_INITIALIZER;

static void err(char *line){
    fprintf(stderr ,"rservd_e: %s\n" ,line);
}
static void war(char *line, int va){
    if (va) fprintf(stderr ,"rservd_w: %s\n" ,line);
}
static void ver(char *line, int va){
    if (va) printf("rservd_v: %s\n" ,line);
}

int drop_privileges(const char *username) {
    struct passwd *pw = getpwnam(username);
    if (pw == NULL) {
        perror("user");
        return -1;
    }

    if (setgid(pw->pw_gid) != 0) {
        perror("setgid");
        return -1;
    }

    if (setgroups(1, &pw->pw_gid) != 0) {
        perror("setgroups");
        return -1;
    }

    if (setuid(pw->pw_uid) != 0) {
        perror("setuid:");
        return -1;
    }

    if (setuid(0) != -1) {
        perror("rserve_e: CRITICAL, got access to root user!\n");
        return -1;
    }

    printf("rservd: Dropped priveleges to '%s' user.\n", username);
    return 0;
}

void pathgen(void){
    if (access("/etc/rserv", F_OK) != 0) {
        if (mkdir("/etc/rserv", 0755) != 0 && errno != EEXIST) {
            perror("mkdir");
            return;
        }
    }
    if (access(defaultpath, F_OK) != 0) {
        if (mkdir(defaultpath, 0755) != 0 && errno != EEXIST) {
            perror("mkdir");
            return;
        }
    }
}

typedef struct {
    const char *ext;
    const char *mime;
} mime_type_t;
const mime_type_t mime_types[] = {   
    { "0" , "application/pkix-cert+pem" },
    { "3ds", "image/x-3ds" },
    { "3g2", "video/3gpp2" },
    { "3gp", "video/3gpp" },
    { "3mf", "model/3mf" },
    { "4th" , "application/octet-stream" },
    { "7z",   "application/x-7z-compressed" },
    { "aac",  "audio/aac" },
    { "abw", "application/x-abiword" },
    { "ai", "application/postscript" },
    { "aif", "audio/x-aiff" },
    { "aiff", "audio/x-aiff" },
    { "amr", "audio/amr" },
    { "ape", "audio/x-ape" },
    { "apk" , "application/vnd.android.package-archive" },
    { "appimage", "application/x-executable" },
    { "arj", "application/x-arj" },
    { "asc", "application/pgp-signature" },
    { "asf", "video/x-ms-asf" },
    { "asm", "text/x-asm" },
    { "atom" , "application/atom+xml" },
    { "atomcat" , "application/atomcat+xml" },
    { "au", "audio/basic" },
    { "avi",  "video/x-msvideo" },
    { "avif", "image/avif" },
    { "aw" , "application/applixware" },
    { "awk" , "application/x-awk" },
    { "azw3", "application/vnd.amazon.ebook" },
    { "bat",  "text/plain; charset=utf-8" },
    { "bdf", "application/x-font-bdf" },
    { "bin",  "application/octet-stream" },
    { "blend", "application/x-blender" },
    { "bmp", "image/bmp" },
    { "br", "application/x-brotli" },
    { "bz", "application/x-bzip" },
    { "bz2",  "application/x-bzip2" },
    { "c",    "text/x-csrc" },
    { "cab", "application/vnd.ms-cab-compressed" },
    { "cache" , "application/octet-stream" },
    { "caf", "audio/x-caf" },
    { "cbdb" , "application/octet-stream" },
    { "cbr", "application/x-cbr" },
    { "cbz", "application/x-cbz" },
    { "ccxml" , "application/ccxml+xml" },
    { "cdmia" , "application/cdmi-capability" },
    { "cer", "application/pkix-cert" },
    { "cfg",  "text/plain; charset=utf-8" },
    { "cgi", "application/x-httpd-cgi" },
    { "chd", "application/x-chd" },
    { "cl", "text/x-common-lisp" },
    { "clj", "text/x-clojure" },
    { "cljs", "text/x-clojure" },
    { "cmake", "text/x-cmake" },
    { "cnf" , "text/plain; charset=utf-8" },
    { "conf", "text/plain; charset=utf-8" },
    { "cpio", "application/x-cpio" },
    { "cpp",  "text/x-c++src" },
    { "cr2", "image/x-canon-cr2" },
    { "crl", "application/pkix-crl" },
    { "crt", "application/x-x509-ca-cert" },
    { "cs",  "text/x-csharp" },
    { "csr", "application/pkcs10" },
    { "css",  "text/css; charset=utf-8" },
    { "csv" , "text/csv; charset=utf-8" },
    { "cue", "application/x-cue" },
    { "cur", "image/x-icon" },
    { "cw" , "application/gzip" },
    { "cxx", "text/x-c++src" },
    { "dae", "model/vnd.collada+xml" },
    { "dart", "application/dart" },
    { "dat" , "application/octet-stream" },
    { "db" , "application/vnd.sqlite3" },
    { "dbk" , "application/docbook+xml" },
    { "deb", "application/vnd.debian.binary-package" },
    { "der", "application/x-x509-ca-cert" },
    { "desktop", "application/x-desktop" },
    { "djvu", "image/vnd.djvu" },
    { "dll" , "application/vnd.microsoft.portable-executable" },
    { "dmg", "application/x-apple-diskimage" },
    { "doc", "application/msword" },
    { "docx", "application/vnd.openxmlformats-officedocument.wordprocessingml.document" },
    { "drv", "application/octet-stream" },
    { "dsk" , "application/octet-stream" },
    { "dssc" , "application/dssc+der" },
    { "dts" , "text/x-devicetree-source" },
    { "dwg", "image/vnd.dwg" },
    { "dxf", "image/vnd.dxf" },
    { "ecma" , "application/ecmascript" },
    { "editorconfig", "text/plain; charset=utf-8" },
    { "el" , "text/x-emacs-lisp" },
    { "elf", "application/x-executable" },
    { "env", "text/plain; charset=utf-8" },
    { "eot", "application/vnd.ms-fontobject" },
    { "eps" , "image/x-eps" },
    { "epub", "application/epub+zip" },
    { "erl", "text/x-erlang" },
    { "esdb" , "application/octet-stream" },
    { "ex", "text/x-elixir" },
    { "exe",  "application/octet-stream" },
    { "exs", "text/x-elixir" },
    { "ez" , "application/andrew-inset" },
    { "f", "text/x-fortran" },
    { "f90", "text/x-fortran" },
    { "fb2", "application/x-fictionbook+xml" },
    { "fbx", "application/octet-stream" },
    { "fig" , "image/x-xfig" },
    { "flac", "audio/flac" },
    { "flv", "video/x-flv" },
    { "fnt" , "text/x-font" },
    { "fs", "text/x-fsharp" },
    { "gb", "application/x-gameboy-rom" },
    { "gba", "application/x-gba-rom" },
    { "gbc", "application/x-gameboy-color-rom" },
    { "gco", "text/x-gcode" },
    { "geojson", "application/geo+json" },
    { "gif",  "image/gif" },
    { "gitignore", "text/plain; charset=utf-8" },
    { "glb", "model/gltf-binary" },
    { "gltf", "model/gltf+json" },
    { "go", "text/x-go" },
    { "gpg", "application/pgp-encrypted" },
    { "gz",   "application/gzip" },
    { "h",    "text/x-chdr" },
    { "hdf5", "application/x-hdf5" },
    { "heic", "image/heic" },
    { "hex" , "text/x-hex" },
    { "hpp",  "text/x-c++hdr" },
    { "hqx", "application/mac-binhex40" },
    { "hs", "text/x-haskell" },
    { "htm",  "text/html; charset=utf-8" },
    { "html", "text/html; charset=utf-8" },
    { "icns", "image/x-icns" },
    { "ico",  "image/x-icon" },
    { "iges", "model/iges" },
    { "img",  "application/octet-stream" },
    { "ini",  "text/plain; charset=utf-8" },
    { "iso",  "application/octet-stream" },
    { "jar",  "application/java-archive" },
    { "java", "text/x-java-source" },
    { "jl", "text/x-julia" },
    { "jp2", "image/jp2" },
    { "jpeg", "image/jpeg" },
    { "jpg",  "image/jpeg" },
    { "js",   "application/javascript; charset=utf-8" },
    { "json", "application/json; charset=utf-8" },
    { "jxl", "image/jxl" },
    { "kbd" , "text/plain; charset=utf-8" },
    { "kt", "text/x-kotlin" },
    { "kts", "text/x-kotlin" },
    { "lock", "text/plain; charset=utf-8" },
    { "log",  "text/plain; charset=utf-8" },
    { "lvl" , "application/gzip" },
    { "lz",   "application/x-lzip" },
    { "lz4", "application/x-lz4" },
    { "lzma", "application/x-lzma" },
    { "m2ts", "video/mp2t" },
    { "m3u", "audio/x-mpegurl" },
    { "m3u8", "application/vnd.apple.mpegurl" },
    { "m4" , "application/x-m4" },
    { "m4a",  "audio/mp4" },
    { "m4v", "video/x-m4v" },
    { "manifest", "text/cache-manifest" },
    { "mat", "application/x-matlab-data" },
    { "md",   "text/markdown; charset=utf-8" },
    { "mdb", "application/x-msaccess" },
    { "mdx", "text/x-markdown" },
    { "mid", "audio/midi" },
    { "midi", "audio/midi" },
    { "mk" , "text/x-makefile" },
    { "mka", "audio/x-matroska" },
    { "mkv",  "video/x-matroska" },
    { "mml", "text/mathml" },
    { "mobi", "application/x-mobipocket-ebook" },
    { "mov",  "video/quicktime" },
    { "mp3",  "audio/mpeg" },
    { "mp4",  "video/mp4" },
    { "mpeg", "video/mpeg" },
    { "mpg", "video/mpeg" },
    { "mps" , "application/octet-stream" },
    { "msi", "application/x-msdownload" },
    { "msp", "application/octet-stream" },
    { "msu", "application/octet-stream" },
    { "mts", "video/mp2t" },
    { "nc", "application/x-netcdf" },
    { "ndjson", "application/x-ndjson" },
    { "nes", "application/x-nes-rom" },
    { "nfo", "text/x-nfo" },
    { "nim", "text/x-nim" },
    { "nix" , "application/octet-stream" },
    { "node", "application/octet-stream" },
    { "npy", "application/octet-stream" },
    { "npz", "application/octet-stream" },
    { "obj", "model/obj" },
    { "odg", "application/vnd.oasis.opendocument.graphics" },
    { "odp", "application/vnd.oasis.opendocument.presentation" },
    { "ods", "application/vnd.oasis.opendocument.spreadsheet" },
    { "odt" , "application/vnd.oasis.opendocument.text" },
    { "oga",  "audio/ogg" },
    { "ogg",  "audio/ogg" },
    { "ogv",  "video/ogg" },
    { "old" , "application/x-trash" },
    { "opus", "audio/opus" },
    { "otf" , "font/otf" },
    { "p12", "application/x-pkcs12" },
    { "parquet", "application/vnd.apache.parquet" },
    { "pas", "text/x-pascal" },
    { "patch" , "text/x-patch" },
    { "pdb" , "chemical/x-pdb" },
    { "pdf" , "application/pdf" },
    { "pem" , "application/x-x509-ca-cert" },
    { "pfa" , "application/x-font-type1" },
    { "pkg" , "application/x-xar" },
    { "png", "image/png" },
    { "properties" , "text/plain; charset=utf-8" }, 
    { "pub" , "application/vnd.ms-publisher" },
    { "pvdb" , "application/octet-stream" },
    { "py" , "text/x-python" },
    { "qcow" , "application/x-qemu-disk" },
    { "rar",  "application/vnd.rar" },
    { "rc" , "text/plain; charset=utf-8" },
    { "readme" , "text/x-readme; charset=utf-8" },
    { "rom" , "application/octet-stream" },
    { "rs",   "text/rust" },
    { "rtf",  "application/rtf" },
    { "rules" , "application/octet-stream" },
    { "scm" , "text/x-scheme" },
    { "sh",   "application/x-sh" },
    { "so" , "application/x-sharedlib" },
    { "sql" , "application/sql" },
    { "stl",  "model/stl" },
    { "subr" , "application/octet-stream" },
    { "svg",  "image/svg+xml; charset=utf-8" },
    { "swf",  "application/x-shockwave-flash" },
    { "tar",  "application/x-tar" },
    { "tgz",  "application/gzip" },
    { "tmp",  "application/octet-stream" },
    { "toml", "application/toml" },
    { "ttf" , "font/ttf" },
    { "txt",  "text/plain; charset=utf-8" },
    { "txz",  "application/x-xz" },
    { "ucl" , "text/plain; charset=utf-8" },
    { "vbox" , "application/xml; charset=utf-8" },
    { "vbox-prev" , "application/xml; charset=utf-8" },
    { "vdi" , "application/x-vdi-disk" },
    { "vhd" , "application/x-vhd-disk" },
    { "wasm" , "application/wasm" },
    { "wav",  "audio/wav" },
    { "webm", "video/webm" },
    { "webp", "image/webp" },
    { "woff", "font/woff" },
    { "woff2",  "font/woff2" },
    { "xdssc" , "application/dssc+xml; charset=utf-8" },
    { "xml",  "application/xml; charset=utf-8" },
    { "xz",   "application/x-xz" },
    { "yaml", "text/yaml; charset=utf-8" },
    { "yml",  "text/yaml; charset=utf-8" },
    { "zip",  "application/zip" },
    { NULL,   NULL }
};
int compare_mime(const void *a, const void *b) {
    const mime_type_t *m1 = (const mime_type_t *)a;
    const mime_type_t *m2 = (const mime_type_t *)b;
    return strcasecmp(m1->ext, m2->ext);
}

char *content_type(const char *filename) {
    const char *dot = strrchr(filename, '.');
    if (dot == NULL || dot == filename) {
        return "application/octet-stream";
    }
    mime_type_t key;
    key.ext = dot + 1;
    key.mime = NULL;
    size_t num_elements = (sizeof(mime_types) / sizeof(mime_types[0])) - 1;
    mime_type_t *found = bsearch(&key, mime_types, num_elements, 
                                 sizeof(mime_type_t), compare_mime);
    if (found != NULL) {
        return (char *)found->mime;
    }
    return "application/octet-stream";
}

void *handle_client(void *arg) {
    int client = (int)(intptr_t)arg;
    char request[4096];
    ssize_t n = read(client, request, sizeof(request) - 1);
    if (n <= 0) {
        close(client);
        goto cleanup;
    }
    request[n] = '\0';
    char root_dir[PATH_MAX];
    if (usermode) {
        realpath("www", root_dir);
    } else {
        realpath(defaultpath, root_dir);
    }
    char method[8], path[256];
    if (sscanf(request, "%7s %255s", method, path) != 2) {
        close(client);
        goto cleanup;
    }
    printf("%s %s\n", method, path);
    int ishead = 0;
    if (strcmp(method, "GET") != 0 && strcmp(method, "HEAD") != 0) {
    write(client, head405, strlen(head405));
    write(client, page405, strlen(page405));
    close(client);
    goto cleanup;
    }
    if (strcmp(method,"HEAD") == 0) ishead = 1;
    if (strcmp(path,"/about:server") == 0){
        char about[4096];
        snprintf(about, sizeof(about), 
            "<!DOCTYPE html>"
            "<html>"
            "<head><title>Rservd - Info</title>"
            "<meta charset=\"UTF-8\">"
            "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">"
            "<style>"
            "header{background: #0f0f0f;position: absolute;top: 0%%;left: 0%%;width: 100%%;height: 52px;box-shadow: 0 2px 1px #ff0000;display: flex;}"
            "body{background:#0f0f0f;background: linear-gradient(#0f0f0f, #272727);background-attachment: fixed;min-height: 100%%;padding-top: 54px;margin: 16px;align-content: center;}"
            ".label{padding: 4px;font-size: 32px;border: 1.5px #a4a4a457 solid;display: inline-block;border-radius: 2px;position: absolute;right: 8px;top: 4px;text-shadow: 0px 0px 7px #000000;color: #d9d9d9;background: #3A3A3A;font-family: 'title', Roboto, monospace;}"
            ".pane{position: relative;background: #00000000;left: 0;width: 96%%;min-height: 4em;transition:transform 0.3s ease;margin: 0.0625em 0.94em 0.0625em 0.94em;color: #FF4444;align-content: left;outline: #440000;border-top: 0.0625em #353535 solid;display: inline-block;}"
            ".pane h2{position: relative;z-index: 3;font-size: 2em;margin: 0.5em 0;padding: 0;left: 1em;font-family: monospace;text-align: left;}"
            ".textpane{position: relative;background: #00000000;left: 0%%;margin: 0 1.25em;color: #bbbbbb;font-size: 1.375em;font-family: monospace;text-align: left;outline: #440000;border-bottom: 0.125em #555555 solid;}"
            "h2 {position: relative;z-index: 3;align-self: right;text-align:right;margin-top: 0px;padding-top: 30px;color: #dbdbdb;font-family: monospace;}"
            ".blink{position: relative;z-index: 3;margin-top: 0px;font-family:monospace;animation: blink 1s infinite steps(1);}"
            "a{color: #ff1f1f;text-decoration: none;}"
            ".type{padding: 6px;margin: 2px;position: absolute;text-align: center;top: 4px;height: 30px;left: 64px;font-family: monospace;margin: 2px 2px 2px 0px;background-color: black;color: #FF4444;}"
            ".type h2{position: relative;z-index: 3;font-size: 30px;margin-top: 0px;padding: 0px;font-family:monospace;color: #FF4444;}"
            "@keyframes blink {0%% {filter: brightness(0);}50%% {filter: brightness(1);}100%% {filter: brightness(0);}}</style>"
            "</head>"
            "<body>"
            "<header>"
            "<div class=\"type\"><h2>/about:server<span id=\"blink\" class=\"blink\">_</span></h2></div>"
            "<h2 class=\"label\">Rservd</h2>"
            "</header>"
            "<div class=\"textpane\">Running system stats</div>"
            "<div class=\"pane\">"
            "<h2>Kernel - %s %s, btw</h2></div>"
            "<div class=\"pane\"><h2>Architecture - %s</h2></div>"
            "<div class=\"pane\"><h2>Rservd - %s</h2></div>"
            "<div class=\"textpane\">Served by <a>Rservd</a>, powered by <a>BSD-name</a><br>Rservd contact & bugtracker: <a href=\"mailto:kernelflare@gmail.com\">kernelflare@gmail.com</a>"
            "</div>"
            "</body>"
            "</html>\n""",
        buffer.sysname, buffer.release, buffer.machine, version);
        write(client, headOK, strlen(headOK));
        if (ishead == 0)write(client, about, strlen(about));
        close(client);
        goto cleanup;
    }
    else if (strcmp(path,"/about:blank") == 0){
        char about[128];
        snprintf(about, sizeof(about),
            "<html><head></head><body></body></html>\n""");
        write(client, headOK, strlen(headOK));
        if (ishead == 0)write(client, about, strlen(about));
        close(client);
        goto cleanup;
    }
    else if (strcmp(path,"/about:test") == 0){
        char about[196];
        snprintf(about, sizeof(about), 
            "<html><head></head><body><h1>Rservd test, btw</h1></body></html>\n""");
        write(client, headOK, strlen(headOK));
        if (ishead == 0)write(client, about, strlen(about));
        close(client);
        goto cleanup;
    }
    else {
        if(strstr(path, ".." ) != NULL || strstr(path, "%2e%2e" )){
            write(client, head403, strlen(head403));
            if (ishead == 0)write(client, page403, strlen(page403));
            close(client);
            goto cleanup;
        }
        char filename[512];
        char *target = path;
        size_t len = strlen(path);
        if (len > 0 && path[len - 1] == '/') {
            const char *defaults[] = {"index.html", "index.htm", NULL};
            static char new_target[1024];
            for (int i = 0; defaults[i] != NULL; i++) {
                char temp_path[1024];
                if (usermode == 0) snprintf(temp_path, sizeof(temp_path), "%s%s%s", defaultpath, path, defaults[i]);
                else snprintf(temp_path, sizeof(temp_path), "www%s%s", path, defaults[i]);
                if (access(temp_path, F_OK) == 0) {
                    snprintf(new_target, sizeof(new_target), "%s%s", path, defaults[i]);
                    target = new_target;
                    break;
                }
            }
        }
        if(usermode == 0)snprintf(filename, sizeof(filename),"%s%s",defaultpath, target);
        else snprintf(filename, sizeof(filename), "www%s", target);
        char resolved_path[PATH_MAX];
        struct stat info;
        int file = -1;
        if (realpath(filename, resolved_path) == NULL || (file = open(resolved_path, O_RDONLY | O_NOFOLLOW)) < 0){
            write(client, head404, strlen(head404));
            if (ishead == 0)write(client, page404, strlen(page404));
            close(client);
            goto cleanup;
        }
        if (strncmp(resolved_path, root_dir, strlen(root_dir)) != 0) {
            close(file);
            write(client, head403, strlen(head403));
            if (ishead == 0)write(client, page403, strlen(page403));
            close(client);
            goto cleanup;
        }
        fstat(file, &info);
        if (S_ISDIR(info.st_mode)) {
            close(file);
            char *pageheader = "<!DOCTYPE html><html>"
                "<head>"
                "<title>Rservd</title>"
                "<meta charset=\"UTF-8\">"
                "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">"
                "<style>"
                ".pane{position: relative;background: #00000000;left: 0;width: 96%;min-height: 1em;transition:transform 0.3s ease;margin: 0.0625em 0.94em 0.0625em 0.94em;color: #FF4444;align-content: left;outline: #440000;border-top: 0.0625em #353535 solid;display: inline-block;}"
                ".pane h2{position: relative;z-index: 3;font-size: 1em;margin: 0.5em 0;padding: 0;left: 0.1em;font-family: monospace;text-align: left;}"
                ".textpane{position: relative;background: #00000000;left: 0%;margin: 0 1.25em;color: #bbbbbb;font-size: 1.375em;font-family: monospace;text-align: left;outline: #440000;border-bottom: 0.125em #555555 solid;}"
                "h2 {position: relative;z-index: 3;align-self: right;text-align:right;margin-top: 0px;padding-top: 30px;color: #dbdbdb;font-family: monospace;}"
                "@keyframes blink {"
                "0% {filter: brightness(0);}"
                "50% {filter: brightness(1);}"
                "100% {filter: brightness(0);}"
                "}"
                "</style>"
                "</head>"
                "<body style=\"background:#0f0f0f;background:linear-gradient(#0f0f0f, #272727);background-attachment: fixed;min-height: 100%;padding-top: 54px;margin: 16px;align-content: center;\">"
                "<header style=\"background: #0f0f0f;position: absolute;top: 0%;left: 0%;width: 100%;height: 52px;box-shadow: 0 2px 1px #ff0000;display: flex;\">"
                "<div style=\"padding: 6px;margin: 2px;position: absolute;text-align: center;top: 4px;height: 2em;left: 2em;font-family: monospace;margin: 2px 2px 2px 0px;background-color: black;color: #FF4444;\">"
                "<h2 style=\"position: relative;z-index: 3;font-size: 2.5em;margin-top: 0px;padding: 0px;font-family:monospace;color: #FF4444;\">/AutoIndex<span style=\"position: relative;z-index: 3;margin-top: 0px;font-family:monospace;animation: blink 1s infinite steps(1);\">_</span></h2>"
                "</div>"
                "<h2 style=\"padding: 4px;font-size: 2em;border: 1.5px #a4a4a457 solid;display: inline-block;border-radius: 2px;position: absolute;right: 1em;top: 4px;text-shadow: 0px 0px 7px #000000;color: #d9d9d9;background: #3A3A3A;font-family: 'title', Roboto, monospace;\">Rservd</h2>"
                "</header>"
                "<div style=\"display: grid;grid-template-columns: repeat(auto-fit, minmax(12em, 1fr));gap: 0.6em;width: auto;position: relative;background: #00000000;left: 0%;margin: 20px 20px 0 0;color: #bbbbbb;font-size: 22px;font-family: Roboto;text-align: left;outline: #440000;border-bottom: 2px #555555 solid;padding-bottom:1em;\">";
            write(client, headOK, strlen(headOK));
            if (ishead == 0){write(client, pageheader, strlen(pageheader));
                DIR *dir = opendir(filename);
                if (dir) {
                    struct dirent *entry;
                    while ((entry = readdir(dir)) != NULL) {
                        int is_dot = (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0);
                        char link[1024];
                        const char *slash = (path[strlen(path) - 1] == '/') ? "" : "/";
                            snprintf(link, sizeof(link), 
                                "<a href=\"%s%s%s\" %s style=\"text-decoration: none; color: inherit; display: block;\">"
                                        "    <div class=\"pane\">"
                                        "        <h2>%s</h2>"
                                        "    </div>"
                                        "</a>", 
                        path, slash, entry->d_name, is_dot ? "rel=\"nofollow\"" : "", entry->d_name);
                        write(client, link, strlen(link));
                    }
                    closedir(dir);
                }
                char *footer = 
                "        </div>"
                "        <br>"
                "        <div class=\"textpane\">Served using <a>Rservd</a></div>"
                "    </body>"
                "</html>\n";
            write(client, footer, strlen(footer));}
            close(client);
            goto cleanup;
        }
        if(!S_ISREG(info.st_mode)){
            close(file);
            write(client, head404, strlen(head404));
            if (ishead == 0)write(client, page404, strlen(page404));
            close(client);
            goto cleanup;
        }
    char superheader[512];
    snprintf(superheader, sizeof(superheader),
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %ld\r\n"
        "Server: rservd 16 (Alpha)\r\n"
        "Connection: close\r\n"
        "\r\n",
        content_type(filename), (long)info.st_size);
    write(client, superheader, strlen(superheader));
    if(ishead == 0){
        #if defined(__FreeBSD__)
        off_t sent_bytes = 0;
        off_t offset = 0;
        int ret;
        while (offset < info.st_size) {
            ret = sendfile(file, client, offset, info.st_size - offset, NULL, &sent_bytes, 0);
            if (ret == -1) {
                break; 
            }
            if (sent_bytes == 0) {
                break;
            }
            offset += sent_bytes;
        }
        #else
        char buffer[8192];
        ssize_t count;
        while((count = read(file, buffer, sizeof(buffer))) > 0){
            if (write(client, buffer, count) < 0) {
                break;
            }
        }
        #endif
    }
    close(file);
    close(client);
    goto cleanup;
    }
    cleanup:
    pthread_mutex_lock(&thread_mutex);
    active_threads--;
    pthread_mutex_unlock(&thread_mutex);
    return NULL;
}

int main(int argc, char *argv[]){
    if (uname(&buffer) != 0) {
        perror("bname: uname failed");
        return 1;
    }
    int opts;
    int verbose = 0;
    int port = 0;
    int backlog = 0;
    int max_threads = 10;
    while((opts = getopt(argc, argv, "p:vb:ut:")) != -1){
        switch (opts) {
            case 'v':
                verbose = 1;
                break;
            case 'p':
                port = atoi(optarg);
                break;
            case 'b':
                backlog = atoi(optarg);
                break;
            case 'u':
                usermode = 1;
                break;
            case 't':
                max_threads = atoi(optarg);
                if (max_threads <= 0) max_threads = 1;
                break;
            default:
                err(
                    "usage: rservd -vu -p [port] -b [backlog] -t [threads]\n"
                    "   -p  port    Port number to bind the server to.\n"
                    "   -v          Enable verbose output mode.\n"
                    "   -b  backlog Maximum lenght to which the queue of pending.\n"
                    "   -u          enables user mode hosting in ./www dir\n"
                    "               if not enabled, uses /etc/rserv/www.\n"
                    "   -t  threads Changes max threads count.");
                exit(1);
        }
    }

    int server = socket(AF_INET, SOCK_STREAM, 0);

    if (server < 0) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;

    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    if (usermode == 1) {
        ver("option -u was set, serving ./www directory", verbose);
         if(access("www", F_OK)!= 0) err("Couldn't find ./www dir");
    }

    if (port == 0) {
        address.sin_port = htons(8080);
        war("option -p was unset, using default port - :8080", verbose);
    }

    else {
        address.sin_port = htons(port);
        printf("rservd: using port - :%d (%d)\n", port, address.sin_port);
    }

    if (backlog == 0){
        backlog = 10;
        war("option -b was unset, using default length - 10", verbose);
    }

    else printf("rservd: using backlog length - %d\n", backlog);

    if (bind(server, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind");
        exit(1);
    }

    if (usermode == 0){
        pathgen();
        if (getuid() == 0) {
            if (drop_privileges("www") != 0) err("Failed to drop privileges. Running as root.");
        } else printf("rservd: running as non-root user, skipping privilege drop.\n");
    } else {
        printf("rservd: user mode enabled, serving ./www directory\n");
        if (access("www", F_OK) != 0) war("warning: ./www directory not found. All requests (excl: /about:server, /about:test, /about:blank and all pages with '..' pattern) will return 404.", verbose);
    }

    if (listen(server, backlog) < 0){
        perror("listen");
        exit(1);
    }

    while(1){
    int client = accept(server, NULL, NULL);
    if (client < 0){
        perror("accept");
        continue;
    }

    pthread_mutex_lock(&thread_mutex);

    if (active_threads >= max_threads) {
        pthread_mutex_unlock(&thread_mutex);
        write(client, head503, strlen(head503));
        write(client, page503, strlen(page503));
        close(client);
        
            war("max threads reached, dropping client",1);
            continue;
        }

        active_threads++;
        pthread_mutex_unlock(&thread_mutex);

        if (verbose) printf("rservd: client fd %d (threads: %d/%d)\n", client, active_threads, max_threads);

        pthread_t thread;
        if (pthread_create(&thread, NULL, handle_client, (void *)(intptr_t)client) != 0) {
            perror("pthread_create");
            close(client);
        
            pthread_mutex_lock(&thread_mutex);
            active_threads--;
            pthread_mutex_unlock(&thread_mutex);
        } else {
            pthread_detach(thread);
        }
    }
    if (verbose == 1) printf("rservd_v: socket fd %d\n", server);
    return 0;
}
