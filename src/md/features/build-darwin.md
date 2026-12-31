# Native macOS build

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
Run the settings shutdown regression on the test process's main thread. The shutdown pump requires AppKit there.
After Trame tests the installed window, relaunch the same private DMG copy with `setup.launch`.
Keep the caller alive while the relaunched process reports its executable path and launchd parent.
Use Trame's bounded bundle probe so the restart check needs no desktop input or separate DMG installation.

Stage the bank as a regular file in `build/resources` so the bundle works away from the build machine.
Share the Linux licence list and directory layout. Keep Trame's licence and notices together under `licenses/trame`.
