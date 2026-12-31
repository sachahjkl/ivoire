# Audio on Apple Silicon

Keep the mixer and the IVP decoder on their existing workers. AudioQueue accepts
interleaved stereo floats at the mixer's rate and converts for the default output.
Prime three blocks before starting. Count submitted blocks until AudioQueue
returns them so the score follows the queue across starts and cancellations.

Only the mixer worker writes samples. The callback returns a preallocated buffer
and signals the worker. Bound the wait so a stalled device cannot trap shutdown.
Stop synchronously on the worker before reusing buffers or releasing their owner.

A wait deadline lets the worker check for shutdown. It does not prove that the
queue failed. Report the stall and keep the mix position until a buffer returns.
Consume one return per block, even when several callbacks precede one wakeup.
Only a cancellation discards queued audio. Restarting on every empty queue
can cut audio that the device has already copied but has yet to play.

If a decoded page is late, keep the recording clock moving. Fade from the last
sample and crossfade back to the recording when it is available. Apply this
only at a cache miss so fed pages preserve the original attack and decay.

Resolve the bundled bank from the executable in Contents/MacOS. Finder does
not set the working directory to the bundle. Keep the environment override
for tests and the adjacent file for unbundled builds.
