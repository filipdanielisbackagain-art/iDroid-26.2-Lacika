#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "hanoip/fdt.h"

static void
put_be32(uint8_t *p, uint32_t value)
{
    p[0] = (uint8_t)(value >> 24);
    p[1] = (uint8_t)(value >> 16);
    p[2] = (uint8_t)(value >> 8);
    p[3] = (uint8_t)value;
}

static void
make_valid_v17_header(uint8_t blob[64])
{
    memset(blob, 0, 64);
    put_be32(blob + 0, HANOIP_FDT_MAGIC);
    put_be32(blob + 4, 64);  /* totalsize */
    put_be32(blob + 8, 40);  /* structure block */
    put_be32(blob + 12, 44); /* strings block */
    put_be32(blob + 16, 48); /* reservation map */
    put_be32(blob + 20, 17); /* version */
    put_be32(blob + 24, 16); /* last compatible version */
    put_be32(blob + 28, 0);  /* boot CPU */
    put_be32(blob + 32, 0);  /* strings size */
    put_be32(blob + 36, 4);  /* structure size */
}

int
main(void)
{
    uint8_t blob[64];
    struct hanoip_fdt_header header;

    make_valid_v17_header(blob);
    assert(hanoip_fdt_read_header(blob, sizeof(blob), &header) ==
           HANOIP_FDT_OK);
    assert(header.total_size == 64);
    assert(header.version == 17);
    assert(header.structure_offset == 40);
    assert(header.structure_size == 4);

    assert(hanoip_fdt_read_header(NULL, sizeof(blob), &header) ==
           HANOIP_FDT_ERR_NULL);
    assert(hanoip_fdt_read_header(blob, 12, &header) ==
           HANOIP_FDT_ERR_TOO_SMALL);

    blob[0] = 0;
    assert(hanoip_fdt_read_header(blob, sizeof(blob), &header) ==
           HANOIP_FDT_ERR_BAD_MAGIC);

    make_valid_v17_header(blob);
    put_be32(blob + 20, 16);
    assert(hanoip_fdt_read_header(blob, sizeof(blob), &header) ==
           HANOIP_FDT_ERR_BAD_VERSION);

    make_valid_v17_header(blob);
    put_be32(blob + 8, 0xFFFFFFFCu);
    assert(hanoip_fdt_read_header(blob, sizeof(blob), &header) ==
           HANOIP_FDT_ERR_BLOCK_BOUNDS);

    puts("hanoip FDT header tests: PASS");
    return 0;
}
