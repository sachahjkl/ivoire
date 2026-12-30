#include "../native/toolbar_darwin.h"
#include <assert.h>

int main(void) {
    ToolbarQueue queue = {0};
    enqueue(&queue, RecordTake, ReplayTake);
    assert(!dequeue(&queue, ReplayTake));

    // Natural completion before dispatch must not restart playback.
    enqueue(&queue, StopReplay, StopReplay);
    enqueue(&queue, Settings, Settings);
    assert(dequeue(&queue, ReplayTake | Settings) == Settings);
    enqueue(&queue, RecordTake, RecordTake);
    assert(!dequeue(&queue, 0));
    assert(!dequeue(&queue, RecordTake));

    for (int i = 0; i < 17; i++) enqueue(&queue, Ports | Workshop, i % 2 ? Ports : Workshop);
    for (int i = 0; i < 16; i++) assert(dequeue(&queue, Ports | Workshop) == (i % 2 ? Ports : Workshop));
    assert(!dequeue(&queue, Workshop));
}
