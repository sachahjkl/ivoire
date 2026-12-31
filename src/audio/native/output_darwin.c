#include <stdatomic.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifndef IVOIRE_QUEUE_TEST
#include <AudioToolbox/AudioToolbox.h>
#include <dispatch/dispatch.h>
#endif

enum { BUFFER_COUNT = 3, FRAME_BYTES = 2 * sizeof(float) };

_Static_assert(ATOMIC_INT_LOCK_FREE == 2, "AudioQueue requires lock-free buffer returns.");

typedef struct {
    AudioQueueRef queue;
    AudioQueueBufferRef buffers[BUFFER_COUNT];
    dispatch_semaphore_t returned;
    atomic_uint pending;
    uint32_t frames;
    int running;
} Output;

static void buffer_returned(void *context, AudioQueueRef queue, AudioQueueBufferRef buffer)
{
    (void)queue;
    Output *output = context;
    unsigned index = (unsigned)(uintptr_t)buffer->mUserData;
    atomic_fetch_and_explicit(&output->pending, ~(1u << index), memory_order_release);
    dispatch_semaphore_signal(output->returned);
}

void ivoire_output_close(Output *output)
{
    if (output->queue) AudioQueueDispose(output->queue, 1);
    if (output->returned) dispatch_release(output->returned);
    free(output);
}

Output *ivoire_output_open(uint32_t rate, uint32_t frames)
{
    if (!rate || !frames || frames > UINT32_MAX / FRAME_BYTES) return NULL;
    Output *output = calloc(1, sizeof(*output));
    if (!output) return NULL;
    atomic_init(&output->pending, 0);
    output->frames = frames;
    output->returned = dispatch_semaphore_create(0);
    AudioStreamBasicDescription format = {
        .mSampleRate = rate,
        .mFormatID = kAudioFormatLinearPCM,
        .mFormatFlags = kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked,
        .mBytesPerPacket = FRAME_BYTES,
        .mFramesPerPacket = 1,
        .mBytesPerFrame = FRAME_BYTES,
        .mChannelsPerFrame = 2,
        .mBitsPerChannel = 32,
    };
    if (!output->returned ||
        AudioQueueNewOutput(&format, buffer_returned, output, NULL, NULL, 0, &output->queue))
        goto fail;
    for (unsigned i = 0; i < BUFFER_COUNT; ++i) {
        if (AudioQueueAllocateBuffer(output->queue, frames * FRAME_BYTES, &output->buffers[i]))
            goto fail;
        output->buffers[i]->mUserData = (void *)(uintptr_t)i;
    }
    return output;

fail:
    ivoire_output_close(output);
    return NULL;
}

int ivoire_output_wait(Output *output)
{
    // Each write after priming consumes exactly one buffer return.
    if (!output->running) return 1;
    // A deadline lets the worker check for shutdown without closing a paused queue.
    return dispatch_semaphore_wait(output->returned,
        dispatch_time(DISPATCH_TIME_NOW, 250 * NSEC_PER_MSEC)) == 0 ? 1 : -1;
}

int ivoire_output_reset(Output *output)
{
    // Immediate stop also resets the queue. Discard notifications from the old mix.
    if (AudioQueueStop(output->queue, 1)) return 0;
    while (!dispatch_semaphore_wait(output->returned, DISPATCH_TIME_NOW)) {}
    atomic_store_explicit(&output->pending, 0, memory_order_release);
    output->running = 0;
    return 1;
}

int ivoire_output_write(Output *output, const float *samples)
{
    unsigned mask = atomic_load_explicit(&output->pending, memory_order_acquire);
    unsigned i = 0;
    while (i < BUFFER_COUNT && (mask & (1u << i))) ++i;
    if (i == BUFFER_COUNT) return 0;

    AudioQueueBufferRef buffer = output->buffers[i];
    buffer->mAudioDataByteSize = output->frames * FRAME_BYTES;
    memcpy(buffer->mAudioData, samples, buffer->mAudioDataByteSize);
    // The queue can return this buffer before enqueue completes.
    atomic_fetch_or_explicit(&output->pending, 1u << i, memory_order_release);
    if (AudioQueueEnqueueBuffer(output->queue, buffer, 0, NULL)) return 0;
    if (!output->running && i == BUFFER_COUNT - 1) {
        if (AudioQueueStart(output->queue, NULL)) return 0;
        output->running = 1;
    }
    return 1;
}

uint32_t ivoire_output_padding(Output *output)
{
    unsigned mask = atomic_load_explicit(&output->pending, memory_order_acquire);
    return (unsigned)__builtin_popcount(mask) * output->frames;
}
