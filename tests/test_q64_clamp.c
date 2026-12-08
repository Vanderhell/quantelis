#include <stdint.h>
#include <limits.h>
#include <stddef.h>
#include <quantelis/fixed_point/q64_clamp.h>
#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)
static uint64_t rng = UINT64_C(0x4247C1A0D35E9B71);
static uint64_t next_u64(void)
{
 rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return rng;
}
static int64_t signed_from_bits(uint64_t bits)
{
 if (bits <= (uint64_t)INT64_MAX) return (int64_t)bits;
 return INT64_MIN + (int64_t)(bits - (UINT64_C(1) << 63));
}
int main(void){int64_t out=99;
 CHECK(quantelis_q64_clamp(INT64_MIN,INT64_MIN,INT64_MAX,&out)&&out==INT64_MIN);
 CHECK(quantelis_q64_clamp(INT64_MAX,INT64_MIN,INT64_MAX,&out)&&out==INT64_MAX);
 CHECK(quantelis_q64_clamp(5,5,9,&out)&&out==5);
 CHECK(quantelis_q64_clamp(9,5,9,&out)&&out==9);
 CHECK(quantelis_q64_clamp(4,5,9,&out)&&out==5);
 CHECK(quantelis_q64_clamp(10,5,9,&out)&&out==9);
 out=123; CHECK(!quantelis_q64_clamp(1,2,1,&out)&&out==123);
 CHECK(!quantelis_q64_clamp(1,0,1,0));
 out=77; CHECK(!quantelis_q64_clamp(1,2,1,0)&&out==77);
 out=3; CHECK(quantelis_q64_clamp(8,0,10,&out)&&out==8);
 out=8; CHECK(quantelis_q64_clamp(out,0,10,&out)&&out==8);
 CHECK(!quantelis_q64_clamp(0,0,1,NULL));
 {
  uint32_t i;
  for(i=0;i<100000u;i++){
   int64_t value=signed_from_bits(next_u64());
   int64_t lower=signed_from_bits(next_u64());
   int64_t upper=signed_from_bits(next_u64());
   int64_t expected;
   if(lower>upper){int64_t t=lower;lower=upper;upper=t;}
   expected=value<lower?lower:(value>upper?upper:value);
   CHECK(quantelis_q64_clamp(value,lower,upper,&out)&&out==expected);
  }
 }
 return 0;}

