#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "hanoip/fdt_parser.h"
struct counts { unsigned int begin,end,prop,reserve; };
static void w32(uint8_t *p,uint32_t v) {
 p[0]=(uint8_t)(v>>24);p[1]=(uint8_t)(v>>16);p[2]=(uint8_t)(v>>8);p[3]=(uint8_t)v;
}
static void w64(uint8_t *p,uint64_t v) { w32(p,(uint32_t)(v>>32));w32(p+4,(uint32_t)v); }
static void tok(uint8_t *b,size_t *p,uint32_t v) { w32(b+*p,v);*p+=4U; }
static void name(uint8_t *b,size_t *p,const char *v) {
 size_t n=strlen(v)+1U,a=(n+3U)&~(size_t)3U;
 memcpy(b+*p,v,n);memset(b+*p+n,0,a-n);*p+=a;
}
static size_t fixture(uint8_t b[160]) {
 size_t p=72U,z;
 memset(b,0,160U);w64(b+40U,0x80000000ULL);w64(b+48U,0x1000ULL);
 tok(b,&p,1U);name(b,&p,"");tok(b,&p,3U);
 w32(b+p,4U);w32(b+p+4U,0U);p+=8U;memcpy(b+p,"test",4U);p+=4U;
 tok(b,&p,1U);name(b,&p,"cpu@0");tok(b,&p,2U);tok(b,&p,2U);tok(b,&p,9U);
 z=p-72U;assert(z==48U);memcpy(b+120U,"compatible",11U);
 w32(b,HANOIP_FDT_MAGIC);w32(b+4U,131U);w32(b+8U,72U);
 w32(b+12U,120U);w32(b+16U,40U);w32(b+20U,17U);
 w32(b+24U,16U);w32(b+28U,0U);w32(b+32U,11U);w32(b+36U,(uint32_t)z);
 return 131U;
}
static int begin(void *v, const char *n, unsigned int d)
{
 struct counts *c = v;
 if (d == 0U)
  assert(n[0] == '\0');
 if (d == 1U)
  assert(strcmp(n, "cpu@0") == 0);
 ++c->begin;
 return 0;
}
static int property(void *v,const char *node,const char *n,const void *val,uint32_t len,unsigned int d) {
 struct counts *c=v;assert(d==0U && node[0]=='\0');
 assert(strcmp(n,"compatible")==0 && len==4U && memcmp(val,"test",4U)==0);
 ++c->prop;return 0;
}
static int end(void *v,const char *n,unsigned int d) {
 struct counts *c=v;(void)n;(void)d;++c->end;return 0;
}
static int reserve(void *v,uint64_t a,uint64_t n) {
 struct counts *c=v;assert(a==0x80000000ULL && n==0x1000ULL);++c->reserve;return 0;
}
int main(void) {
 uint8_t b[160];size_t n;struct counts c={0U,0U,0U,0U};
 const struct hanoip_fdt_callbacks cb={begin,property,end,reserve};
 n=fixture(b);
 assert(hanoip_fdt_parse(b,n,&cb,&c)==HANOIP_FDT_PARSE_OK);
 assert(c.begin==2U && c.end==2U && c.prop==1U && c.reserve==1U);
 w32(b+88U,99U);
 assert(hanoip_fdt_parse(b,n,NULL,NULL)==HANOIP_FDT_PARSE_ERR_BAD_PROPERTY_NAME);
 n=fixture(b);w32(b+72U,0x12345678U);
 assert(hanoip_fdt_parse(b,n,NULL,NULL)==HANOIP_FDT_PARSE_ERR_BAD_TOKEN);
 n=fixture(b);
 assert(hanoip_fdt_parse(b,48U,NULL,NULL)==HANOIP_FDT_PARSE_ERR_HEADER);
 puts("hanoip FDT parser tests: PASS");return 0;
}
