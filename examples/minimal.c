#include <quantelis/fixed_point/q64_clamp.h>

int main(void)
{
    int64_t bounded = 0;
    if (!quantelis_q64_clamp(123, 0, 100, &bounded)) {
        return 1;
    }
    return bounded == 100 ? 0 : 1;
}
