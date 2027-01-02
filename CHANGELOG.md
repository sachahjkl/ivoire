# Changelog

This project follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and semantic versioning.

## [0.5.1] - 2027-01-02 11:53

### Added
- **Change licence.** Replace an active licence from a key or file. A failed replacement keeps your licence active. Cancel removal before you confirm it.

## [0.5.0] - 2027-01-01 12:35

### Added
- **Optional Store builds.** Ivoire can check purchases and restore access through the Mac App Store or Microsoft Store.
Direct downloads continue to use licence keys and files.

### Changed
- **Seven-day trial.** New trials include all features for seven days. Existing 30-day trials keep their original end date.
- **Text fields.** Search and Settings leave more space between text and the edges of each field.
- **Mac installation.** Finder shows Ivoire beside the Applications folder. The background shows where to drag the app.

## [0.4.1] - 2027-01-01 04:50

### Fixed
- **Opening and leaving Settings.** Ivoire loads preferences in the background so you can close the window during startup.
Leaving Settings applies your edits and cancels unfinished imports.
On Windows, icons and instrument names stay in place when you reopen Settings.
- **Closing and restarting.** Ivoire remembers the window position and closes it while it finishes saving your settings.
If the final save fails, Ivoire cancels the restart. Open Ivoire again to use the installed update.
- **Automatic update checks.** Changing the setting no longer stalls the interface while the updater is busy.

## [0.4.0] - 2026-12-31 18:16

### Added
- **Development credit.** Every page of the Ivoire website shows “Developed in France” next to Froment Software.
- **Signed Apple Silicon updates.** Install updates from Settings and restart Ivoire to open the new app.
- **Pinch to zoom the piano.** Spread two fingers over the keys or score to enlarge them. Pinch inward to see the whole piano again.

### Fixed
- **Responsive closing on macOS.** Ivoire keeps macOS responsive while it finishes update cleanup and saves your settings.

## [0.3.3] - 2026-12-31 11:04

### Fixed
- **Reduce distortion on loud chords.** The stereo limiter holds its gain reduction across nearby peaks instead of reshaping each waveform cycle.
- **Audio resumes after a temporary device stall on Mac.** Ivoire no longer closes the audio output when the device holds all buffers for 250 ms.

## [0.3.2] - 2026-12-31 10:52

### Fixed
- **Keep Settings open when changing themes or zooming in.** Ivoire no longer quits when you select a theme or zoom in until the sidebar folds.

## [0.3.1] - 2026-12-31 10:07

### Added
- **Download Ivoire for Apple Silicon.** The website links to the DMG and its SHA-256 checksum. The app requires macOS 13 or later.

### Changed
- **Clearer piano controls on macOS.** The workshop, register and footer use consistent controls in light and dark appearances. Songbook and Metronome have icons beside their labels, and check marks identify selected controls.
- **Clearer MIDI and OSC panel on macOS.** See the MIDI routes, OSC listener state and take export in separate groups that fit the window and follow its appearance.
- **Ivoire follows the Mac appearance.** You can still select light or dark mode in Settings. The licence screen groups activation and receipt details under the piano logo.
- **Choose a download.** The website offers the package for your computer. Use the arrow to choose another platform.

### Fixed
- **Reduce crackle when a piano sample arrives late.** The piano fades across a sample gap and keeps the note in time.

## [0.3.0] - 2026-12-31 04:04

### Added
- **Apple Silicon support in the source build.** The Mac app includes the piano samples and uses Core Audio and CoreMIDI.
This release provides downloads for Linux and Windows.
Run `ivoire --version` to check the version without opening a window.

### Changed
- **Piano controls on Mac.** Switch modes and record from the window toolbar. Change the language and keyboard layout in Settings.
- **Shorter piano controls and messages.** Settings, licence checks, Songbook imports and MIDI connections now use shorter instructions in English and French.
- **Rysana Mono license on Windows.** The Windows archive includes the license for the default monospace font in Settings.

### Fixed
- **Make Settings and Licence readable on macOS.** Both pages use the selected theme's background and display their titles.
- **Desktop downloads.** The generated website now links to the Linux and Windows archives for the version shown on the page.
- **Keep macOS input responsive while a frame waits.** Piano input, Settings, MIDI and playback continue if Metal has no drawable.
- **Window controls on macOS.** The native title bar keeps the window buttons clear of Free Play, Settings and the licence screen.
- **Cut text in Songbook search.** The search field removes the selected text after the clipboard confirms the copy.
- **Linux licenses.** The portable archive and Nix package now include Trame's license and the notices for its text library, fonts and icons.

## [0.2.1] - 2026-12-18 15:24

### Fixed
- **Keep Settings controls in place when reopening.** Windows keeps the measured text widths on the first frame after returning from the piano.

## [0.2.0] - 2026-12-18 14:47

### Added
- **Play written melodies in Workshop.** Four Jazz 1400 charts include a written part.
Drop a personal MIDI melody onto a saved chart. The Hit Trax preview of *So What* plays as a 12-bar excerpt.
The Songbook identifies chord studies, adaptations and written melodies. Chord studies start with the chords alone.

### Changed
- **Open Licence from the piano.** Press Ctrl+L to enter a key or choose a licence file. The walnut cabinet has its brass inlay again. A fine stroke marks the current chord.
- **Follow the current chord.** The score, playback controls and guided keys share a colour cue. Preview the keyboard layout and hide note names in Piano settings.

## [0.1.1] - 2026-12-16 16:41

### Added
- **Ivoire 0.1.0.** Download the stable Linux and Windows builds with a 30-day trial. Buy a perpetual licence for €29 including tax.
- **Resume checkout.** An Ivoire payment link opens the existing Paddle order and returns to Ivoire for licence delivery.
- **Ivoire license.** The pricing page lists the €29 one-time price, taxes included, and explains how to activate a personal license after the 30-day trial.

### Changed
- **Windows playback.** Ivoire now fills the audio buffer before playback starts and uses the Windows audio engine to convert stereo samples to the device format.
- **Trial terms.** The website distinguishes the unlimited preview from the 30-day trial in Ivoire 0.1.0. The store uses the Paddle product name, Ivoire User License.
- **Workshop screenshot.** The website now shows the current score, hand controls and piano keyboard.
- **Personal License.** The license card and store now use the same name for the €29 perpetual license.
- **Download buttons.** The website shows the Linux penguin and Windows logo next to the platform names.

## [0.1.0] - 2026-12-16 07:53

### Added
- **Acoustic piano mechanics.** Piano notes have a felt hammer attack and a short soundboard resonance. Moving the sustain pedal plays a recorded mechanism sound.
- **Three complete pieces.** Play 32 bars of bossa nova, pop or waltz with written melodies and separate hands. The Songbook marks excerpts and suggests tempos for more imported styles.
- **Piano downloads.** Open Songbook → Piano sounds to install or remove Yamaha C5, Knight upright and Kawai grand. Restart Ivoire to refresh the list. Only installed pianos appear in the register and settings. Steinway B comes with Ivoire.
- **Songbook sidebar.** Combine playlists, tempo, meter and swing with your search. Mark favorites with Ctrl+D and edit personal tags with Ctrl+T.
- **Settings and licence.** Press Ctrl+, to change piano and interface preferences, check your trial or activate a licence.
- **Signed updates.** Portable releases can check for updates on request or once a day. Choose when to install and restart. Nix manages its own packages.
- **Choose what to add to your Songbook.** Drop an iReal Pro HTML export into Ivoire or browse a private online catalogue. Search the list, select charts and keep them offline. Remove saved charts without changing your original files.
- **Zoom the whole instrument.** Use Ctrl with the mouse wheel, plus or minus. Press Ctrl 0 to reset the zoom.
- **Browse the Songbook by category.** Choose Studies, Jazz, Pop, Classical or an imported playlist. Practise a four-chord loop or the chords of Pachelbel’s Canon in the Workshop.
- **Four acoustic pianos.** Start on the Steinway B. Choose the Yamaha C5, Knight upright or Kawai grand from the register without interrupting playback.
- **Windows preview.** Play the stereo piano, practise with the metronome and export MIDI takes on Windows x86-64. Live MIDI ports require Linux.
- **Instrument icons.** The piano emblem identifies Ivoire in the desktop launcher. Symbols mark Songbook, search, playback and the metronome.
- **Search by composer.** Songbook highlights matches in titles and composer names. Enter can no longer select a result from an earlier search.
- **Practice each hand.** Play the chord, its study melody, or both hands together. The practice melody also works with imported charts and follows transposition.
- **Local Songbook.** Save a playlist as `~/Music/Ivoire/Songbook.html` to load it automatically. A file argument overrides it for one session.
- **Metronome.** Set the tempo in Free Play or the Jazz Workshop. Hear a wooden click with an accent on beat one.
- **Integrated title bar.** Drag the walnut header to move Ivoire. Use the window controls at the right to minimize, maximize or close it.
- **Download the Linux preview.** The website offers an x86-64 archive with the piano and setup instructions.
- **Play the website piano.** Try a major ii–V–I in all twelve keys. Listen to the guide tones or play with touch, a mouse or a keyboard.
- **Licence status.** Open the Supporter panel to check local licence status. All playing features remain available without a licence.
- **Connect an instrument.** Play through MIDI or local OSC. Send performances to an external instrument and export takes as MIDI files.
- **Practise jazz changes.** Follow highlighted keys through cadences and five standard excerpts. Transpose the chart or import local iReal Pro playlists.
- **Play and record.** Play up to 64 voices with piano, electric piano or organ sounds. Sustain notes and replay a take.
- **Try a jazz cadence.** Play a ii–V–I on the website and see which notes form each chord.

### Changed
- **Piano controls.** The desktop piano now shares the website’s brushed brass actions, ebony playback switches and ivory selectors. Pressed keys sit lower and keep their original finish.
- **Formula diagnostics.** Builds now report all Formula diagnostics as errors in the project’s sources, tests and tools.
- **Website piano controls.** Ivory chord keys sink as they sound. Amber lamps indicate playback on the ebony switches. Download buttons have a brushed brass finish.
- **Piano accompaniment.** Hear syncopated chords in the bossa nova, arpeggios in the pop verses and a bass note followed by two chords in the waltz. The pedal and dynamics follow each phrase.
- **Independent piano downloads.** Download several pianos at once and cancel each one separately. Open Piano sounds from the Songbook or the menu below the piano key.
- **Online catalog.** Browse the public index without signing in. Verify your email before downloading charts. Add a passkey for a second check. Open a configured private catalogue under Personal server.
- **30-day trial.** Ivoire includes all features for 30 days from first launch. After that, you need a licence to keep playing. Development builds show the countdown and let you dismiss the expiry notice.
- **A dedicated feedback panel.** One caption above the three lights shows the current state. Each dial has its own space for its value.
- **Raised gold lettering.** The Ivoire name has bevelled Cinzel letters. Source Sans 3 Semibold labels the controls. Note names sit clear of the black keys in compact windows.
- **The score sits under two brass clips.** The instrument and hand switches flank the dials on a walnut rail. Playback controls sit beside the song title.
- **Rotary volume and tempo.** Drag either dial or turn the mouse wheel over it to adjust its value during playback.
- **Check your licence on a compact certificate.** After activation, the certificate shows your status instead of the purchase and activation instructions.
- **The header switches share two recessed plates.** The felt meets both sides of the case and casts a continuous shadow over the keys.
- **Practice tempos follow the piece.** Bundled pieces have their own starting tempos. Imported charts use their written tempo or a suggestion. Reopening the current piece keeps your tempo.
- **Selected buttons stay pressed.** The orange mark above active buttons and instrument registers is gone.
- **Read the score on textured paper.** Ink strokes mark the selected title and current chord. Engraved controls group the song, transposition and tempo above the score.
- **Moanin’ piano exercise.** The opening of Bobby Timmons’ swing chart now includes a right-hand pickup and syncopated answers. Select Both hands to practise the exchange.
- **Smaller piano banks.** The four pianos now use 505 MB instead of 2.35 GB. Lossless FLAC preserves all 1,179 recordings.
- **Songbook search.** Place the cursor, select text, paste and undo edits. Search keeps the text you type and matches common Latin accents and apostrophes.
- **Right-hand rhythm.** Swing studies delay offbeat eighth notes. Changes of one quarter note or less use a single attack.
- **Walnut frame.** A continuous brass line surrounds the window. Recessed edges separate the score, register and keyboard.
- **Workshop playback keys.** Play and Loop sit together. The active key drops into its frame and lights up. Press it again to stop.
- **Acoustic piano.** Play 16 velocity layers with full-length stereo recordings, sampled releases, sympathetic string resonance and room reflections.
- **Continuous Songbook.** Scroll through the whole collection with the wheel, trackpad or scrollbar. Select a row with the arrow keys and press Enter to open it.
- **Five piano dynamics.** The piano blends 150 stereo recordings across the keyboard for finer control of attack and tone.
- **Instrument controls.** Select Piano, Rhodes or Organ directly, drag the graduated volume fader, and toggle sustain with the lever or Space.
- **New Ivoire emblem.** A grand piano with an ivory initial identifies the website in the header and browser tab.
- **Recorded grand piano.** The app blends three stereo recordings per sampled key as you play softer or harder. The website uses the same piano.
- **Raised piano controls.** Chord buttons stay pressed while they sound. Playback and download controls have matte edges and a shorter press.
- **New website lettering.** The II–V–I heading and chord symbols use Source Serif 4. The exercise marks the minor chord with a lowercase ii.
- **Matte register switches.** The controls now show their depth through shadows and a visible lower edge instead of glossy highlights.
- **Raised switches and smaller glass lamps.** The active register sits lower and shows an ivory face. Record and Replay keep their positions throughout a take.
- **Glass lamps respond to your playing.** Amber marks the target, blue confirms the chord and red signals a wrong note. The recording lamp lights during a take.
- **English and QWERTY are the defaults.** Switch to French or AZERTY independently from the bottom bar.

### Fixed
- **Moanin’ responses.** The opening answers now rise from G to A flat over B flat and F minor. The suggested tempo is 141 bpm. An explicit chart tempo still takes priority.
- **Playback timing.** Fractional beats stay aligned with the metronome. Shared notes sound until both hands release them. The responses in Moanin’ now stop before the next pickup.
- **Reopen Settings without seeing the piano behind it.** The whole page now repaints when you return from the piano.
- **Clearer feedback lights.** The three labels sit above the volume and tempo values with more space beside each dial in compact windows.
- **Centered switch labels.** The Register and Hands labels now sit above the middle of each group with more space around the lettering.
- **Smoother dials and indicator lights.** The brass rings, tick marks and glass reflections stay clear at fractional display scales.
- **Workshop timing.** The metronome and both hands stay together when the display slows down. Imported charts keep rests and meter changes. A ≈ marks a suggested tempo.
- **Keyboard reflections.** Black keys no longer show thin horizontal seams. The grain, bevels and shadows show the travel of each key.
- **Songbook phrasing.** Search results put imported charts before short exercises. Imported changes follow the bar and meter. Shared chord tones can ring across changes. The right-hand study varies with the harmony.
- **Space now toggles Sustain.** Tap Space again or click the switch to release the pedal. A blue line marks notes that the pedal holds.

[0.5.1]: https://github.com/sachahjkl/ivoire/releases/tag/v0.5.1
[0.5.0]: https://github.com/sachahjkl/ivoire/releases/tag/v0.5.0
[0.4.1]: https://github.com/sachahjkl/ivoire/releases/tag/v0.4.1
[0.4.0]: https://github.com/sachahjkl/ivoire/releases/tag/v0.4.0
[0.3.3]: https://github.com/sachahjkl/ivoire/releases/tag/v0.3.3
[0.3.2]: https://github.com/sachahjkl/ivoire/releases/tag/v0.3.2
[0.3.1]: https://github.com/sachahjkl/ivoire/releases/tag/v0.3.1
[0.3.0]: https://github.com/sachahjkl/ivoire/releases/tag/v0.3.0
[0.2.1]: https://github.com/sachahjkl/ivoire/releases/tag/v0.2.1
[0.2.0]: https://github.com/sachahjkl/ivoire/releases/tag/v0.2.0
[0.1.1]: https://github.com/sachahjkl/ivoire/releases/tag/v0.1.1
[0.1.0]: https://github.com/sachahjkl/ivoire/releases/tag/v0.1.0
