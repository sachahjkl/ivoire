# Settings and licence on macOS

AppKit owns the title bar. Use a regular content row for the return to Piano so the window cannot drag from that button.
Keep the row outside the scroll area. During a blocked trial, keep activation available and hide the return to Piano.

Put language, keyboard layout and volume first in General. These controls must remain easy to find without the piano footer.
Keep the keyboard preview with the instrument on Piano. Use the same preference watchers as the instrument so changes take effect immediately.

Start with a light, neutral palette. Respect saved appearance choices. Keep the cabinet materials on the instrument.
Show the licence details as text because even the flat receipt card draws a gold seal.
Keep the receipt visible after activation until the player returns to Piano.

Build Settings with each routed input batch before the next window pump, even if Metal cannot draw.
The pump owns the batch. Do not retain it or send it again when the drawable arrives.
If a later frame has no input, use current preferences and window geometry to build it.
