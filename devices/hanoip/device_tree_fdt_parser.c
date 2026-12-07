#include "hanoip/fdt_parser.h"
#define FDT_BEGIN_NODE 1U
#define FDT_END_NODE 2U
#define FDT_PROP 3U
#define FDT_NOP 4U
#define FDT_END 9U
struct frame { const char *name; int child; };
static uint32_t be32(const uint8_t *p) {
 return ((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|p[3];
}
static uint64_t be64(const uint8_t *p) { return ((uint64_t)be32(p)<<32)|be32(p+4); }
static int fits(size_t o,size_t n,size_t t) { return o<=t && n<=t-o; }
static int align4(size_t n,size_t *o) {
 if (n > SIZE_MAX - 3U)
  return 0;
 *o = (n + 3U) & ~(size_t)3U;
 return 1;
}
static int nul_end(const uint8_t *p,size_t n,size_t start,size_t *end) {
 size_t i; if(start>=n) return 0;
 for(i=start;i<n;i++) if(p[i]==0U) { *end=i; return 1; }
 return 0;
}
enum hanoip_fdt_parse_result
hanoip_fdt_parse(const void *blob,size_t blob_size,
 const struct hanoip_fdt_callbacks *cb,void *ctx) {
 const uint8_t *b=(const uint8_t *)blob;
 struct hanoip_fdt_header hd;
 struct frame stack[HANOIP_FDT_MAX_DEPTH];
 size_t r,s,se,str_end; unsigned int depth=0U;
 int root=0,closed=0,ended=0;
 enum hanoip_fdt_result hr;
 if(blob==NULL) return HANOIP_FDT_PARSE_ERR_HEADER;
 hr=hanoip_fdt_read_header(blob,blob_size,&hd);
 if(hr!=HANOIP_FDT_OK) return HANOIP_FDT_PARSE_ERR_HEADER;
 if(hd.structure_offset<HANOIP_FDT_HEADER_SIZE ||
    hd.strings_offset<HANOIP_FDT_HEADER_SIZE ||
    hd.reserve_map_offset<HANOIP_FDT_HEADER_SIZE ||
    hd.structure_size<4U ||
    !fits(hd.structure_offset,hd.structure_size,hd.total_size) ||
    !fits(hd.strings_offset,hd.strings_size,hd.total_size))
  return HANOIP_FDT_PARSE_ERR_BLOCK_LAYOUT;
 s=hd.structure_offset; se=s+hd.structure_size;
 str_end=(size_t)hd.strings_offset+hd.strings_size; r=hd.reserve_map_offset;
 if(r>=s || se>hd.strings_offset || str_end>hd.total_size)
  return HANOIP_FDT_PARSE_ERR_BLOCK_LAYOUT;
 /* Reservation entries are 64-bit address/size pairs terminated by zeroes. */
 for(;;) {
  uint64_t a,n;
  if(!fits(r,16U,s)) return HANOIP_FDT_PARSE_ERR_RESERVE_MAP;
  a=be64(b+r); n=be64(b+r+8U); r+=16U;
  if(a==0U && n==0U) break;
  if(cb && cb->reservation && cb->reservation(ctx,a,n)!=0)
   return HANOIP_FDT_PARSE_ERR_CALLBACK;
 }
 while(s<se) {
  uint32_t tok;
  if(!fits(s,4U,se)) return HANOIP_FDT_PARSE_ERR_BAD_TOKEN;
  tok=be32(b+s); s+=4U;
  if(tok==FDT_BEGIN_NODE) {
   size_t e,pad; const char *name;
   if(closed || depth>=HANOIP_FDT_MAX_DEPTH) return HANOIP_FDT_PARSE_ERR_BAD_DEPTH;
   if(!nul_end(b,se,s,&e)) return HANOIP_FDT_PARSE_ERR_BAD_NODE_NAME;
   if(!root) { if(depth!=0U || e!=s) return HANOIP_FDT_PARSE_ERR_BAD_TREE; root=1; }
   else { if(depth==0U) return HANOIP_FDT_PARSE_ERR_BAD_TREE; stack[depth-1U].child=1; }
   if(!align4(e+1U,&pad) || pad>se) return HANOIP_FDT_PARSE_ERR_BAD_NODE_NAME;
   name=(const char *)(b+s); stack[depth].name=name; stack[depth].child=0;
   if(cb && cb->begin_node && cb->begin_node(ctx,name,depth)!=0)
    return HANOIP_FDT_PARSE_ERR_CALLBACK;
   ++depth; s=pad; continue;
  }
  if(tok==FDT_END_NODE) {
   const char *name;
   if(depth==0U) return HANOIP_FDT_PARSE_ERR_BAD_TREE;
   name=stack[depth-1U].name; --depth;
   if(cb && cb->end_node && cb->end_node(ctx,name,depth)!=0)
    return HANOIP_FDT_PARSE_ERR_CALLBACK;
   if (depth == 0U)
    closed = 1;
   continue;
  }
  if(tok==FDT_PROP) {
   uint32_t len,no; size_t vs,ve,pad,ne; const char *pn,*nn;
   if(depth==0U || stack[depth-1U].child || !fits(s,8U,se))
    return HANOIP_FDT_PARSE_ERR_BAD_PROPERTY;
   len=be32(b+s); no=be32(b+s+4U); s+=8U;
   if(no>=hd.strings_size || !nul_end(b+hd.strings_offset,hd.strings_size,no,&ne))
    return HANOIP_FDT_PARSE_ERR_BAD_PROPERTY_NAME;
   if(!fits(s,len,se)) return HANOIP_FDT_PARSE_ERR_BAD_PROPERTY;
   vs=s; ve=vs+len;
   if(!align4(ve,&pad) || pad>se) return HANOIP_FDT_PARSE_ERR_BAD_PROPERTY;
   pn=(const char *)(b+hd.strings_offset+no); nn=stack[depth-1U].name;
   if(cb && cb->property && cb->property(ctx,nn,pn,b+vs,len,depth-1U)!=0)
    return HANOIP_FDT_PARSE_ERR_CALLBACK;
   s=pad; continue;
  }
  if(tok==FDT_NOP) continue;
  if(tok==FDT_END) {
   if(!root || !closed || depth!=0U || s!=se) return HANOIP_FDT_PARSE_ERR_BAD_TREE;
   ended=1; break;
  }
  return HANOIP_FDT_PARSE_ERR_BAD_TOKEN;
 }
 return ended ? HANOIP_FDT_PARSE_OK : HANOIP_FDT_PARSE_ERR_BAD_TREE;
}
