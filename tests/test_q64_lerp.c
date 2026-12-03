#include <stdint.h>
#include <limits.h>
#include <quantelis/fixed_point/q64_lerp.h>
#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)
static uint64_t rng = UINT64_C(0x4253A19D7C6E308F);
static uint64_t next_u64(void)
{
 rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return rng;
}
static int64_t small_signed(void)
{
 return (int64_t)(next_u64() % UINT64_C(2000000001)) - INT64_C(1000000000);
}
static int64_t reference_lerp(int64_t a,int64_t b,uint64_t n,uint64_t d)
{
 int64_t weighted=a*(int64_t)(d-n)+b*(int64_t)n;
 int64_t q=weighted/(int64_t)d;
 int64_t r=weighted%(int64_t)d;
 uint64_t magnitude=(uint64_t)(r<0?-r:r);
 if(magnitude>d-magnitude ||
    (magnitude==d-magnitude && q%2!=0))
  q+=weighted<0?-1:1;
 return q;
}
int main(void){int64_t out=123;
 CHECK(quantelis_q64_lerp(1,2,1,2,&out)&&out==2);
 CHECK(quantelis_q64_lerp(0,1,1,2,&out)&&out==0);
 CHECK(quantelis_q64_lerp(-2,-1,1,2,&out)&&out==-2);
 CHECK(quantelis_q64_lerp(-1,0,1,2,&out)&&out==0);
 CHECK(quantelis_q64_lerp(INT64_MIN,INT64_MAX,1,2,&out)&&out==0);
 CHECK(quantelis_q64_lerp(INT64_MAX,INT64_MIN,1,2,&out)&&out==0);
 CHECK(quantelis_q64_lerp(INT64_MIN,INT64_MAX,0,UINT64_MAX,&out)&&out==INT64_MIN);
 CHECK(quantelis_q64_lerp(INT64_MIN,INT64_MAX,UINT64_MAX,UINT64_MAX,&out)&&out==INT64_MAX);
 CHECK(quantelis_q64_lerp(INT64_MIN,INT64_MAX,1,UINT64_MAX,&out)&&out==INT64_MIN+1);
 out=77; CHECK(!quantelis_q64_lerp(1,2,1,0,&out)&&out==77);
 CHECK(!quantelis_q64_lerp(1,2,2,1,&out)&&out==77);
 CHECK(!quantelis_q64_lerp(1,2,0,1,0));
 {
  uint32_t i;
  for(i=0;i<100000u;i++){
   int64_t a=small_signed(),b=small_signed();
   uint64_t d=next_u64()%UINT64_C(1000000000)+1u;
   uint64_t n=next_u64()%(d+1u);
   int64_t expected=reference_lerp(a,b,n,d);
   CHECK(quantelis_q64_lerp(a,b,n,d,&out)&&out==expected);
  }
 }
 return 0;}
