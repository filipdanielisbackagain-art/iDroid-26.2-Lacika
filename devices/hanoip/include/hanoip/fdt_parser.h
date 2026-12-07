#ifndef IDROID_HANOIP_FDT_PARSER_H
#define IDROID_HANOIP_FDT_PARSER_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#include "hanoip/fdt.h"
#define HANOIP_FDT_MAX_DEPTH 64U
enum hanoip_fdt_parse_result {
 HANOIP_FDT_PARSE_OK=0, HANOIP_FDT_PARSE_ERR_HEADER,
 HANOIP_FDT_PARSE_ERR_BLOCK_LAYOUT, HANOIP_FDT_PARSE_ERR_RESERVE_MAP,
 HANOIP_FDT_PARSE_ERR_BAD_TOKEN, HANOIP_FDT_PARSE_ERR_BAD_NODE_NAME,
 HANOIP_FDT_PARSE_ERR_BAD_PROPERTY, HANOIP_FDT_PARSE_ERR_BAD_PROPERTY_NAME,
 HANOIP_FDT_PARSE_ERR_BAD_DEPTH, HANOIP_FDT_PARSE_ERR_BAD_TREE,
 HANOIP_FDT_PARSE_ERR_CALLBACK
};
/* Callback strings and values point into the caller-owned DTB buffer. */
struct hanoip_fdt_callbacks {
 int (*begin_node)(void *,const char *,unsigned int);
 int (*property)(void *,const char *,const char *,const void *,uint32_t,unsigned int);
 int (*end_node)(void *,const char *,unsigned int);
 int (*reservation)(void *,uint64_t,uint64_t);
};
/* No allocation. blob must be a readable buffer of blob_size bytes. */
enum hanoip_fdt_parse_result
hanoip_fdt_parse(const void *,size_t,const struct hanoip_fdt_callbacks *,void *);
#ifdef __cplusplus
}
#endif
#endif
