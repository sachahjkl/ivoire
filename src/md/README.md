# Ivoire

The development shell sets `TRAME` to the locked source. During coordinated builds, Trame clears that variable
and checks out the selected tag in `ext/trame`. Use that checkout to keep the tested revision independent of sibling projects.

Search initializes the first UI state on the piano surface. Settings and the zoom check reuse its font faces.
The font store is shared. Reusing the prepared faces avoids a second DirectWrite preview load.

The keyboard is the main surface. A shared key layout keeps pointer hits and painted keys aligned.
Give each playing surface one uninterrupted reflection. Joining translucent strips left dark seams
on the sharps at fractional scales. Bake fine grain and distant reflections into a shared material
atlas. Draw the front lip, bevel and cast shadow at the key's current travel. The physical outline
stays under the pointer while the playing surface sinks.
Use the key shapes and the spacing of the transport in Piano settings. Keep the score and
keyboard legible at reduced height. Use the player's contrast choice for the controls.
Restore the brass inlay around the walnut cabinet and the paired flourishes beside the name.
Recess the score, register and key bed into the same side rails. Let players hide note names
to practise reading the score. Underline the current chord without tinting the paper.
Use the full computer key map in Piano settings. Show the current chord markers and key
bindings without playing audio. Derive contrast from the palette, including in dark mode.
Keep the instrument, practice mode and repertoire independent. The workshop plays any chart.
Search edits take effect immediately. Queue the selection before a cut changes the field.
The clipboard receives the queued text even if the search text changes again.
Categories describe the music, not the controls. Preserve collection names supplied by the
player, across searches and transpositions. Never infer jazz from a chord or the export format.
Mount the title and transposition above the score. Hold the curved edges of the sheet under
brass clips. Keep the notation on warm pressed paper.
Use the same light and materials as the website. Give primary actions such as Songbook
a satin brass face, playback and header switches an ebony face, and hand and instrument
selectors a warm ivory face. Pressing a key changes its depth, never its material.
Light the caps from the upper left. Keep the bevel thin and soften the contact shadow.
Move the engraving with the face. Let the glass lamps show playback. Reserve the richest
contrast for the keyboard and current notes.
Show the active ivory key by its recessed position and shadow. Leave the socket unmarked.
Seat the header switches in two shared metal plates. Give the licence its own brass key on
the piano. The player can enter a key or choose a file without navigating preferences.
The licence desk and Settings share a walnut title bar. Keep the receipt on the desk after
activation. Return to the keyboard only on request, and only while access permits play.
The red felt runs behind the case cheeks and lies over the key pivots. Draw it last so
individual key shadows never break its edge. Fade the contact shadow across the entire bed.
Let Trame own the window zoom. Apply it once, alongside DPI, to the drawing, pointer and
caption regions. Keep the full keyboard visible when the window manager limits the size.
Pinch the playing surface independently of the window scale. Keep the note under the fingers
fixed until an edge limits the view. Pinching back to fit must remove all displacement.
Keep the header and overlays at their original scale. Anchor the register menu to its moving key.
Map the pointer through the inverse drawing transform. Keep the mapping stable during a drag.
Ignore pinches over menus and settings. Never store this temporary view in preferences.
Light the controls from above. Dark cuts in ivory catch a bright lower lip. Raise the gold
lettering above the dark keys. Use Source Sans 3 Semibold for the controls so small counters
stay open. Keep Cormorant on the score. Bake the bevels and reflections of the fixed Cinzel
wordmark into one transparent image. Shape each changing label once for all its layers. Give the transposition
window a matte back and raised brass numerals. Keep music ink flat on the paper.
Mark the current title, category and chord with a pen stroke fitted to the printed text.
Use pressure and a taper to distinguish the mark from the straight rules on the page.
Group the workshop transports like adjacent keys on a tape deck. A recessed key and lit lens
identify the running transport. Keep the stop mark on that key so stopping needs no second target.
Computer keys and pointer gestures can hold the same pitch. Release it only after the last source lets go.
On macOS, AppKit owns a single toolbar. Keep it outside the scaled playing surface.
The instrument retains its keys and score. Use a neutral background and blue selections for the controls.
Keep practice controls next to the keyboard. Leave language and key mapping in Settings.
Use the same hit regions for scrolling, dragging, and playing in both layouts.
On the Mac sliders, a press on the track sets an absolute value. Dragging the number makes fine adjustments.
Keep the macOS window outside the title bar preference binding. Applying a saved value after startup can put the buttons back over the piano.
On macOS, keep a picture due until Metal has a drawable. Keep input, MIDI and transport independent of presentation.
Check an outstanding drawable after a window wake or a native paint request. A screen or backing scale change requests a paint even at the same pixel size.
If Metal returns a retry delay, wait until that deadline. The 4 ms input service deadline does not check the renderer.
Suspend drawing when the window is hidden, minimized or occluded. Check passively to retire requests that no longer match the window.
A covered window can still own one valid drawable. Do not start another request until the window is uncovered.
On reveal, draw the latest state.
On Linux and Windows, the center of the integrated header moves the window. Instrument controls must never begin a window drag.
Use the same layout for pointer coordinates and window controls at every scale.
Space and the sustain switch operate the same latch. Ignore repeats and releases. Keep pedal resonance
visible after key release, separate from held notes so it cannot change the workshop's verdict.
Record timed note events after sustain, so playback needs no physical pedal.
The audio worker owns the voices and the sound device. The interface sends events and never waits for a buffer.
Share the stereo mixer, metronome and note transport between Linux and Windows. Only the device
adapter and native window operations depend on the host. Ship the same offline recordings.
On Windows, send the mixer's float stereo blocks directly to shared WASAPI. The engine
converts to the endpoint format. Prime the queue before playback and after each reset.
Reserve three device periods so a late wake need not interrupt the next period.
Use actual queued frames for the score clock, not the requested buffer size.
Build and test each desktop package on its target system before publishing it.
Use the same optimized application build for the distribution test and the desktop archive.
The piano register opens a dropdown. Start with the Steinway B. Let the player switch between
the Steinway B, Yamaha C5, Knight upright and Kawai grand during a song. Keep each sounding
voice tied to its own recordings until release. Rhodes and organ remain separate register keys.
The three VCSL instruments use their own recordings and release noises. Match the audition
levels across sampled keys without flattening the dynamics of the performance. A rapid
restrike can meet a string still in motion. Preserve part of that decay rather than restarting
the same isolated attack. Keep MIDI velocity under the player's control.

Store each piano as lossless FLAC. Keep random access to each recording and prime the
attack before playback. Decode ahead off the mixer. Do not expand whole banks to disk or
reserve their full decoded size in physical memory. Preserve every stereo sample and index field.

Use Accurate Salamander 6.3 for the Yamaha C5. Preserve its recorded stereo envelopes, sample
rates, key tuning and level corrections. Select an actual strike at each velocity. Mixing different
strikes introduces phase cancellation as the strings drift. Let bass notes ring beyond seven seconds.
The damper leaves a short recorded resonance. The undamped treble continues after key release.
Give the dry close microphones a quiet stereo room response, separate from the mechanical release.
Keep preparation, file access and allocation out of the mixer.

Protect headroom with a stereo-linked limiter. Keep its gain reduction over nearby
peaks so it does not follow individual waveform cycles. Recover to unity without
changing the volume of a signal that never reaches the limiter. Use no lookahead.

Each built-in study owns its category. Pop and classical exercises use three-note chords;
do not add a seventh or double the root to satisfy a four-slot representation.
For diatonic major triad exercises, spell the notes and chord roots in the transposed key.
The first chord supplies the tonic. An imported chart can change keys, so this rule stays local.
Practice pairs a chord symbol with a playable voicing, a function and a next chord.
Give the right hand a short melodic study derived from each chord. This works even for charts
without a melody. Separate hand targets keep the harmony and the upper line playable in isolation.
Two knurled rotary controls flank the feedback lamps. Keep the register on the left and
the sustain latch on the right. Center each group name over its full switch plate.
Leave clearance between the lettering, the bevel and the switches.
Reserve a column for each dial and its value. Between them, the three lamps share one
caption above the lenses. Only one state is active. The caption identifies it without colour.
Bake directional lighting, machining marks and reflections into a small material atlas.
Filter dials and lamp lenses with mipmaps. Single samples miss narrow brass rings at
fractional display scales. Leave transparent gutters around each lens so adjacent colours
stay separate. Keep lettering and movable pointers at the display resolution.
Rotate only the pointers. Draw the four visible rails instead of shading a hidden slab
behind the keyboard. No per-pixel lighting work belongs on the interface thread.
Drag up or right to increase a value. Start at the current value so grabbing a knob never
changes it. The wheel adjusts the hovered knob. Ctrl+wheel always zooms the instrument.
The audio worker counts metronome beats in frames. Keep the fractional beat when the tempo changes.
The demonstration and click must share that clock. A late screen update must never move the
next downbeat. Keep rests and meter changes in musical time. At a loop boundary return to the
written first beat rather than accumulating display delays. A short change need not fit three
new attacks. Use a single right-hand note for changes of one quarter or less in both practice
and playback. Swing the offbeat on whole beats only when the chart names a swing style.
Start a demonstration at the selected change's position in the bar. Accent the first beat of each bar.
Mark an inferred practice tempo with ≈ until the player sets a speed. An export can specify a style without a tempo.
Keep manual tempo changes on the current piece. On a change of piece use its supplied tempo,
then its arrangement or lesson suggestion, then its style. Use 90 bpm for unknown styles.
Keep the written grid separate from performance timing. In the 1958 arrangement of Bobby
Timmons' Moanin', the ensemble answers on beat three and the swung upbeat of four
([Kyle Punt, recital notes](https://scholarworks.uni.edu/etd/1213)). The grid puts F on the next
downbeat. Anticipate that attack only for the matching stop-time figure. Give each response
one right-hand attack. Do not shift the metronome, bridge or solo changes.
N.C. silences the accompaniment, not the soloist. For the matching opening, model the trio's
pickup and answer as a piano exercise. The 90-second previews of
[The Best of Bobby Timmons](https://music.apple.com/us/song/6840087703) and
[This Here Is Bobby Timmons](https://music.apple.com/us/song/6780567969)
give a median of 141 bpm over sliding 12-second windows. Keep a supplied tempo.
The three exposed responses in the first preview move from G to A flat.
Use F minor for that reply only, rather than doubling A natural from the chart.
Split the call into playable gestures and
leave the left hand silent during them. The pickup precedes the first full bar.
Mix the wooden click after the instrument voices. Only note events go to takes and MIDI output.
Open the Songbook offline. Discover the player's installed collection at startup when no export is specified.
Compare physically held pitch classes, not sustained sound or the demonstration. Accept inversions and reject extra notes.
Advance once per gesture. Distinguish the suggested keys from the player's correct notes and mistakes.
Short, labelled study passages keep harmonic changes visible without scrolling a score.
Imported charts carry changes, not recorded performances or lead melodies. Follow the written bars,
meter and tempo where available. Base the exercise on nearby harmony and voice leading rather than
restarting the same arpeggio at every change. Preserve the written first chord even if several songs share it.
Do not pass an invented line off as the theme. Identify chord studies, adaptations and
written melodies in the Songbook and Workshop. A chord-only chart starts with harmony;
the player can explicitly select a right-hand study. Respect an explicit hand choice across songs.

Attach a written melody to the exact chart digest, never just a matching title.
The library worker can read a personal monophonic Standard MIDI file in quarter-note
time. Keep it local. Align its notes to the chart clock, preserving rests and durations.
Reject ambiguous polyphony instead of guessing which track is the theme.
For the exact Hit Trax HO0449 preview and So What chart, use the known bass and
trumpet channels. Remove the count-in. End each bass note at the next attack
when the voices overlap. Keep the two chord responses and loop only the 12 bars
in the preview. Neither the file nor its performance belongs in the catalogue.
For bundled melodies, check the source, form and key before enabling a match.

New direct trials last seven consecutive days from the first unlicensed launch.
Existing trials keep their original 30-day deadline. Never restart an expired trial.
Trame owns the offline clock and records. Keep the same program folder and both paths:
`trial-v1` in the state directory and `trial-copy-v1` in the configuration directory.
Use the legacy term only for records that predate stored durations.
A verified licence takes priority. Wait for the licence check before starting a trial.
Keep the current receipt visible while the player enters a replacement key or chooses a file.
Use the same Trame workers for activation and replacement. They verify the candidate before
writing it. A failed replacement leaves the current licence and access intact.
Show errors below the form actions. Keep replacement separate from removal.
Arm removal with one click and commit it with a second click. Cancel or Escape disarms it.
Leaving the desk discards the draft and disarms removal.
Show the remaining days from the record so the interface respects both terms.
Check the first launch and the latest observed time on a worker. Reject damaged records
and clock rollback. Use elapsed time as a floor while the program runs. A local trial cannot
resist deleting all records or rebuilding public source. A stronger guarantee needs an
external authority that remembers trial starts.
Development builds show the same countdown and expiry card but always allow play.
Keep their records separate. Select enforcement at compile time for distributed builds.
On expiry, stop sound and playback and keep licence instructions, the site and exit available.
Use Trame's offline signature check and a separate product identity. Sell one personal,
perpetual licence for €29 including tax. Use Ivoire User License for the Paddle product.
Display Personal License for the edition and keep the signed
edition ID `supporter`. Generate the production Worker mapping from the checkout price.
The product ID identifies the catalogue entry, not a purchase or an entitlement.
Keep the last released version in `src/product/product.fm` until the next notes are assembled.
Use Trame to check the roadmap, fragments and release history against that version.
Prepare the next stable version locally so the maintainer can review the notes and version
together before signing or publishing anything.

The website links to the stable archives and opens Paddle for a new purchase.
Publish the exact CI archives used for the checksums and signed executable manifests.
A tag build must never replace a release asset, even when the source revision matches.
The Ivoire Worker issues and delivers the licence. Keep the receipt page available if sales
pause after a payment. The desktop never handles payment data.

Place the development credit next to the Froment Software name on every site page.
Draw the decorative flag as SVG so it stays visible without flag emoji support.

The shared Paddle account has one default payment link for several products.
Resume an existing Ivoire transaction on the Ivoire checkout page so completion returns
to the right licence service. Never start a new order from the resume page.
Allow both the old site and the Froment origin to fetch receipts during the move to `/ivoire/`.

The Songbook keeps browsing separate from changes to the library. A dropped iReal file
opens a review sheet. Local imports, online downloads and removal share the same selection
model. Confirm before changing the library. Keep an existing launch file read-only.
Store the selected decoded iReal records, not rendered voicings. Identify a chart by the
SHA-256 of its decoded record so two arrangements with the same title remain distinct.
Prepare a new library on a worker and publish it between frames. Never change a playing
song's identity when a batch changes the order. Reclaim obsolete snapshots off the UI thread.

The default catalogue is a public HTTPS registry. Anyone can browse the index.
Run one Go service under Nomad on the homelab. The shared GitHub workflow signs
the OCI image and deploys its digest. Traefik owns HTTPS. Trust only its exact
bridge gateway for the client address. Nomad probes the health path without the
public Host header. Keep the Host check on every other path.
Keep the SQLite database and read-only charts on a persistent host volume,
outside the image. Mount the email token from a job-scoped variable. Send codes
through Cloudflare's Email Sending API. The browser only handles the account UI.
Require a verified account to download public charts. Keep publishing outside the
reader API. Only publish charts that are cleared for redistribution. A private
directory remains a separate source and never receives a public session token.
Use the system browser to verify email and enrol a passkey. Require the passkey
after email verification on subsequent logins if the reader enabled it. Pair the app
with a short-lived one-use device code. Keep access independent of the piano licence.
Fetch the index only on request.
Each line in index.tsv holds a lowercase SHA-256, title, composer and playlist, separated by tabs.
Fetch charts/<digest>.ireal only for selected rows. Verify the digest before parsing.
Publish chart files before the index. Keep private addresses in local settings and keep
private charts out of the source tree, downloads and public site.

Show sidebar selection with paper and ink colors only. Never add a decorative edge stripe.
Give the Songbook a permanent sidebar. Separate collections, musical filters and
personal tags. Keep tags local and key them by chart digest, not by row number.
Compute counts and filter results when the index changes. Draw only visible rows.

Use Trame's settings registry and standard pages. Apply the same preferences to
the piano and settings, save on a worker and use the standard per-user folders.
The piano and settings share a render target. A piano frame replaces the pixels
that Trame tracks for partial redraw. Repaint the entire first settings frame
after the piano, even when the controls and window size did not change.
Compare that first frame with a full redraw of the same reopened settings.
The layout before closing can use different text measurements after a zoom change.
Resolve an unrelated text measurement between closing and reopening. The first
reopened frame must retain the exact widths of the controls already measured.
Trame owns licence verification and storage. Keep signed updates in Settings.
Never replace a package managed by Nix. Trust only signed releases for
the matching product and platform. Keep development builds outside automatic installs.
On Apple Silicon, delegate bundle replacement to Trame. Use the same update key and stable channel as the other platforms.
An installed update is ready at the next launch. After teardown, a separate worker calls Trame's `setup.launch`.
Retry only if the worker did not start. A second launch request can open another copy of Ivoire.
Trame resolves the enclosing bundle and opens it through Launch Services.
Automatic checks never install it. Do not mix the direct update channel with App Store entitlements.
On a preference change, publish check-only or off together with the stable channel.
Prepare the updater on the preference reader. Startup checks process restrictions and creates a thread.
If the task pool refuses the read, close both interface states without entering the window loop.
Until the interface accepts the result, the reader owns the updater. A discarded result stops it before releasing preferences.
Bind the accepted updater to the UI chores pool before the first poll, outside a frame.
UI initialization starts the pool. Stop the updater before stopping the pool.
The interface must not wait for the updater mutex. If publication fails, retry on the next poll.
Exercise both preference values with a running pool while a test worker holds the updater mutex.
Initialize the test channels through the real updater constructor. Use a Nix path to prevent network work.
Only the mutex test resets the workerless instance to idle with automatic checks off and its original channel selected.
Managed installations keep their stopped policy. Test them separately.
Release the mutex when polling returns or when the barrier expires, so a regression cannot stall the suite.
Run the Linux and Windows update tests with the entire application module. Restart shares the shutdown clock and worker with Settings.

Select one distribution channel at build time. See [Store builds](../../docs/store-build.md).
The Mac App Store uses the numeric app ID and non-consumable product ID from App Store Connect.
Keep the bundle ID `software.froment.ivoire`. The Microsoft Store uses the package family and durable add-on ID.
The store owns updates. Keep the piano's settings and direct licence files intact.
Only a completed, verified negative read can start a seven-day trial. Isolate that clock in
`ivoire-app-store` or `ivoire-microsoft-store`. Neither store inherits direct trial records.
An inactive base licence, a failed read or an identity mismatch cannot start a trial.
Trame's session owns callbacks. Stop it before closing the settings reply queue.
Keep the purchase controls on the licence desk. Cancellation and pending approval do not change access.
Only a verified current entitlement can grant Store access. Refresh it on activation and transaction updates.
Do not convert it into a permanent local key: refunds must take effect after the next verified read.
Keep Store purchase and restore actions separate from the direct build's trial, Paddle checkout,
licence files and updater. Never infer a purchase from a local preference or from the installed bundle.

The repertoire combines the bundled lessons and the player's local iReal exports. Parse and index the collection
on a worker. Index both title and composer. Only display matches for the current query so that
Enter cannot open a stale result during fast typing. For a search, wait for the local results and
put full charts before bundled excerpts. Keep the lesson order when browsing without a filter.
Show the matching text in context, even near
the end of a long title. The Songbook uses the same immediate drawing surface as the piano.
Treat the search field as an editor from the moment the Songbook opens. Preserve the typed
case and keep the caret visible. Keep selection and undo history separate from the result cursor.
Use Trame's single-line editor. Route text editing before piano shortcuts. Up and Down move
between results. Left and Right edit the query. Keep clipboard access off the interface thread.
Send clipboard write confirmations to the editor so it can finish a cut. Keep paste replies
separate. The offscreen check pumps the editor and window until the process clipboard confirms the write.
Ignore case, accents and punctuation variants when matching titles. Map each match back to
the original text so the highlight stays aligned with accents and apostrophes.
Constant row height lets the view address any visible row directly from a pixel offset without
measuring other rows. Clip partial rows. Use the same offset for drawing, hit testing and the thumb.
Keep the keyboard cursor separate from the open chart and reset it when the query changes.
The query state distinguishes pending results from no results. An empty query maps directly to all IDs.
Teach playable reductions of extended symbols and preserve their original meaning
in the chart. The practice sequence is not an accompaniment arrangement.

The cabinet uses walnut grain, brass details, raised keys and a felt rail. A warm ivory score replaces
the dark control panel. Burgundy ink marks the current chord. Each staff shows the actual practice
voicing. The heads show pitches, not durations. The site opens with a concert photograph.
The Ivoire mark combines the curved rim of a grand piano with an ivory initial and brass strings.
At tab size, the outline and initial carry the design without the fine strings.
Its walnut keyboard highlights each sounding pitch. Recessed register switches distinguish the cabinet
controls from the printed score. Keep reflections softer than those on the glass and piano keys.
The lower edge shows the travel of each switch. Small glass lenses
show the key colors without drawing a filament at a scale where it looks like a symbol.
Amber requests a chord, blue confirms it and ruby warns of an outside note. Only the player's
held keys drive the feedback. Playback and sustain cannot earn a correct chord.
A visitor can play the keys, transpose a major ii–V–I, and isolate the two inner voices.
Keep the piano within reach on the opening screen. The same voicings drive the chord names,
the highlighted keys and the listening exercise. The heading names the II–V–I family.
In the exercise, lowercase ii denotes the minor chord. Use firm, tapered serifs for chord symbols
so the Roman numerals stay distinct at small sizes.
Use the English Workshop test capture for both the website preview and its enlarged view.
Keep the native aspect ratio so the score and keyboard match the desktop layout.

Website controls use the instrument's materials to distinguish actions. Brushed brass
marks downloads and navigation. Ebony switches have a glass lamp for playback.
Ivory chord keys sink into the walnut without changing colour. Light comes from above
and to the left. The contact shadow closes as the key travels. Reserve the travel
inside the frame so the keyboard never moves.
Show the detected platform and its requirements on the direct download. A native disclosure keeps all
three links available without scripts. On mobile, let the visitor choose a desktop platform.
Keep the platform names beside their icons. The archive contains the application and its font
licenses, not the Nix build environment. The Windows archive includes Trame's embedded
monospace font license because the settings share Trame's text faces.
The Linux executable links Trame's text library. Resolve its notices from the same Cargo lock as the build.
Keep the notices under `licenses/trame` so the MIT licence in that folder clearly applies to Trame.
Check the committed notices when packaging. Nix can then install them without fetching crates in the build sandbox.
Describe the trial for the linked build only.

MIDI and local OSC feed the same note state as the computer keyboard. Keep sources and channels distinct
so releasing one never silences another. Only local gestures and playback go to MIDI out to prevent feedback.
Device discovery, protocol parsing and file export belong on workers. OSC is opt-in and limited to loopback.
Use standard MIDI files for portable takes. Preserve the final duration even if recording ends with keys down.

English is the default for controls, lesson text and pitch names. A French catalogue supports the same
lessons. Imported titles and chord symbols are data, never translation keys. Keyboard layout is independent:
switching language during a take must never change which key releases a note.

Complete pieces have a written melody, contrasting sections and a final cadence.
The score supplies the same pitches and beat positions to practice and playback.
Keep studies and excerpts identifiable. An imported chord chart alone cannot
establish the recorded melody or the exact tempo of a performance.

Ship Steinway B as the default acoustic piano. Offer Yamaha C5, Knight and
Kawai as separate downloads in the Songbook. Verify each file before publishing
it in user data. The audio worker opens banks at startup. Both selectors use
the set it accepted, with stable instrument IDs across installations. Restart
after a bank change so playing voices never lose their backing file.
Each piano owns its transfer, progress, cancellation and file lock. A slow
download must not prevent another piano from finishing. Keep the download
manager reachable from the piano register and the Songbook. Anchor the
register menu to its key, clear of the title bar and the score.

An acoustic piano moves air through its case as well as its strings. Couple
the low hammer impact to register and touch. Let it excite a short wooden
resonance, distinct from the room tail. Use recorded pedal movements once
per transition. Keep the mechanism out of the electric instruments. Shape
the accompaniment with the phrase and lift the pedal before a rest or a
change of harmony. Keep written attacks and the practice click on the grid.

The download page, three packages and Mac checksum use the product version. Publish the generated page
to the separate Pages repository only after all downloads pass verification. A failed release
must leave the previous downloads available.

## Mac installation

Keep the wheat engraving in the Ivoire repository. The image contains the product name and installation text.
Trame supplies the Finder layout. Keep the artwork outside the signed application.

## File Index

- [Native build](features/build-darwin.md) — Package the piano and its sample bank together.
- [Score](features/mac-score.md) — Keep notation and practice actions together.
- [Native toolbar](features/native-toolbar.md) — Route AppKit actions to the piano.
- [Settings](features/mac-settings.md) — Keep preferences and licence controls outside the instrument.
- [MIDI and OSC panel](features/mac-ports.md) — Show the virtual MIDI routes, OSC listener and take export.
- [Audio output](features/audio-darwin.md) — Feed the shared synthesizer into Apple audio devices.
- [MIDI](features/midi-darwin.md) — Connect instruments through CoreMIDI.
