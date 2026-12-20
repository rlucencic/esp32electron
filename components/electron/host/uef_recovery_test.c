/*
 * uef_recovery_test.c: verify UEF loader rejects truncated chunks and bad
 * gzip CRCs cleanly, and accepts a valid image after failure.
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>
#include "uef.h"

static int s_checks, s_failed;

static void check(bool ok, const char *name)
{
    s_checks++;
    if (!ok) {
        s_failed++;
        fprintf(stderr, "FAIL: %s\n", name);
    }
}

static void write_file(const char *path, const uint8_t *data, size_t n)
{
    FILE *f = fopen(path, "wb");
    if (f) {
        fwrite(data, 1, n, f);
        fclose(f);
    }
}

int main(void)
{
    /* Minimal valid UEF: 12-byte header + 1 chunk (0x0100, len 2, data {0xAA, 0x55}) */
    const uint8_t good_uef[] = {
        'U','E','F',' ','F','i','l','e','!',0, 10, 0,
        0x00, 0x01, 0x02, 0x00, 0x00, 0x00, 0xAA, 0x55,
    };
    /* Truncated chunk: claims length 10 but only 2 bytes follow */
    uint8_t trunc_uef[sizeof(good_uef)];
    memcpy(trunc_uef, good_uef, sizeof(good_uef));
    trunc_uef[14] = 10;

    /* Valid gzip-compressed UEF, plus a copy with corrupted CRC32 */
    uint8_t gz_good[128];
    z_stream zs = { 0 };
    deflateInit2(&zs, Z_DEFAULT_COMPRESSION, Z_DEFLATED, 15 + 16, 8, Z_DEFAULT_STRATEGY);
    zs.next_in = (Bytef *)good_uef;
    zs.avail_in = sizeof(good_uef);
    zs.next_out = gz_good;
    zs.avail_out = sizeof(gz_good);
    deflate(&zs, Z_FINISH);
    size_t gz_len = zs.total_out;
    deflateEnd(&zs);

    uint8_t gz_badcrc[128];
    memcpy(gz_badcrc, gz_good, gz_len);
    gz_badcrc[gz_len - 8] ^= 0xFF; /* corrupt gzip CRC32 */

    write_file("/tmp/elk_good.uef", good_uef, sizeof(good_uef));
    write_file("/tmp/elk_trunc.uef", trunc_uef, sizeof(trunc_uef));
    write_file("/tmp/elk_gz_good.uef", gz_good, gz_len);
    write_file("/tmp/elk_gz_badcrc.uef", gz_badcrc, gz_len);

    size_t sz = 0;
    bool comp = false;
    uint8_t *img = uef_load("/tmp/elk_good.uef", &sz, &comp);
    check(img != NULL && sz == sizeof(good_uef) && !comp, "valid uncompressed UEF loads");
    free(img);

    img = uef_load("/tmp/elk_trunc.uef", &sz, &comp);
    check(img == NULL, "truncated chunk UEF rejected");

    img = uef_load("/tmp/elk_gz_badcrc.uef", &sz, &comp);
    check(img == NULL, "bad gzip CRC UEF rejected");

    img = uef_load("/tmp/elk_gz_good.uef", &sz, &comp);
    check(img != NULL && sz == sizeof(good_uef) && comp && memcmp(img, good_uef, sizeof(good_uef)) == 0,
          "valid gzipped UEF loads cleanly after failures");
    free(img);

    remove("/tmp/elk_good.uef");
    remove("/tmp/elk_trunc.uef");
    remove("/tmp/elk_gz_good.uef");
    remove("/tmp/elk_gz_badcrc.uef");

    printf("uef_recovery_test  %d checks, %d failed\n", s_checks, s_failed);
    return s_failed ? 1 : 0;
}
