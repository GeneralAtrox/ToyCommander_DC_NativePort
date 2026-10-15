/* Read-only access to a Dreamcast GD-ROM image: a .gdi or a Redump .cue with raw 2352-byte Mode 1 tracks.
 *
 * The game's files are in the high-density area, whose first data track starts at LBA 45000. IP.BIN is its first
 * 16 sectors (the boot file name is at offset 0x60); the ISO 9660 primary volume descriptor is at LBA 45016 and its
 * directory records hold absolute LBAs. A raw sector is a 16-byte header, then 2048 bytes of data. Redump images
 * keep a 225-sector pregap at the start of every HD track after the first (the INDEX 01 offset of the .cue). */
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"

#define HD_LBA 45000u
#define RAW 2352u
#define DATA 2048u
#define HEAD 16u
#define MAX_TRACKS 32

typedef struct {
    u32 lba;   /* the track's first data sector */
    long long offset; /* byte offset of that sector in its file */
    char path[512];
} Track;

struct PortDisc {
    Track t[MAX_TRACKS];
    int n;
};

static void dir_of(const char *path, char *out, size_t cap)
{
    strncpy_s(out, cap, path, _TRUNCATE);
    char *s = strrchr(out, '/'), *b = strrchr(out, '\\');
    if (b > s) s = b;
    if (s) s[1] = 0;
    else out[0] = 0;
}

static long long file_size(const char *path)
{
    FILE *f = NULL;
    if (fopen_s(&f, path, "rb") != 0 || !f) return -1;
    _fseeki64(f, 0, SEEK_END);
    long long n = _ftelli64(f);
    fclose(f);
    return n;
}

static void add_track(PortDisc *d, const char *dir, const char *name, u32 lba, long long offset)
{
    if (d->n >= MAX_TRACKS) return;
    Track *t = &d->t[d->n++];
    t->lba = lba;
    t->offset = offset;
    if (strchr(name, ':') || name[0] == '/' || name[0] == '\\') strncpy_s(t->path, sizeof t->path, name, _TRUNCATE);
    else _snprintf_s(t->path, sizeof t->path, _TRUNCATE, "%s%s", dir, name);
}

/* .gdi: a count line, then "number lba type sector_size file offset" (file may be quoted). */
static void parse_gdi(PortDisc *d, FILE *f, const char *dir)
{
    char line[1024], name[512];
    unsigned num, lba, type, size;
    long long off;
    fgets(line, sizeof line, f);
    while (fgets(line, sizeof line, f)) {
        char *p = line;
        if (sscanf_s(p, "%u %u %u %u", &num, &lba, &type, &size) != 4) continue;
        for (int k = 0; k < 4; k++) {
            while (isspace((unsigned char)*p)) p++;
            while (*p && !isspace((unsigned char)*p)) p++;
        }
        while (isspace((unsigned char)*p)) p++;
        char *end = *p == '"' ? strchr(++p, '"') : p + strcspn(p, " \t\r\n");
        if (!end) continue;
        size_t len = (size_t)(end - p) < sizeof name - 1 ? (size_t)(end - p) : sizeof name - 1;
        memcpy(name, p, len);
        name[len] = 0;
        off = _atoi64(*end == '"' ? end + 1 : end);
        if (type == 4 && lba >= HD_LBA && size == RAW) add_track(d, dir, name, lba, off);
    }
}

/* Redump .cue: one FILE per track; the HD area's first file starts at LBA 45000 and later files follow it. */
static void parse_cue(PortDisc *d, FILE *f, const char *dir)
{
    char line[1024], file[512] = "", path[1024];
    unsigned track = 0, mm, ss, ff;
    int data = 0;
    u32 file_lba = HD_LBA;
    long long prev_size = -1;
    while (fgets(line, sizeof line, f)) {
        char *p = line;
        while (isspace((unsigned char)*p)) p++;
        if (!strncmp(p, "FILE \"", 6)) {
            char *q = strchr(p + 6, '"');
            if (!q) continue;
            if (track >= 3 && prev_size >= 0) file_lba += (u32)(prev_size / RAW);
            *q = 0;
            strncpy_s(file, sizeof file, p + 6, _TRUNCATE);
        } else if (sscanf_s(p, "TRACK %u", &track) == 1) {
            data = strstr(p, "MODE1") != NULL;
        } else if (sscanf_s(p, "INDEX 01 %u:%u:%u", &mm, &ss, &ff) == 3 && track >= 3) {
            u32 idx = (mm * 60 + ss) * 75 + ff;
            _snprintf_s(path, sizeof path, _TRUNCATE, "%s%s", dir, file);
            prev_size = file_size(path);
            if (data) add_track(d, dir, file, file_lba + idx, (long long)idx * RAW);
        }
    }
}

PortDisc *disc_open(const char *path)
{
    PortDisc *d = (PortDisc *)calloc(1, sizeof *d);
    FILE *f = NULL;
    char dir[512];
    if (!d || fopen_s(&f, path, "r") != 0 || !f) {
        free(d);
        return NULL;
    }
    dir_of(path, dir, sizeof dir);
    size_t n = strlen(path);
    if (n > 4 && !_stricmp(path + n - 4, ".gdi")) parse_gdi(d, f, dir);
    else parse_cue(d, f, dir);
    fclose(f);
    if (!d->n) {
        port_log("disc: no high-density data track in %s\n", path);
        free(d);
        return NULL;
    }
    return d;
}

void disc_close(PortDisc *d) { free(d); }

static int read_sectors(PortDisc *d, u32 lba, u32 count, u8 *out)
{
    for (u32 k = 0; k < count; k++, lba++) {
        const Track *t = NULL;
        for (int i = d->n - 1; i >= 0 && !t; i--)
            if (lba >= d->t[i].lba) t = &d->t[i];
        if (!t) return 0;
        FILE *f = NULL;
        u8 raw[RAW];
        if (fopen_s(&f, t->path, "rb") != 0 || !f) return 0;
        _fseeki64(f, t->offset + (long long)(lba - t->lba) * RAW, SEEK_SET);
        size_t got = fread(raw, 1, RAW, f);
        fclose(f);
        if (got != RAW || raw[0] != 0 || raw[1] != 0xff || raw[11] != 0 || raw[15] != 1) return 0;
        memcpy(out + (size_t)k * DATA, raw + HEAD, DATA);
    }
    return 1;
}

int disc_boot_name(PortDisc *d, char *out, int cap)
{
    u8 ip[DATA];
    if (cap < 2 || !read_sectors(d, HD_LBA, 1, ip)) return 0;
    int n = 0;
    for (int i = 0x60; i < 0x70 && ip[i] > ' ' && n < cap - 1; i++) out[n++] = (char)ip[i];
    out[n] = 0;
    return n > 0;
}

static u32 le32(const u8 *p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((u32)p[3] << 24); }

/* Finds name (one path component, case-insensitive, ";1" ignored) in the directory at lba/size. */
static int find_entry(PortDisc *d, u32 lba, u32 size, const char *name, size_t len, u32 *elba, u32 *esize)
{
    u32 sectors = (size + DATA - 1) / DATA;
    u8 *buf = (u8 *)malloc((size_t)sectors * DATA);
    int found = 0;
    if (!buf || !read_sectors(d, lba, sectors, buf)) {
        free(buf);
        return 0;
    }
    for (u32 i = 0; i < size && !found;) {
        u32 n = buf[i];
        if (!n) {
            i = (i / DATA + 1) * DATA;
            continue;
        }
        const u8 *r = buf + i;
        u32 nl = r[32];
        const char *rn = (const char *)r + 33;
        u32 base = 0;
        while (base < nl && rn[base] != ';') base++;
        if (base == len && !_strnicmp(rn, name, len)) {
            *elba = le32(r + 2);
            *esize = le32(r + 10);
            found = 1;
        }
        i += n;
    }
    free(buf);
    return found;
}

u8 *disc_read_file(PortDisc *d, const char *path, u32 *size_out)
{
    u8 pvd[DATA];
    if (!read_sectors(d, HD_LBA + 16, 1, pvd) || memcmp(pvd + 1, "CD001", 5)) return NULL;
    u32 lba = le32(pvd + 156 + 2), size = le32(pvd + 156 + 10);
    for (const char *p = path; *p;) {
        size_t len = strcspn(p, "/");
        if (!find_entry(d, lba, size, p, len, &lba, &size)) return NULL;
        p += len;
        if (*p == '/') p++;
    }
    u32 sectors = (size + DATA - 1) / DATA;
    u8 *buf = (u8 *)malloc((size_t)sectors * DATA + 1);
    if (!buf || !read_sectors(d, lba, sectors, buf)) {
        free(buf);
        return NULL;
    }
    *size_out = size;
    return buf;
}
