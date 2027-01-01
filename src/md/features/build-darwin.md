# Native macOS build

Resolve Trame from the root input in the lock file. Nix can suffix a dependency's node name.
Pass the compiler artifact ID from the Linux job to the Mac job.
A retry of the Mac job alone must use the compiler from the successful Linux job.

Keep compilation independent of the Steinway bank. Trame checks the executable's version before packaging.
Use Trame's arm64 target and deployment version for the decoder so it matches the Formula object and native text library.
Trame owns the Metal link. Ivoire links its AudioQueue adapter and the audio and MIDI frameworks.
Test the queue with simulated buffer returns before linking the application. This keeps the test independent of the runner's audio hardware.
Only the release build enforces the trial.
Publish the verified Apple Silicon DMG with a separate SHA-256 checksum. Disclose the local signature before download.
Keep the tested DMG bytes for the checksum, signed update and tagged download.
Use the version in the DMG name for signed releases. Keep published tag assets at their original URLs.
Keep manual installation available alongside signed updates.
The version query must run before device discovery and window creation.
Offscreen tests use the Metal device because macOS has no software Metal adapter.
Linux also runs the appearance test with a temporary profile. The default profile alone skips the theme and zoom changes
that can affect the first frame after reopening Settings. Compare every pixel with the next full redraw.
Run startup and shutdown in separate test processes. Each process owns its task pool and runs the AppKit pump on its main thread.
Check both test counts so a missing group cannot silently pass the Apple build.
Exercise a new profile, a refused read and closure before and after the reader queues its reply.
Check that native cleanup and worker calls share one deadline, including when startup stops partway through.
Release that deadline before the separate restart attempt.
Check that closing Settings cancels pending imports and preserves window placement.
An earlier write error must wake the interface without cancelling restart after a successful final save.
Cover both the final write and an error already reported to the interface. Use a test launcher to count restart attempts.
After Trame tests the installed window, relaunch the same private DMG copy with `setup.launch`.
Keep the caller alive while the relaunched process reports its executable path and launchd parent.
Use Trame's bounded bundle probe so the restart check needs no desktop input or separate DMG installation.

Stage the bank as a regular file in `build/resources` so the bundle works away from the build machine.
Share the Linux licence list and directory layout. Keep Trame's licence and notices together under `licenses/trame`.
