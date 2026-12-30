#ifndef IVOIRE_TOOLBAR_H
#define IVOIRE_TOOLBAR_H

#include <stdint.h>

// Keep these bits in sync with Native_Command.
enum {
    FreePlay = 1, Workshop = 2, RecordTake = 4, ReplayTake = 8,
    Ports = 16, Settings = 32, StopRecord = 64, StopReplay = 128
};

typedef struct {
    uint32_t commands[16];
    unsigned head, count;
} ToolbarQueue;

static inline void enqueue(ToolbarQueue *queue, uint32_t enabled, uint32_t command) {
    if (!(enabled & command) || queue->count == 16) return;
    queue->commands[(queue->head + queue->count++) % 16] = command;
}

static inline uint32_t dequeue(ToolbarQueue *queue, uint32_t enabled) {
    while (queue->count) {
        uint32_t command = queue->commands[queue->head];
        queue->head = (queue->head + 1) % 16;
        queue->count--;
        if (enabled & command) return command;
    }
    return 0;
}
#endif
