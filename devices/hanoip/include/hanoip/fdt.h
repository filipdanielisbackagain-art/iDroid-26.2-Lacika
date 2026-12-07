#ifndef IDROID_HANOIP_FDT_H
#define IDROID_HANOIP_FDT_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define HANOIP_FDT_MAGIC       0xD00DFEEDu
#define HANOIP_FDT_HEADER_SIZE 40u

enum hanoip_fdt_result {
    HANOIP_FDT_OK = 0,
    HANOIP_FDT_ERR_NULL,
    HANOIP_FDT_ERR_TOO_SMALL,
    HANOIP_FDT_ERR_BAD_MAGIC,
    HANOIP_FDT_ERR_BAD_TOTAL_SIZE,
    HANOIP_FDT_ERR_BAD_VERSION,
    HANOIP_FDT_ERR_BLOCK_BOUNDS,
    HANOIP_FDT_ERR_BLOCK_ALIGNMENT
};

struct hanoip_fdt_header {
    uint32_t total_size;
    uint32_t structure_offset;
    uint32_t strings_offset;
    uint32_t reserve_map_offset;
    uint32_t version;
    uint32_t last_compatible_version;
    uint32_t boot_cpuid_phys;
    uint32_t strings_size;
    uint32_t structure_size;
};

/*
 * Validate and decode only the standard Devicetree (FDT) header.
 * 'blob_size' is the actual accessible byte count supplied by the caller.
 * This function does not walk nodes or convert FDT into Apple's XNU tree.
 */
enum hanoip_fdt_result
hanoip_fdt_read_header(const void *blob,
                       size_t blob_size,
                       struct hanoip_fdt_header *out);

#ifdef __cplusplus
}
#endif

#endif /* IDROID_HANOIP_FDT_H */
