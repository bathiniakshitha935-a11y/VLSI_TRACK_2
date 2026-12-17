#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    printf("UINT64_MAX = %" PRIu64 "\n", UINT64_MAX);
    printf("INT64_MIN  = %" PRId64 "\n", INT64_MIN);
    printf("INT64_MAX  = %" PRId64 "\n", INT64_MAX);
    return 0;
}
