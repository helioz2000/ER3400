/*
 * bus_ring.h
 *
 *  Created on: 2 Jan 2027
 *      Author: eb
 *
 *  Ring buffer for bus events
 */

#ifndef INC_BUS_RING_H_
#define INC_BUS_RING_H_

#include <stdint.h>

// Must be a power of 2 (e.g., 256, 512, 1024). 512 events = 2 KB of SRAM.
#define RING_BUFFER_SIZE 512U
#define RING_BUFFER_MASK (RING_BUFFER_SIZE - 1U)

/*
typedef enum {
    EVT_NONE        = 0,
    EVT_READ        = 1,
    EVT_WRITE       = 2,
    EVT_WORD_ERASE  = 3,
    EVT_BLOCK_ERASE = 4
} BusEventType;
*/

// Compact 4-byte packed event record
typedef struct {
    uint16_t addr; // A0..A9 (0x000..0x3FF)
    uint8_t  data; // D0..D3 (0x0..0xF)
    uint8_t  mode; // C0..C1 (0..3)
} BusEvent;

extern volatile BusEvent ring_buf[RING_BUFFER_SIZE];
extern volatile uint32_t ring_head; // Written only by ISRs
extern volatile uint32_t ring_tail; // Written only by main()
extern volatile uint32_t ring_overruns;

// Fast inline push for ISR use (~10 CPU cycles)
static inline void ring_push(uint16_t addr, uint8_t data, uint8_t mode)
{
    uint32_t head = ring_head;
    uint32_t next = (head + 1U) & RING_BUFFER_MASK;

    if (next == ring_tail)
    {
        ring_overruns++; // Buffer full — count dropped event instead of corrupting
        return;
    }

    ring_buf[head].addr = addr;
    ring_buf[head].data = data;
    ring_buf[head].mode = mode;

    __DMB(); // Ensure struct writes complete before advancing head
    ring_head = next;
}

// Pop oldest event in main() loop; returns 1 if event retrieved, 0 if empty
static inline uint8_t ring_pop(BusEvent *out)
{
    uint32_t tail = ring_tail;
    if (tail == ring_head)
    {
        return 0; // Buffer empty
    }

    *out = ring_buf[tail];

    __DMB(); // Ensure struct read completes before freeing slot
    ring_tail = (tail + 1U) & RING_BUFFER_MASK;
    return 1;
}


#endif /* INC_BUS_RING_H_ */
