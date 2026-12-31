# MIDI and OSC panel on macOS

Give MIDI, OSC and recording export separate groups. Keep each label beside its value and align actions at the trailing edge.
Give the panel less width near the minimum window size. Keep the same reading order and leave every action visible.
Measure text before shortening it. Preserve the file name at the end of a long export path.

Show the virtual MIDI routes under their actual CoreMIDI endpoint name. Input accepts events when the endpoints are ready.
The MIDI output control governs Ivoire’s own events. The MIDI app chooses both routes.
Do not present a hardware list because the CoreMIDI worker does not publish external devices.

Keep the OSC loopback address visible in every state. Distinguish Off, Starting, Listening and Port unavailable.
Keep the existing enable and disable actions. The worker owns socket binding and publishes the result.
Separate take export from the connections. Show the take duration or the empty state beside the save action.
Keep that action inactive during a save. Replace the duration with progress or the result during and after a save.

Use a neutral palette with readable status text in both appearance modes. The panel owns its close button and its hit regions.
Keep the existing Escape, piano focus, transport and worker paths.
