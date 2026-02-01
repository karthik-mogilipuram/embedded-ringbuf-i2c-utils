#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "ringbuf.h"

#define ASSERT_TRUE(cond) do { \
    if (!(cond)) { \
        printf("FAIL: %s (line %d)\n", #cond, __LINE__); \
        return 1; \
    } \
} while (0)

static int test_empty_read(void) {
    uint8_t storage[4];
    ringbuf_t rb;
    ringbuf_init(&rb, storage, sizeof(storage));

    uint8_t out[4];
    size_t r = ringbuf_read(&rb, out, sizeof(out));
    ASSERT_TRUE(r == 0);
    ASSERT_TRUE(ringbuf_is_empty(&rb));
    return 0;
}

static int test_write_read_basic(void) {
    uint8_t storage[8];
    ringbuf_t rb;
    ringbuf_init(&rb, storage, sizeof(storage));

    const char *msg = "ABC";
    size_t w = ringbuf_write(&rb, (const uint8_t*)msg, strlen(msg));
    ASSERT_TRUE(w == 3);
    ASSERT_TRUE(ringbuf_size(&rb) == 3);

    uint8_t out[8] = {0};
    size_t r = ringbuf_read(&rb, out, sizeof(out));
    ASSERT_TRUE(r == 3);
    ASSERT_TRUE(memcmp(out, "ABC", 3) == 0);
    ASSERT_TRUE(ringbuf_is_empty(&rb));
    return 0;
}

static int test_overwrite_oldest(void) {
    uint8_t storage[8];
    ringbuf_t rb;
    ringbuf_init(&rb, storage, sizeof(storage));

    const char *msg = "HELLOWORLD"; // 10 bytes into capacity 8
    size_t w = ringbuf_write(&rb, (const uint8_t*)msg, strlen(msg));
    ASSERT_TRUE(w == 10);
    ASSERT_TRUE(ringbuf_size(&rb) == 8);

    uint8_t out[16] = {0};
    size_t r = ringbuf_read(&rb, out, sizeof(out));
    ASSERT_TRUE(r == 8);
    ASSERT_TRUE(memcmp(out, "LLOWORLD", 8) == 0);
    return 0;
}

int main(void) {
    int rc = 0;

    rc = test_empty_read();        if (rc) return rc;
    rc = test_write_read_basic();  if (rc) return rc;
    rc = test_overwrite_oldest();  if (rc) return rc;

    printf("ALL TESTS PASSED\n");
    return 0;
}
