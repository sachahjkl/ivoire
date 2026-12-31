# Native toolbar

On macOS, AppKit owns the title bar, window buttons and overflow menu. Hide the visible
title but keep the window name for the Window menu. Keep the content view below the
toolbar so piano coordinates need no title bar offset.

A toolbar click can run inside AppKit event tracking. Queue the requested command on
the window thread. Apply it after platform event dispatch, when Ivoire can check the
current screen and transport again. A delayed Stop must never start a new recording.
Keep keyboard focus on the piano when the player changes mode.

Use the same symbols and enabled state for visible controls and overflow commands. Disable the
toolbar during startup and while a panel owns input. Update labels, symbols and menu
checks only when the relevant state changes.
