#include "hanoip/platform.h"

/*
 * Initial static platform descriptor.
 *
 * This is identification/configuration data only. It does not probe the
 * device, initialize the SM7150, configure the MMU, or provide drivers.
 * Keep unimplemented hardware features explicitly marked as unknown.
 */
static const struct hanoip_platform_info g_hanoip_platform = {
    .name = HANOIP_PLATFORM_NAME,
    .codename = HANOIP_PLATFORM_CODENAME,
    .soc = HANOIP_SOC_NAME,
    .gpu = HANOIP_GPU_NAME,
    .architecture_bits = 64U,
    .interrupt_controller = HANOIP_FEATURE_UNKNOWN,
    .timer = HANOIP_FEATURE_UNKNOWN,
    .memory_map = HANOIP_FEATURE_UNKNOWN,
    .display = HANOIP_FEATURE_UNKNOWN,
    .storage = HANOIP_FEATURE_UNKNOWN
};

const struct hanoip_platform_info *
hanoip_platform_get_info(void)
{
    return &g_hanoip_platform;
}
