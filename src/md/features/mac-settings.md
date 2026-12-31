# Settings and licence on macOS

AppKit owns the title bar. Use a regular content row for the return to Piano so the window cannot drag from that button.
Keep the row outside the scroll area. During a blocked trial, keep activation available and hide the return to Piano.

Put language, keyboard layout and volume first in General. These controls must remain easy to find without the piano footer.
Keep the keyboard preview with the instrument on Piano. Use the same preference watchers as the instrument so changes take effect immediately.

Follow the system appearance until the player chooses a mode. Respect saved appearance choices.
Keep the cabinet materials on the instrument.
Clear the Settings and Licence content to the current theme's opaque page colour. Trame's root does not paint a background.
Use the navigation title for the task and the piano logo and serif wordmark for product identity.
Frame the logo with a short musical staff. Keep the artwork inside the scrolling column so large text
and short windows never displace the activation controls beyond reach. Decode the existing icon on a Trame worker.
Use a single rounded surface for the trial, activation and receipt. Preserve the theme's text contrast.
Show the licence details as text because even the flat receipt card draws a gold seal.
Keep the receipt visible after activation until the player returns to Piano.

Build Settings with each routed input batch before the next window pump, even if Metal cannot draw.
The pump owns the batch. Do not retain it or send it again when the drawable arrives.
If a later frame has no input, use current preferences and window geometry to build it.

On Apple Silicon, check the offscreen Licence frame in both modes. Use an unregistered trial state and in-memory preferences.
Check the page colour and the contrast of the title and body text in the rendered pixels.

Apply Ivoire preferences after Trame finishes building the page and its overlays.
The page can notify observers inside a nonblocking scope. Keep the registry reference until the frame effect runs.
Outside a build, apply the change immediately so the piano sees the new zoom before layout.

Exercise theme and zoom changes with a temporary preferences file on the isolated runner.
The in-memory profile skips the writer that runs after a player changes either setting.
Click a theme card during a Settings build. A direct preference change skips the input and layout work.
Exercise the full zoom range in a small Settings window and on a high-density piano surface.

On close, commit pending fields and capture the final window placement on the main thread.
Placement capture reads the window's native geometry and can notify preference observers.
Then drain the updater and finish the preference write on the shutdown worker, in that order.
Keep the window and preferences alive until both operations finish.
Use one shutdown bound. Trame's updater stop must wait for placement and DMG cleanup to finish.
If Trame refuses to start the worker, keep the same resources and retry on the main thread.
Pump native events between attempts. If the bound expires, report failure and exit without teardown or restart.

If Settings is still loading, discard the read result instead of starting services during teardown.
Offscreen runs keep preferences in memory. An explicit update restart runs after teardown.
