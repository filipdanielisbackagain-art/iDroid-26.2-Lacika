#include "hanoip/fdt.h"

static uint32_t
read_be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) |
           ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  |
           (uint32_t)p[3];
}

static int
range_fits(uint32_t offset, uint32_t length, uint32_t total)
{
    return offset <= total && length <= (total - offset);
}

enum hanoip_fdt_result
hanoip_fdt_read_header(const void *blob,
                       size_t blob_size,
                       struct hanoip_fdt_header *out)
{
    const uint8_t *bytes = (const uint8_t *)blob;
    uint32_t magic;
    uint32_t total;
    uint32_t struct_off;
    uint32_t strings_off;
    uint32_t reserve_off;
    uint32_t version;
    uint32_t last_compat;
    uint32_t strings_size;
    uint32_t struct_size;

    if (blob == NULL || out == NULL)
        return HANOIP_FDT_ERR_NULL;

    if (blob_size < HANOIP_FDT_HEADER_SIZE)
        return HANOIP_FDT_ERR_TOO_SMALL;

    magic       = read_be32(bytes + 0);
    total       = read_be32(bytes + 4);
    struct_off  = read_be32(bytes + 8);
    strings_off = read_be32(bytes + 12);
    reserve_off = read_be32(bytes + 16);
    version     = read_be32(bytes + 20);
    last_compat = read_be32(bytes + 24);
    /* boot_cpuid_phys is at byte offset 28. */
    strings_size = read_be32(bytes + 32);
    struct_size  = read_be32(bytes + 36);

    if (magic != HANOIP_FDT_MAGIC)
        return HANOIP_FDT_ERR_BAD_MAGIC;

    if (total < HANOIP_FDT_HEADER_SIZE || (size_t)total > blob_size)
        return HANOIP_FDT_ERR_BAD_TOTAL_SIZE;

    /* This first implementation requires the 40-byte version-17 header. */
    if (version < 17U || last_compat > version || last_compat > 17U)
        return HANOIP_FDT_ERR_BAD_VERSION;

    if (!range_fits(struct_off, struct_size, total) ||
        !range_fits(strings_off, strings_size, total) ||
        !range_fits(reserve_off, 16U, total))
        return HANOIP_FDT_ERR_BLOCK_BOUNDS;

    if ((struct_off & 3U) != 0U || (reserve_off & 7U) != 0U)
        return HANOIP_FDT_ERR_BLOCK_ALIGNMENT;

    out->total_size = total;
    out->structure_offset = struct_off;
    out->strings_offset = strings_off;
    out->reserve_map_offset = reserve_off;
    out->version = version;
    out->last_compatible_version = last_compat;
    out->boot_cpuid_phys = read_be32(bytes + 28);
    out->strings_size = strings_size;
    out->structure_size = struct_size;

    return HANOIP_FDT_OK;
}
