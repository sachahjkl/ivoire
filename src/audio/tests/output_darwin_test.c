#include <assert.h>
#include <stdint.h>
#include <string.h>

// Model callbacks during stop as well as returns during normal playback.
enum { kAudioFormatLinearPCM = 1, kAudioFormatFlagIsFloat = 2, kAudioFormatFlagIsPacked = 4,
       DISPATCH_TIME_NOW = 0, NSEC_PER_MSEC = 1000000 };
typedef struct {
    double mSampleRate;
    unsigned mFormatID, mFormatFlags, mBytesPerPacket, mFramesPerPacket;
    unsigned mBytesPerFrame, mChannelsPerFrame, mBitsPerChannel;
} AudioStreamBasicDescription;
typedef struct {
    void *mUserData;
    unsigned mAudioDataByteSize;
    float mAudioData[480];
    int queued;
} Buffer, *AudioQueueBufferRef;
typedef struct Queue *AudioQueueRef;
typedef void (*Callback)(void *, AudioQueueRef, AudioQueueBufferRef);
static struct Queue {
    Callback callback;
    void *context;
    Buffer buffers[3];
    int allocated, started;
} queue;

typedef int *dispatch_semaphore_t;
static int signals;
static int *dispatch_semaphore_create(int count) { signals = count; return &signals; }
static void dispatch_release(int *s) { assert(s == &signals); }
static void dispatch_semaphore_signal(int *s) { ++*s; }
static int dispatch_time(int now, int delta) { return now + delta; }
static int dispatch_semaphore_wait(int *s, int timeout)
{
    assert(timeout >= 0);
    if (!*s) return 1;
    --*s;
    return 0;
}

static int AudioQueueNewOutput(AudioStreamBasicDescription *f, Callback callback, void *context,
                               void *loop, void *mode, int flags, AudioQueueRef *q)
{
    assert(!loop && !mode && !flags);
    assert(f->mSampleRate == 48000 && f->mChannelsPerFrame == 2 && f->mBytesPerFrame == 8);
    assert(f->mFormatFlags == (kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked));
    queue = (struct Queue){ .callback = callback, .context = context };
    *q = &queue;
    return 0;
}

static int AudioQueueAllocateBuffer(AudioQueueRef q, unsigned bytes, AudioQueueBufferRef *buffer)
{
    assert(bytes == sizeof q->buffers[0].mAudioData && q->allocated < 3);
    *buffer = &q->buffers[q->allocated++];
    return 0;
}

static int AudioQueueEnqueueBuffer(AudioQueueRef q, Buffer *b, int count, void *packets)
{
    assert(q == &queue && !count && !packets && !b->queued);
    assert(b->mAudioDataByteSize == sizeof b->mAudioData);
    b->queued = 1;
    return 0;
}

static int AudioQueueStart(AudioQueueRef q, void *time)
{
    assert(!time && !q->started);
    for (int i = 0; i < 3; ++i) assert(q->buffers[i].queued);
    q->started = 1;
    return 0;
}

static void complete(AudioQueueRef q, int index)
{
    Buffer *b = &q->buffers[index];
    assert(b->queued);
    b->queued = 0;
    q->callback(q->context, q, b);
}

static int AudioQueueStop(AudioQueueRef q, int immediate)
{
    assert(immediate);
    for (int i = 0; i < 3; ++i)
        if (q->buffers[i].queued) complete(q, i);
    q->started = 0;
    return 0;
}

static void AudioQueueDispose(AudioQueueRef q, int immediate) { AudioQueueStop(q, immediate); }

#define IVOIRE_QUEUE_TEST
#include "../native/output_darwin.c"

static void check_callback_boundary(Output *output)
{
    // Two full queue rotations expose stale buffers. A power of two keeps the ramp exact and below full scale.
    enum { rotations = 2, ramp_scale = 2048 };
    float samples[sizeof(queue.buffers[0].mAudioData) / sizeof(float)];
    for (unsigned block = 0; block < rotations * BUFFER_COUNT; ++block) {
        assert(ivoire_output_wait(output) == 1);
        for (unsigned frame = 0; frame < output->frames; ++frame) {
            float value = (float)(block * output->frames + frame + 1) / ramp_scale;
            samples[2 * frame] = value;
            samples[2 * frame + 1] = -value;
        }
        assert(ivoire_output_write(output, samples));
        if ((block + 1) % BUFFER_COUNT != 0) continue;

        assert(queue.started);
        for (unsigned index = 0; index < BUFFER_COUNT; ++index) {
            const Buffer *buffer = &queue.buffers[index];
            unsigned first = (block + 1 - BUFFER_COUNT + index) * output->frames + 1;
            for (unsigned frame = 0; frame < output->frames; ++frame) {
                float value = (float)(first + frame) / ramp_scale;
                assert(buffer->mAudioData[2 * frame] == value);
                assert(buffer->mAudioData[2 * frame + 1] == -value);
            }
            complete(&queue, index);
        }
        // A late worker can find every block returned. This verifies recovery of
        // the adapter's bookkeeping, not what the device plays during the gap.
        assert(ivoire_output_padding(output) == 0);
    }
    for (unsigned index = 0; index < BUFFER_COUNT; ++index) assert(ivoire_output_wait(output) == 1);
    assert(ivoire_output_wait(output) == -1);
}

static void check_resume(Output *output)
{
    float samples[480] = {0};
    for (int i = 0; i < 3; ++i) {
        assert(ivoire_output_wait(output) == 1);
        assert(ivoire_output_write(output, samples));
    }
    // The device misses two deadlines, then returns two buffers together.
    for (int i = 0; i < 2; ++i) {
        assert(ivoire_output_wait(output) == -1);
        assert(queue.started && ivoire_output_padding(output) == 720);
    }
    complete(&queue, 2);
    complete(&queue, 0);
    for (int i = 0; i < 2; ++i) {
        assert(ivoire_output_wait(output) == 1);
        samples[0] += 0.25f;
        assert(ivoire_output_write(output, samples));
        assert(ivoire_output_padding(output) == (unsigned)(2 + i) * 240);
    }
    assert(!signals && queue.buffers[1].mAudioData[0] == 0);
    assert(ivoire_output_reset(output));
}

int main(void)
{
    float samples[480] = {0.25f, -0.5f};
    Output *output = ivoire_output_open(48000, 240);
    assert(output);
    check_resume(output);
    for (int run = 0; run < 2; ++run) {
        for (int i = 0; i < 3; ++i) {
            assert(!queue.started && ivoire_output_wait(output) == 1);
            assert(ivoire_output_write(output, samples));
            assert(ivoire_output_padding(output) == (unsigned)(i + 1) * 240);
        }
        assert(queue.started && ivoire_output_wait(output) == -1);
        complete(&queue, 1);
        assert(ivoire_output_padding(output) == 480 && ivoire_output_wait(output) == 1);
        samples[479] += 0.125f;
        assert(ivoire_output_write(output, samples));
        assert(!memcmp(queue.buffers[1].mAudioData, samples, sizeof samples));
        assert(ivoire_output_reset(output));
        assert(!queue.started && !signals && !ivoire_output_padding(output));
    }
    check_callback_boundary(output);
    ivoire_output_close(output);
}
