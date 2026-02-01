#include <stdio.h>
#include <string.h>
#include "i2c_util.h"

#define ASSERT_TRUE(cond) do { \
    if (!(cond)) { \
        printf("FAIL: %s (line %d)\n", #cond, __LINE__); \
        return 1; \
    } \
} while (0)

int main(void) {
    i2c_mock_reset_all();

    const uint8_t dev = 0x48; // pretend device address
    i2c_stats_t st;
    i2c_stats_reset(&st);

    // 1) Basic write/read
    uint8_t w[3] = {10, 20, 30};
    ASSERT_TRUE(i2c_write_reg(dev, 0x10, w, sizeof(w), 100, 0, &st) == I2C_OK);

    uint8_t r[3] = {0};
    ASSERT_TRUE(i2c_read_reg(dev, 0x10, r, sizeof(r), 100, 0, &st) == I2C_OK);
    ASSERT_TRUE(memcmp(w, r, 3) == 0);

    // 2) Inject a timeout every 1 op => always fails, no retries
    i2c_mock_set_timeout_every(1);
    uint8_t x = 0;
    ASSERT_TRUE(i2c_read_reg(dev, 0x10, &x, 1, 100, 0, &st) == I2C_ERR_TIMEOUT);

    // 3) Retry example: timeout every 2 ops, retries=2 should eventually succeed
    i2c_mock_reset_all();
    i2c_stats_reset(&st);
    i2c_mock_set_timeout_every(2);

    uint8_t y = 0;
    i2c_status_t rc = i2c_read_reg(dev, 0x10, &y, 1, 100, 2, &st);
    ASSERT_TRUE(rc == I2C_OK);

    printf("ALL I2C TESTS PASSED\n");
    printf("stats: ok=%u timeout=%u nack=%u invalid=%u io=%u\n",
           st.ok, st.timeout, st.nack, st.invalid, st.io);

    return 0;
}
