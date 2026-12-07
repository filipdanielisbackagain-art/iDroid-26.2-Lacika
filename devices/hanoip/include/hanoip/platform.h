#ifndef IDROID_HANOIP_PLATFORM_H
#define IDROID_HANOIP_PLATFORM_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define HANOIP_PLATFORM_NAME       "Motorola Moto G60"
#define HANOIP_PLATFORM_CODENAME  "hanoip"
#define HANOIP_SOC_NAME           "Qualcomm SM7150"
#define HANOIP_GPU_NAME           "Qualcomm Adreno 618"

/*
 * These values describe research status, not detected hardware state.
 * A feature must not be marked available until its implementation is
 * present and has been tested on the target hardware.
 */
enum hanoip_feature_status {
    HANOIP_FEATURE_UNKNOWN = 0,
    HANOIP_FEATURE_RESEARCH,
    HANOIP_FEATURE_IMPLEMENTED,
    HANOIP_FEATURE_TESTED
};

struct hanoip_platform_info {
    const char *name;
    const char *codename;
    const char *soc;
    const char *gpu;
    uint32_t architecture_bits;
    enum hanoip_feature_status interrupt_controller;
    enum hanoip_feature_status timer;
    enum hanoip_feature_status memory_map;
    enum hanoip_feature_status display;
    enum hanoip_feature_status storage;
};

const struct hanoip_platform_info *hanoip_platform_get_info(void);

#ifdef __cplusplus
}
#endif

#endif /* IDROID_HANOIP_PLATFORM_H */
