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

Read the preference profile and start its writer on the loading worker before posting the result.
Keep the registry and writer at their final addresses. A missing profile still needs a writer for future changes.
Bind the writer's window wake target once when the interface adopts the profile, before its first save.
Keep refused changes pending for another turn. If wake binding fails, keep the same writer and the normal save loop.
Prepare the updater on the same worker. Let the interface accept it only when the settings result arrives.
Apply the saved emoji font source before posting the result. The interface begins drawing after it adopts the result.
Apply interface settings and attach their observers on the interface thread.
An in-memory profile starts neither a writer nor an updater.
If the startup task cannot enter the pool, close the initialized states and report startup failure.

Apply Ivoire preferences after Trame finishes building the page and its overlays.
The page can notify observers inside a nonblocking scope. Keep the registry reference until the frame effect runs.
Outside a build, apply the change immediately so the piano sees the new zoom before layout.
Leave the Settings page before hiding it or switching to the licence. Commit pending fields and cancel unfinished imports.
Finish building the outgoing Settings frame. A frame with only the title drops the previous layout for the page controls.
On Windows the icons and instrument labels then move between the first two frames after reopening.

Exercise theme and zoom changes with a temporary preferences file on the isolated runner.
The in-memory profile skips the writer that runs after a player changes either setting.
Click a theme card during a Settings build. A direct preference change skips the input and layout work.
Exercise the full zoom range in a small Settings window and on a high-density piano surface.
Send a pointer leave when closing Settings in the reopen test. A previous theme click can leave a tooltip pending.
Keep the first reopened image in the pixel comparison. Tooltip timing is separate from redraw.

On close, leave Settings and capture the final window placement on the main thread before withdrawing the window.
Placement capture reads the window's native geometry and can notify preference observers.
Withdraw the main window even if the native platform reports it closed. Withdrawal dismisses native panels.
Once the native pump reports a close, stop adopting pending replies.
On Wayland, retain the native surface until the renderer releases it.
Request audio stop from its producer thread. Stop reading Piano and Settings input after shutdown begins.
Cancel the search paste. Close the Settings and Songbook reply queues before ending either interface state.
Trame retains file picker writes when it ends a state. Finish them on the shutdown worker.
The shutdown worker discards replies from both queues before waiting for either state's font jobs.
A discarded reply can release work that still borrows fonts in the other state.
On the shutdown worker, wait for the last demonstration lookup before stopping the library.
Stop MIDI, OSC, take export and trial work in their existing order.
Then drain the updater and finish the preference write, in that order.
If the final preference write fails, cancel the requested restart and release its path on the worker.
Report the write failure without preventing normal teardown. An earlier error notification does not make the final write successful.
Wait for both states' font jobs on that same worker, even during offscreen shutdown.
Stop the shared task pool last. The updater uses it to wake its worker after a preference change.
Finish both interface states on the main thread before releasing their themes, the renderer, the window or the fonts.
Pump native events without dispatching new application input.

Admit one 10-second Trame shutdown scope before removing the drop target, toolbar or any other native resources.
Keep that scope armed until the window and fonts finish destruction. Apply it to offscreen runs and incomplete startup.
Pass the same deadline to Settings. Give the worker and the final task pool stop only the remaining time.
Retry a refused scope without retiring resources or extending the deadline.
Trame's updater stop must wait for placement and file cleanup to finish.
If admission is refused, wait up to 25 ms before retrying. Pump native events only during an admitted worker phase.
If the task pool cannot stop, exit without releasing resources that work can still borrow.
Expiry after scope admission exits with code 124, including between worker calls and during a native destructor.
Discard any restart request when shutdown cannot finish.

An abandoned reply only signals that loading ended. The loss callback can also run on the interface after submission refusal.
During shutdown, discard both reply queues before waiting for this signal.
If the interface did not adopt the result, stop its updater on the shutdown worker before closing and joining its writer.
Release the unused profile only after its writer has stopped. Keep the window alive until the task pool stops.
Offscreen runs keep preferences in memory.
After teardown, use a Trame worker to launch a requested update. Give this stage its own 12-second budget.
The budget covers admission retries, the Launch Services request and its cleanup.
Transfer ownership of the executable path to this stage. Release it after completion or final refusal.
Retry worker admission only. Check the deadline again on the worker before calling the launcher.
If the launcher fails, report it and leave the installed update for a manual launch.
Test a refused start and the final preference write without opening a window or touching the application updater.
Compare thread identifiers to verify that the final write is drained from the worker.
Use a real Settings font job that waits for the discarded Songbook reply to prove the cross-state order.
Test a successful write and a failed write with local files. Consume the failure notification before closing the writer.
Use a recording launcher and a controlled clock for restart tests. Never start a child process in those tests.
Use temporary profiles to test an in-flight read, an abandoned reply, a refused submission and a missing profile.
Check that scope admission can retry, that it rejects nesting between worker calls and that an incomplete startup retires inside the scope.
