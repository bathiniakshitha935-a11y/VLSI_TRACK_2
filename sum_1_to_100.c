#include <stdio.h>

int main(void)
{
    unsigned int sum = 0;

    for (unsigned int number = 1; number <= 100; ++number) {
        sum += number;
    }

    printf("Sum from 1 to 100 = %u\n", sum);
    return 0;
}
