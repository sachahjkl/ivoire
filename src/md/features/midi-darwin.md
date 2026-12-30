# MIDI on Apple Silicon

Expose one virtual destination and one virtual source. The player chooses the routes.
Connecting every device at launch can send a performance back to its origin.
The headless piano skips startup, so a capture never advertises endpoints.

Dispatch the worker without waiting for CoreMIDI. It owns the client and both
endpoints. Share the output queues, demonstration deadlines and cancellation
with ALSA. Publish readiness only after both endpoints exist. On stop, silence
the source before disposing the client. A restart waits for disposal on the worker.

Use MIDI 1.0 packets for the same channel events as ALSA. CoreMIDI supplies
complete messages without running status. On Apple Silicon the first packet
starts after the four-byte count. Round each variable packet up to four bytes.
Keep the callback bounded. If input overlaps or exceeds the budget, invalidate
queued notes so a lost release cannot leave a key down. Give each destination
a unique token. Late callbacks must never write to a new session.
