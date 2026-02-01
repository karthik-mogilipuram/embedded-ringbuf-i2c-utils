#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "ringbuf.h"

int main(void) {
    // 1) Create storage for the ring buffer (fixed-size, predictable memory)
    uint8_t storage[8];          // capacity = 8 bytes
    ringbuf_t rb;
    ringbuf_init(&rb, storage, sizeof(storage));

    // 2) Write 10 bytes into an 8-byte buffer => oldest bytes should be overwritten
    const char *msg = "HELLOWORLD";  // 10 bytes
    size_t written = ringbuf_write(&rb, (const uint8_t *)msg, strlen(msg));

    printf("Wrote %zu bytes, buffer size now = %zu (capacity=%zu)\n",
           written, ringbuf_size(&rb), ringbuf_capacity(&rb));

    // 3) Read everything back
    uint8_t out[32];
    size_t read = ringbuf_read(&rb, out, sizeof(out));

    printf("Read %zu bytes: ", read);
    for (size_t i = 0; i < read; i++) {
        putchar(out[i]);
    }
    putchar('\n');

    return 0;
}
