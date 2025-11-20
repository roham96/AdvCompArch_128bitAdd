/*
*   Author: Roham Shahedi
*   GitHub: https://github.com/roham96/AdvCompArch_128bitAdd
*/
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>

/* 
 This program emulates two consecutive 16-byte integers placed
 at logical address 0x00000000FFFFFFFF and 0x000000010000000F,
 adds them as signed 128-bit values and stores the 16-byte result
 at logical address 0x000000010000001F.

 In user-space Ubuntu we cannot access these kernel addresses,
 so we use a local buffer and treat its offsets as the logical addresses.
*/

void hexdump16(const unsigned char *p) {
    for (int i = 15; i >= 0; --i) {
        printf("%02x", p[i]);
    }
    putchar('\n');
}

int main(void) {
    unsigned char buf[48];
    memset(buf, 0, sizeof(buf));

    uint64_t A_lo = 0x0123456789abcdefULL;
    uint64_t A_hi = 0x0000000000000001ULL;

    uint64_t B_lo = 0xfedcba9876543210ULL;
    uint64_t B_hi = 0x0000000000000000ULL;

    memcpy(buf + 0,  &A_lo, 8);
    memcpy(buf + 8,  &A_hi, 8);
    memcpy(buf + 16, &B_lo, 8);
    memcpy(buf + 24, &B_hi, 8);

    __int128 a = 0, b = 0, r = 0;
    memcpy(&a, buf + 0, 16);
    memcpy(&b, buf + 16, 16);

    r = a + b;

    memcpy(buf + 32, &r, 16);

    printf("Logical A address: 0x00000000FFFFFFFF  (emulated at buf+0)\n");
    printf("Logical B address: 0x000000010000000F  (emulated at buf+16)\n");
    printf("Logical R address: 0x000000010000001F  (emulated at buf+32)\n\n");

    printf("A = "); hexdump16(buf + 0);
    printf("B = "); hexdump16(buf + 16);
    printf("R = "); hexdump16(buf + 32);

    __int128 tmp = r;
    int negative = 0;
    if (tmp < 0) { negative = 1; tmp = -tmp; }

    char dec[64]; int pos = 0;
    if (tmp == 0) dec[pos++] = '0';
    while (tmp > 0 && pos < (int)sizeof(dec)-1) {
        int digit = (int)(tmp % 10);
        dec[pos++] = '0' + digit;
        tmp /= 10;
    }
    if (negative) dec[pos++] = '-';
    dec[pos] = '\0';

    for (int i = 0, j = pos-1; i < j; ++i, --j) { char c = dec[i]; dec[i] = dec[j]; dec[j] = c; }

    printf("\nR (signed decimal) = %s\n", dec);

    return 0;
}
