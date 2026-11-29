# Introduction

ld-analyse is a graphical application originally designed to assist with the analysis of LaserDisc images decoded by ld-decode but now supports a wider range of uses including analysis of video tapes and decoded raw composite sources.

The primary file-type is TBC (time-base corrected) video files containing the raw NTSC or PAL fields.

TBC files are usually identified by the `.tbc` & `_chroma.tbc` file-extensions. The Y/C pair that decode-orc writes, `.tbcy` (luma) and `.tbcc` (chroma), is opened too (either file of the pair opens both); its metadata is that of the `.tbc` (`.tbc.db` or `.tbc.json`).

A `.stack` stacking session can be opened too, and shows the stack of its sources as they are stacked (see below).

The application also presents source and tool-chain metadata (supplied by the TBC's metadata file, `.tbc.db` or `.tbc.json`; for a CVBS capture, `.meta` and its companion `.cvbs.db` or `.cvbs.json`) that provide additional details about the TBC file's contents such as VBI data and TV System.


# Command line


Note: The input file name is optional (you can either specify it from the command line or use the GUI once the application is running).

Colours and widget style are chosen in View > Theme and View > Style (see [The View Menu](#the-view-menu)) and remembered between sessions. `--force-dark-theme` forces the dark theme for one session without changing that setting, and Qt's own `-style <name>` option (for example `-style fusion`) overrides the style.

Syntax:

ld-analyse \<options> \<input TBC file name>

```
Options:
  -?, -h, --help      Displays help on commandline options.
  --help-all          Displays help, including generic Qt options.
  -v, --version       Displays version information.
  -d, --debug         Show application debug messages
  -q, --quiet         Suppress info and warning messages
  --force-dark-theme  Force dark theme regardless of system settings

How the source is shown when it is open (the buttons of the bar change it after, as usual):
  --chroma            The chroma decoder on (the Source/Chroma button)
  --view <view>       frame, split, field or deinterlaced (the view button)
  --aspect <aspect>   dar (4:3 or 16:9, as the source is) or sar (the samples as they are) (the aspect button)
  --zoom <zoom>       field (half the original size), 1, 2, 3, or a factor between 0.34 and 3 (the zoom buttons)

Options for video piped in (input is -), which comes without metadata:
  --input-format <format>       tbc (fields, the default) or cvbs (frames, as decode-orc writes them)
  --system <system>             The video system: pal, ntsc or pal-m (required)
  --black-level <number>        TBC: the black16bIre of the capture (default: the standard level)
  --white-level <number>        TBC: the white16bIre of the capture (default: the standard level)
  --subcarrier-locked <yes|no>  Whether PAL was sampled locked to the subcarrier (default yes for CVBS, no for TBC)
  --sample-encoding <encoding>  CVBS: u10 (the default), u16, tpg21 or s16
  --buffer-frames <number>      The size of each of the two buffers (see below), in frames (default: 5 seconds of video)
  --throttle                    Hold the producer back to the pace of the viewer instead of overwriting old video (for a file, or a decoder that is not live)
  --monitor                     Piped input: a monitor, for video that comes a frame now and then (see below)
  --ignore-map                  Read the capture as it is, though its metadata keep a map (the frames in the order of the disc, from ld-discmap)

Arguments:
  input               Specify input TBC or CVBS file, or - for video piped in
```

# Opening a Time-Base Corrected (TBC) video file

To open a TBC file for analysis, click on the File menu and select open

![](assets/ld-analyse_Open_TBC_file.png)

This will display a list of available files filtered by the .tbc extension.  Simply double click on the required TBC file to open it.

You can also **drop a file on the window** when nothing is open: a TBC, CVBS or LDX capture, or a stacking session. If several files are dropped, the first one that ld-analyse can open is opened. A capture that is already open stays: the drop is ignored until it is closed.

If you decoded a videotape using vhs-decode, then you will have two TBC files, one for luma and one for chroma - you can select either of them and ld-analyse will open both automatically.

# The ld-analyse main window

Once a TBC file is opened the main window provides a view of the currently selected video frame as well as information about the current frame.  There are two primary frame views selected by the 'Source' button which changes to 'Chroma' when clicked to indicate the currently selected viewing mode.

When 'Source' is selected the main window displays the raw frame data (which is grey-scale) including both visible and non-visible picture information:

![](assets/ld-analyse_Main_Window_source.png)

When 'Chroma' is selected the main window displays the frame data after processing with the chroma-decoder (the chroma-decoder is responsible for processing the raw frame into a colour image):

![](assets/ld-analyse_Main_Window_chroma.png)

The analyser also allows the source to be viewed in one of three aspect ratios.

'SAR 1:1' is the Source Aspect Ratio (the frame is displayed as represented by the source TBC file) and is shown in the chroma example above.

'DAR 4:3' shows the frame as if the Destination Aspect Ratio was 4:3:

![](assets/ld-analyse_Main_Window_DAR43.png)

'DAR 16:9' shows the frame as if the Destination Aspect Ration was 16:9:

![](assets/ld-analyse_Main_Window_DAR169.png)

The displayed frame (as source or chroma) is made up of two fields that form alternate 'lines' of the image.  These fields are referred to as 'first' and 'second' fields denoting the order in which they should be interlaced in order to form the desired image.

The main window shows information about the first and second field including the field numbers in the main window's status bar. The status bar will also show the timecode from LaserDisc VBI and VITC if available.

The order of the field lines can be reversed if required.  Please see the section 'Normal/Reverse field order' below.

## Understanding the make-up of a frame

The decoded frame is made up of several distinct areas.  The following diagram shows the location of the main areas (please see the PAL and NTSC specification documents for more detailed descriptions of the frame contents):

![](assets/ld-analyse_Annotated_video_areas.png)

* VBI - The Vertical Blanking Interval or VBI is the an area that is used to store general information about the frame/field including timecodes and picture numbers.
* VITS - Vertical Interval Test Signals are a set of signals designed to assist with testing
* VSYNC - The Vertical picture synchronization pulse
* HSYNC - THe Horizontal picture synchronization pulse
* Colour burst - a timing signal used to corrected decode colour from the field line
* Visible area - The area of the frame which is usually visible on the end-system device such as a TV set

## VITC - Timecode Readout

`ld-process-vbi` can scan for common [SMPTE VITC Timecode](https://github.com/oyvindln/vhs-decode/wiki/VITC-SMPTE-Timecode) and add that to the metadata if the data is detected you will see the `HH:MM:SS:FF` readout automatically, this is the exact hour/min/sec/frame information the for current frame displayed at the bottem, typically this is runtime on commercial media or time of day information on prosumer/broadcast tapes.

![](assets/ld-analyse_VITC_readout.png)

## Frame navigaion and analysis controls

The most common controls are present on the main window under the frame slider-bar:

![](assets/ld-analyse_controls.png)

The button in left to right order are:

* Current frame number
* Previous chapter / start of source
* Back one frame
* Forwards one frame
* Next chapter / End of source
* Zoom in
* Zoom out
* Reset zoom
* Interactive oscilloscope

If the source TBC contains chapter numbers the start and end frame buttons will move back/forth one chapter at a time, otherwise the chapter buttons will advance to the beginning or the end of the source.

Note that clicking on the 'interactive oscilloscope' button opens the line oscilloscope.  When the interactive oscilloscope button is activated it is possible to click in the frame viewer to highlight the required line in the line scope.  It is also possible to click-drag the mouse to interactively display video lines (both in the oscilloscope window and the main window).

![](assets/ld-analyse_Oscilloscope.png)

## Highlight dropouts

Dropouts are temporary losses of signal caused by dirt, damage, scratches or other defects on the originally sampled LaserDisc or other source media.  ld-decode detects areas of dropouts during the decoding process.  These detected areas are shown in the currently selected frame.  Red lines represent dropouts in the first field of the frame and blue lines represent dropouts in the second field.

Dropouts are highlighted by clicking on the 'Dropouts Off' button which will then change to 'Dropouts On' (clicking again reverses this action):

![](assets/ld-analyse_Highlight_dropouts.png)

A frame that ld-discmap could not number is written with a dropout over every line of its two fields. It is not a dropout of the capture: it is not highlighted, and the dropout analysis windows count it as having none.

## Source selection

For TBC files produced by ld-decode, this button will say 'One Source' and be greyed out.

If you opened a TBC file produced by vhs-decode, where luma and chroma are stored in separate files, this button allows you to cycle between three different modes:

* 'Y+C Sources' - View the sum of the luma and chroma signals (i.e. the full composite signal; the usual mode)
* 'Y Source' - View only the luma signal
* 'C Source' - View only the chroma signal

## Normal/Reverse field order

Some sources are mastered with the expected field order reversed.  This causes ld-analyse to combine the wrong fields and the resulting frame is a mix of two adjacent frames.  Clicking on the 'Normal Field-order' button reverses the displayed field order:

![](assets/ld-analyse_Reverse_field_order.png)

Clicking again on the same button will revert back to normal field order.  Note that switching the field order will cause ld-analyse to return to the first frame of the TBC file.

The button is left out when the window is too narrow for the row of buttons; View > Reverse field order does the same then (and always).

# Playing the video

The play button (between the previous and next frame buttons), the Playback menu and the space bar play the video at its real speed: 25 frames per second for PAL, about 29.97 for NTSC (twice that in field view). The Playback menu also has Loop and the speeds 0.25x to 4x (not for live input, which plays as it arrives).

Playback follows the wall clock, and the frames are decoded ahead by several threads, so the chroma decoder does not hold the window up. If the machine cannot decode as fast as the video plays, the frames in between are skipped, so that the video keeps its speed, and the status bar says how many were skipped. The line scope, vectorscope and the other tools follow the frame shown. Stepping, seeking, changing the view or opening a file stops playback.

The **field view** is a bob: the lines of each field are doubled to the height of a frame, and the bottom field is drawn one line lower than the top one, where it is in the frame, so that the picture does not jump up and down from one field to the next when it plays at the field rate (this is with the 2:1 stretch, which is on by default).

**Playback > Frame view at field rate (weave)** (off by default) is a trick of the playback for the frame view: while the video plays, the images go at the rate of the fields, each the weave of a field and the next (fields 1 and 2, then 2 and 3, then 3 and 4...), decoded in colour as the frames are, with the top field always on the even lines. Nothing else changes: the slider, the frame number and the frame count are still those of frames (the frame shown is the one the fields belong to), and paused, the real frame is shown. It is for sources whose two fields are two moments of time; for a source with 2:2 pulldown (film), where two fields are one picture, a weave of fields from two pictures shows the difference between them as combing, so it stays off. It is not for the deinterlaced view. On a live input it counts the fields that have arrived, as the frames are counted. It asks for the decoder to keep up with twice the frames; the status bar says if frames were skipped.

# Audio

ld-analyse plays the sound of a capture with its video, and shows it as a waveform under the picture. It needs Qt Multimedia (the program is built without audio if that is not there). The waveform is shown when the capture has audio: a pcm track of its LDX file (the analogue audio, audio decoded from EFM, audio that was imported), the `.pcm` beside a `.tbc`, or the `_audio_0.wav` of a CVBS capture. View > Waveform and Config > Audio panel > Output switch it on and off; the window grows or shrinks by the height of the panel, so the picture keeps its room.

Sound plays only while the video plays (Play, at normal speed; at the other speeds it is off). On a file the sound is the clock: the picture keeps to what the sound card has played, so picture and sound stay together. For the analogue audio of a capture, where each field of the metadata says how many audio samples it holds (`audioSamples`), a moment of the video is placed in the audio exactly by them. A click on the waveform goes to that place of the video.

**The audio of a stack** (a `.stack` file, or an LDX file that keeps a session): the sounds of the sources cannot be stacked (they are not on the same clock), so a stack plays the audio of its sources one after the other. For each stretch of the timeline, the source that has audio and goes on the longest without a break is the one that is heard, until it ends; where none has audio there is silence. The audio of a source begins at the frame where the source begins on the timeline (the numbers of the disc of its first frame, or the number 0 when it has none, and its offset), and goes on at its own pace from there: nothing is looked for in it to put it back in place, so it can drift a little, and a short fade (10 ms) is made where it changes source. There are four kinds of stack audio, which are the sources of the panel: **Analogue** (the analogue audio of the sources that have some: a pcm track of an LDX file, the `.pcm` beside a `.tbc`, the `_audio_0.wav` of a CVBS capture), **EFM digital** (the audio decoded from the EFM that the file has; a source that has only the EFM, an LDX `efm` track or an `.efm` beside the `.tbc`, has it decoded when this is chosen, source after source in the order they are heard, by the decoder of the Audio panel, and the sound comes as each is done), **Mix** (what each source has: its analogue audio, else its digital audio, else what was imported to it, which is what a PAL source with no analogue sound gives) and **Imported**. A kind that no source has is shown as none. What is heard first is the digital audio when that is preferred (Config > Audio panel), else the analogue audio, unless it has to wait for the EFM to be decoded and another kind can be heard at once. Each is made in a thread of its own, as a file that grows, when it is chosen.

## The panel

The left part of the panel has, from the top: **the source** (Analogue, EFM digital, Imported; a source the capture has not is shown greyed), the track of the file when it has several, then **L**, **R** and **M** and the volume. L, R and M are all mute buttons: pressed means silenced (a channel that is on is also played on both sides when the other is muted), and the volume is the global one. When nothing is heard (M, or both L and R, pressed) the waveform is drawn grey. The column can be hidden (Config > Audio panel > Output). The waveform has the application's background with a faint grid, as the SNR graphs have; its colour is the one of the theme for the audio that is played, one for the analogue audio and one for audio from EFM (the last two entries of View > Theme > Customize...).

## Config > Audio panel

* **Output**: the sound device, the waveform on or off, the column of controls on or off, and the same L, R, M and volume as the panel. **Disable audio decoding** switches the audio off altogether: no audio is read or decoded, for a capture, a stack or a monitor (no sound, no waveform, no EFM decoding, nothing decoded by ffmpeg), and the Import and EFM tabs are greyed. It takes effect at once (the sound stops, or what the source has is read again) and is remembered from one start to the next.
* **Style**: the **height** of the panel (Compact by default, a little more than the buttons of the playback bar; Large; Ultra compact, which is one line of buttons high, with the controls beside the waveform) the **design** of the waveform (Filled, Outline, Bars), whether it is in a **box** set into the panel (on the colour of the fields, which gives some depth; on by default), and whether, when one channel is muted, only the other is drawn, on the whole height (off by default).
* **Import**: any file ffmpeg reads (ffmpeg must be installed and in the PATH). It is made 16-bit stereo at 44.1 kHz and cut to the length of the video; the offset is in milliseconds (positive: the audio is later than the video). **Use** plays it for the session. **Save in the file as a track** puts it in the LDX file as a pcm track (`"source": "import"`); the file is written again, so close other programs that have it open.
* **EFM**: decodes the EFM of the capture (the EFM track of an LDX file, or the `.efm` beside a `.tbc`) from the program, with either of the two decoders the project has: the **efm-decoder suite** (`efm-decoder-f2 | efm-decoder-d24 | efm-decoder-audio`, run as piped programs) or **ld-process-efm**. Options: EFM without timecodes (the usual one of a LaserDisc), conceal the errors, begin the audio at disc time 00:00. The audio is decoded as it goes: the waveform and the sound follow the decoder, and you can go on with what is decoded already. One decoder runs at a time: it is chosen in a drop-down of the tab, a setting of its own that is kept and has nothing to do with the choice of the source (the source menu of the panel says EFM digital, and asks for the EFM to be decoded by that decoder if it has not been); starting one decoder stops the other. A box of statistics shows the sound (the track played, how far the sound is from the picture, how long it waited for audio that had not come) and each decoder (audio decoded and how fast, how far ahead of the sound, and, when it ends, the errors, corrections and concealed samples it reports, which only the programs know when they end). The programs are those beside ld-analyse. The audio of EFM begins where the decoding begins: use the offset to line it up with the video.


When a capture has EFM, its audio is decoded and it is the one that is heard (the analogue audio is chosen again if the EFM gives none); **Config > Audio panel > Output > Hear the digital audio (decoded from the EFM) first** turns that off, and then the analogue audio is the one that plays. The D/A key of the remote and the source list of the waveform panel change it at any time.

## Audio and EFM beside the capture

When a capture is opened, the files in its folder that have its name are looked at: `capture.wav`, `capture.flac`, `capture.mp3`, `capture.aiff`... any file that ffmpeg finds sound in, whatever its extension, is a source of audio (the Imported source of the panel; a recording used as a reference, or the audio of a decoder that is not part of this project). They are decoded by ffmpeg in the background, as tracks that grow, so a long recording does not make the capture wait. The RF samples of a capture (`.lds`, `.ldf`, or a FLAC at a rate that is not one of sound, such as 40000 Hz) are not taken for audio. A `capture.efm` is decoded in the background by the decoder chosen in the Audio panel (as long as the capture has not already the audio of its EFM), and is there in the source menu as EFM digital. The sound that was played stays: nothing is switched by itself. The audio of another recording will not be exactly in step: use the offset of the Audio panel (Import tab). This is switched off with the box **Open the audio files and the EFM beside the capture** of the Output tab (it takes effect when a capture is opened).
## Live input

On `... | ld-analyse -` with an LDX stream (see below), the audio and the EFM of the stream are taken too. The analogue audio is added to a growing track, so the waveform builds up as the stream comes, and the sound can be played from the position shown (a live input keeps the clock of the video: the sound waits for audio that has not arrived yet, and goes on when it has). The EFM is kept, and given as it comes to the decoders of the EFM tab; they can be started before any EFM has arrived (they wait for it, and the tab says so) or when it has. A stream says which tracks it holds at its start, so a producer should declare its EFM track from the beginning, even if it holds nothing for a while (see the specification, section 15).


# Keyboard: jog, shuttle and shortcuts

The keys seek like the controls of a laserdisc player (the [remote control](#remote-control) has the same commands as buttons). The arrows are a **jog**: each press steps one frame (one field in the field view), and held, the key repeats. With Shift they go ten, with Alt one second, and the page keys go a minute (Page Up back, Page Down forward); Home and End go to the start and the end. A seek stops the playback, as the buttons do (a live input can not be sought while it plays).

J, K and L are a **shuttle**: L plays forward (the normal speed), and each further press doubles the speed (2x, 4x, 8x, 16x, 32x); J goes backward, from 1x to 32x; a key against the movement goes the other way at the normal speed; K stops. The fast speeds scan: the pictures that are due are shown as the clock goes, without the colour while the scan lasts (the colour comes back when it stops), and without sound.

| Key | |
| --- | --- |
| Left, Right | Step back, forward (frame, or field) |
| Shift+Left, Shift+Right | Back, forward ten |
| Alt+Left, Alt+Right | Back, forward one second |
| Page Up, Page Down | Back, forward one minute |
| Home, End | Go to the start, to the end |
| J, K, L | Shuttle backward, stop, forward |
| Ctrl+Left, Ctrl+Right | The chapter before (or the start of this one), the next chapter |
| M | One-shot memory: keep the place, then go back to it |
| D | Digital / analogue sound |
| S | Still with sound |
| I | Show or hide the disc numbers over the picture |
| Ctrl+Shift+R | Remote control |
| F11 | Full screen (Escape leaves it) |
| Space | Play, pause |

**Config > Keyboard shortcuts...** lists every command that has a place in the menus or on the remote control, with its keys, the menu it is in and its default. Click the shortcut of a command and press the keys to have; Backspace clears it, Reset gives back the one it had; Reset all does it for all. A key that two commands have is shown in red, with the name of the other. Search finds a command, a menu or a key. OK keeps the changes for the next time (in the `[shortcuts]` group of `ld-analyse.ini`).
## Chapters and stop codes

The slider of the main window, and the bar of the full screen, have a small mark where each chapter of the disc begins (from the VBI of the capture; there are none for a capture without chapters). **Playback > Pause at CAV stop codes** (on by default) makes the playback pause on a frame that has a picture stop code, as a player does; a message in the status bar says where, and playing again goes on from there. It does not pause while scanning or going backward, and the frame where the playback begins is not a stop.

# Remote control

**View > Remote control** or **Window > Remote control** (Ctrl+Shift+R) opens a remote of a laserdisc player: the keys of the playback, a display, and a jog and shuttle wheel. It is a window that can be left open beside the main one (its place is kept), and every key has a tooltip. The keys do what the commands of the keyboard do, so the two can be mixed.

| Keys | |
| --- | --- |
| 0 to 9, +10, C | The number to search: C clears it, +10 adds ten (ten seconds for a time) |
| The mode (top left of the display) | What the number is for the CHP/TM search: a **chapter**, a **picture** (CAV picture number) or a **time** (CLV, typed as hours, minutes and seconds: 1230 is 12 minutes 30 seconds). Each press goes to the next one the disc has. |
| CHP/TM | Search: go to the chapter, picture or time that was typed. The numbers of a disc are looked for in the VBI of the capture: one it does not have is answered NOT FOUND. A search made while playing goes on playing. |
| FRAME | Search: go to the frame of the capture that has the number that was typed (whatever the mode is) |
| PGM | A small window with the chapters of the disc, each with its time (the time or the picture number of the disc, the frame and the time in the capture); the button of the window (or a double click) goes to the start of the chapter that is chosen |
| FILTER | The ffmpeg video filters of Window > Video filter... on or off (the Filters button of the window); off when the build has none |
| SKIP | The start of the chapter that is in (or of the one before it, when at the start), and the start of the next one; with no chapters in the VBI, the ends |
| PLAY, PAUSE | Play at the normal speed; stop on the picture |
| STEP | One picture back or on (the frame, or the field in the field view); held, it repeats |
| MULTI-SPEED − and + | The speed of the keys below: 1/4, 1/2, 1, 2, 4, 8, 16 or 32 times |
| The two arrows | Go backward or forward at that speed. Forward up to 4x it is the playback (with the colour, and the sound at 1x); the others scan, as the shuttle keys do |
| JOG MODE | The wheel jogs when it is lit (see below), and is a shuttle ring when it is not |
| DISPLAY | The numbers of the disc, in a window that floats over the picture (the same as **View > Disc numbers over the picture**, I) |
| D/A | The sound that is heard: the one decoded from the EFM, or the analogue one (lit and DIG on the display for the digital one, ANA for the analogue). The EFM is decoded if it was not yet (with the decoder chosen in the Audio panel) |
| RAW | The picture as captured, without the colour decoded (lit); a press decodes the colour again (the Source/Chroma button) |
| MUTE | The sound off (lit); the mute button of the waveform panel is the same |
| FRAM (frame mode) | The view of the picture: FRAM (frame), SPLT (split), FLD (field), DEIN (deinterlaced); each press goes to the next |
| REPEAT A, B | A marks the start of a part, B its end: the part plays again and again. A press of a key that is set clears it |
| ONE-SHOT MEMORY | Keeps the place; the next press goes back to it |
| STILL WITH SOUND | The picture stays, the sound goes on from it; any key of the transport ends it |
| CX, DISC SIDE | Lamps that follow the VBI of the picture (CX on the disc, the side). CX is not decoded. |

**The wheel.** In the jog mode a step of its turn (12 degrees) is a picture: clockwise goes forward. The wheel of the mouse over it does the same, a notch a picture. In the shuttle mode its angle from the centre is the speed (still near the centre, then 1/4x up to 32x at the end of its travel, the sign being the way), and it springs back to the centre, and the picture stops, when it is let go.

# Full screen

**View > Full screen** (F11; Escape goes back) shows the picture over all the screen: the menus, the bars and the waveform go, and the picture is cropped to the **active area** (the lines and the width the video parameters give, without the blanking) and fitted to the screen, at 4:3 or 16:9 as the display aspect ratio is set. The remote and the numbers of the disc (the timecode, the chapter, the picture, the frame, the sound) are windows that float over it, where you put them (their places are kept). A **bar of the position** is at the bottom of the picture, with the time and the length: the skip buttons (chapters) and a play/pause button are at its left, a click goes to that place, and a drag goes through the capture; a button at its right leaves the full screen; it goes away with the others, and stays while the mouse is on it. They are shown when the full screen begins, and the View menu turns them off or on; when it ends they are as they were before. The colour is decoded and the picture is the deinterlaced view (where the video filters are available) while the full screen lasts; the Source/Chroma and view settings you had come back when it ends. The numbers are in the Window menu too. When the mouse has not moved for a few seconds the remote and the bar go away, with the pointer, as the controls of a video player do; they come back when it moves. The numbers of the disc are the screen of the player: they stay. The remote and the numbers are windows with their own title bar: a drawing pin (pressed in: the window stays when the other controls go away; the numbers are pinned by default, the remote is not) and a button that closes it. The bar moves the window; the settings are kept. They stay while the pointer is on one of them, and while a number is being typed. The digits, Enter (search), Backspace (clear) and + of the keyboard are the keys of the remote in the full screen, and all the shortcuts keep working. Clicking the picture does not pick a scan line in the full screen.

# Video filters

Config > Video filter... shows the picture through ffmpeg filters (libavfilter). There are three kinds, which are independent of each other and run in this order:

* **Deinterlacing**: the Deinterlaced mode of the view button (after Frame, Split and Field) shows the frame through a deinterlacer, which is chosen in the dialogue: yadif, bwdif, w3fdif or estdif. A deinterlacer works on the frames either side of the one it deinterlaces, so a picture that is not playing (paused, or stepped to) is given the real frames before and after it, rendered for the purpose; stepping is a little slower for it. Where something moves between the two fields of a frame no deinterlacer has more than one field to go on, and the other is interpolated from it: that is what they do, and is more visible on a frozen picture than in motion.
* **Scaling**: gives the picture the size it is shown at, with the algorithm chosen (bilinear, bicubic, lanczos, spline, gaussian, area averaging or nearest neighbour). The first choice, Default, leaves the scaling to the program (smooth, and the fastest).
* **Other filters**: a text field for any ffmpeg filters, written as in ffmpeg's `-vf` option (`$W` and `$H` stand for the size the picture is shown at). The field can always be edited. What is in it is applied when the Filters button, beside the other options, is on, so the picture can be compared with and without it. Typing a new command line in the dialogue and applying it switches the button on.

The settings are remembered between sessions, except that the Filters button always starts off, so that nothing alters the picture until it is asked for.

The filters only change the picture shown: the line scope, vectorscope and the other analysis tools still read the TBC data. They are available when ld-analyse was built with libavfilter (build.bat does, unless `USE_FFMPEG=0`); otherwise the menu entry is greyed out.

The SNR graphs of a file use the SNR in its metadata. Above each graph a line says so, with a Measure from the video check box: ticked, the SNR of every frame is measured from the video itself on a thread of its own (the line shows how far it has got), which is for a capture whose metadata has none or is not to be trusted. Unticked, the graph goes back to the metadata. For NTSC (and PAL-M) the black level is at 7.5 IRE, so the signal from black to white is 92.5 IRE, not 100: ld-analyse measures with that, as ld-decode does, so what it measures agrees with the metadata to within about 0.05 dB. ld-process-vits takes it to be 100, and so gives NTSC SNRs about 0.7 dB lower.

# Live input from a pipe

`ld-analyse -` reads video from standard input as it arrives, so a decoder can be watched live with the tools of ld-analyse:

```
decoder-or-capture | ld-analyse - --system ntsc
decode-orc-or-ld-decode-cvbs-output | ld-analyse - --input-format cvbs --system pal
```

A pipe carries no metadata, so the video system must be given (`--system`), and whether it is TBC fields (the default) or CVBS frames (`--input-format cvbs`). The levels and the rest have defaults, as for ld-chroma-decoder.

The video has no length: the frame count grows as it arrives, and playback starts by itself, at the newest frame, and stays on, waiting at the end of what has arrived and carrying on as more comes. A live input can not be sought while it plays, so the navigation controls are off then (the end button goes back to the live edge).

Pause it (the play button or the space bar) to freeze the last few seconds and go through them: the slider, the frame number and the previous and next buttons work on the frozen video, which is for analysing a sequence. The input is never held up while you do: it goes on being read, into a second buffer. There are two buffers of about 5 seconds of video each (`--buffer-frames`, about 30 MB of memory for each second): a ring that holds the newest video, overwriting the oldest, and the frozen one, which pausing sets aside and which is kept as it is for as long as you need it. Playing again goes back to the live edge: the frozen video is only there to go through, and is let go of, so what is shown is what is arriving now (the end button does the same while playing).

A video that arrives faster than it plays, such as a file, would be overwritten before it was seen: use `--throttle` for those, which holds the producer back to the pace of the viewer instead (pausing then holds the input up too). When the stream ends, playback stops at its last frame.

## Monitor

`--monitor` is for a program that decides which frame to look at and asks for it: RF-tools asking ld-decode for the frame at a position, say, and sending it to ld-analyse as video. Nothing arrives for most of the time, then a frame does:

```
rf-tool-frame-producer | ld-analyse - --system pal --monitor
```

An LDX file sent at the pace of the video plays the part of such a program, to try a monitor (`ld-container stream --realtime`):

```
ld-container stream --realtime -o - capture.ldx | ld-analyse - --monitor
```

The program that starts the monitor can say how the picture is shown from the start, as for a file: `--chroma`, `--view deinterlaced`, `--aspect dar`, for one, and `--zoom field` for a compact screen.

ld-analyse is then a screen, as `ffplay` is, and sends nothing back: the program that drives it decides what is shown. The newest frame is shown as soon as it has come, and stays on the screen until the next one comes, so nothing is decoded while nothing arrives. The input is never waited for: the fields that the chroma decoder would look at before and after a frame, and that have not come, are black, so a single frame is enough to see a picture. All the tools of ld-analyse work on the frame that is shown (the scopes, the VBI, the dropouts, the SNR of the frames received, the decoder settings, the zoom and the views).

There is nothing to seek in a monitor, and it has no clock of its own: it is not played. What is for playing and seeking is not on the window: the play button, the slider and the frame number, the buttons that go from frame to frame, the Playback menu (and its keys) and the waveform of the sound; the controls of the sound alone (the source and the track, the channels, the mute and the volume) are in the bar, beside the zoom buttons, when the input is an LDX stream that holds audio. The sound is heard while the frames come one after the other (the program that drives the monitor is playing the video): once 15 frames have come with no gap of more than 200 ms between them, and it is silent again as soon as they stop. A frame that is asked for by itself, a step or a seek is a gap, so it is not heard as a blip, and the sound is back when the frames play again. The sound card is started, silent, as soon as frames come (a card takes about half a second to start: it does so meanwhile; when VLC shows the picture, a second and a half after VLC has started, for its video output to start first), and is kept running through pauses, so that the sound comes back at once; it is let go after 10 seconds without a frame. The sound is with the picture as it is seen: where it is heard is worked out from where it is in the audio, less what the card holds (it is given only 80 ms ahead, 300 ms otherwise), and how late VLC shows the picture, when it shows it, is counted; it is put in its place when it is heard again, and moved to it when it is more than 80 ms from it over a fifth of a second, without starting again. The sound cannot be played before it has come, so it is kept some 30 ms behind the picture. A monitor looks for a new frame every 10 ms, so that each frame is shown when it comes. When the program that drives it closes the pipe, the last frame stays on the screen. `--monitor` does not go with `--throttle`.

A pipe has no ld-decode metadata, so ld-analyse works out what it can from the video itself, for the frames that are shown: the VBI (CLV timecode or CAV picture number, chapter, VITC, the NTSC video ID and closed captions) and the black and white SNR, with the same code as ld-process-vbi and ld-process-vits. The VBI is of the frames shown. The SNR is measured for every frame received, on a thread of its own, whether or not it was shown, so the SNR graphs of the Window menu are the history of what has been received, and grow as the video comes in. Above each graph a line says where its values come from (the metadata of the capture, or measured live), and for a live input there are two check boxes: Measure live switches the measuring on and off (what arrives while it is off is not measured), Follow keeps the whole history in view (zooming or panning the graph unticks it, so the part looked at stays put), and Clear forgets the history so far, which starts again from then. The history is kept for up to two hours of video (216000 frames); beyond that the oldest tenth is let go. With `--throttle` only the frames shown are measured. Dropouts are not detected, so the dropout windows stay empty. The SNR is measured against the black and white levels the capture has when it is opened: those of its metadata, or for a pipe the standard ones unless `--black-level` and `--white-level` say otherwise. Adjusting the levels in Config > Video parameters, which is for the picture (and can be done while the video plays), does not move the SNR.

# External renderer

Another program can show the picture, with its own scaling and deinterlacing: a VLC that has been set up with an upscaler and a deinterlacer, mpv, ffplay... What shows the picture is chosen at the top of **Config > Video filter...**: **ffmpeg filters (in ld-analyse)**, which is how it has always been, **VLC**, or **Another program (command line)**. The picture that is on show is sent to the program as raw video (8-bit I420, YUV 4:2:0) on its standard input, at the rate of the video: the picture of the view, as decoded, before ld-analyse scales it or filters it, so that the program is the one that scales and deinterlaces it. To another program, a picture that stays (a still, a paused video, a monitor waiting for the next frame) is sent again at the rate of the video, as a program that plays video wants a stream; VLC is given it once (see below).

**VLC.** VLC shows the picture through its libvlc, which ld-analyse loads from the VLC that is installed (the libvlc that is next to vlc, with the modules of that VLC: the ones that were added to it, an upscaler or a deinterlacer, are there). The pictures are given to it as I420 frames, at the rate of the video, and each picture once: when the picture does not change, the video output of VLC draws its last picture again by itself, as when VLC is paused (an output that moves the picture by itself, as the sub-pixel movement of an upscaler, goes on). A deinterlacer is given the frames round the picture on show, as it would have them playing, so that it never takes the scene for still: the next frame, for a picture that stays (a step, a seek, a pause); the frame before, when the deinterlacer was just made (the player is made again for a picture of another size: the full screen, for one); and the same frame made again (another decoder, other settings) makes it start afresh. When the player is made, it is given black for 0.4 s while its filters and its output are made, then the picture.

VLC shows a frame about 80 ms after it is given: its input waits a fixed 300 ms (the `DEFAULT_PTS_DELAY` of VLC, which no option changes), and the frames are dated 220 ms ahead. How late the picture is shown is worked out from that and from how long the frames waited to be taken, and the sound of ld-analyse is made that much later, to go with the picture (the status bar says by how much, when it changes; the offset of the Audio panel, Import tab, is added to it).

The dialogue asks for where VLC is (it is found where the system puts it, or on the PATH; type the path or browse to it if it is not), and then has:

* **Video output**: the module VLC draws with. It is a list (the modules that were added to VLC are in it), and the name of a module that is not in it can be typed. It is the one that VLC uses, in the window of ld-analyse as well
* **Deinterlacing**: VLC's default mode, one of its algorithms (blend, yadif, bob...), or a deinterlacer that was added to VLC. The list of the modules of VLC says which video filters answer to the name `deinterlace` before VLC's own (wkdif, for one): they are offered by the names VLC gives them. Such a deinterlacer is not a mode of VLC: VLC tries it before its own, and it takes the picture or leaves it by its own options (which are shown when it is chosen), so the deinterlacing is asked in VLC's mode `auto` then; VLC's default mode is `auto` as well, which such a deinterlacer may take. The deinterlacing is used in the Deinterlaced view only (the other views are shown as they are, the frame view interlaced), and is changed in place when the view changes, VLC is not started again
* **Options**: those of the video output and of the deinterlacer that are chosen, and the adjustments of the picture (contrast, brightness, hue, saturation, gamma), the sharpening, the removal of banding and the film grain, as VLC lists them: numbers, switches and lists of values. Each has its own check box: an option that is not ticked is not given, and VLC uses its own value (the one of its preferences, which the control shows). They are given to the libvlc of ld-analyse only: the preferences of VLC are not changed. A change makes the libvlc again with it (a second or two)
* **Other arguments**, as they are written on a command line

VLC draws in the window of ld-analyse, in the place of the picture: ld-analyse gives it the size and the aspect ratio of the picture (the DAR button), and VLC fits itself to the area it draws in. The window is sized to the picture, as it is for the picture of ld-analyse, at the opening and by the zoom buttons (the original size button among them), not each time the picture changes; a window of another shape than the picture shows black bars round it. Choosing VLC or another program here is what switches it on, and ffmpeg is what switches it off; it is on again at the next start if it was on. VLC is asked what it has the first time VLC is chosen (its help, for the options of its modules and their ranges; its list of modules, for what each does; and its preferences, the `vlcrc` file, for the values it uses), and the answers are kept: they are not asked again (an update of VLC does not make it), until the **Ask VLC again** button is pressed, which is for when a module was added to VLC or its preferences changed. After a question, the video output, the deinterlacing and the options are then set as they are in the preferences of VLC: the options that were set in VLC are ticked, with their values, and the others show the values of their modules (the path of VLC and the other arguments are kept). What was chosen (VLC's path, the video output, the deinterlacing, the options set) is remembered from one start to the next, with the other settings of ld-analyse. If VLC cannot be asked (it did not answer in time, or it is not a VLC), the dialogue says so and offers the usual video outputs, deinterlacers and adjustments, with the name of any video output to be typed; an answer that cannot be read is not kept.

**Another program.** The command line is written as it would be for a shell. In it `{width}` and `{height}` stand for the size of the picture, `{fps}` for the rate of the video, `{aspect}` for the shape it is shown in (as `939:625`, for `--aspect-ratio`), `{deinterlace}` for the deinterlacing arguments of VLC that the dialogue gives for the view, and `{winid}` for the window of ld-analyse that the program is to draw in. For VLC, in a window of its own:

```
vlc - --demux=rawvideo --rawvid-width={width} --rawvid-height={height} --rawvid-fps={fps} --rawvid-chroma=I420 --no-audio --aspect-ratio={aspect}
```

and in the window of ld-analyse, where the picture is shown in place of its own (VLC without its interface, which draws in the window that it is given: `--drawable-hwnd` on Windows, `--drawable-xid` on X11):

```
vlc -I dummy - --demux=rawvideo --rawvid-width={width} --rawvid-height={height} --rawvid-fps={fps} --rawvid-chroma=I420 --no-audio --aspect-ratio={aspect} --drawable-hwnd={winid}
```

The program is started when the renderer is switched on (with the next picture) and closed when it is switched off, or when ld-analyse is. When the program ends (its window is closed) the renderer goes off. A program that is slower than the video is not waited for: the pictures that it has not read are dropped. The program is started for a size of picture and for a view: when the view changes it, or the deinterlacing or the aspect ratio, it is started again. The sound is played by ld-analyse, not by the program. The scopes, the lines drawn on the picture and the video filters of ld-analyse do not act on what the program shows.

# The File menu

The file menu contains options for handling the loading and saving of various files.

## Open file

This option opens a TBC file (`.tbc`) or a CVBS file (`.cvbs`, or either file of a `.cvbsy` / `.cvbsc` Y/C pair) as described above.

## Reload file

This option reloads the current file (this is useful when checking a TBC file that is still being decoded in order to view any new frames that have decoded since the file was originally loaded).

## Source information For an LDX file the panel also has a **Capture** section (what a person said of the capture: the medium, the reference, the number of the disc copy and of the capture, the face) and an **RF source** section (where the capture comes from: the RF file it was decoded from, its sample rate and bits, its date, the files that were beside it), when the file says them.

**View > Source information** (Ctrl+Shift+I, or File > Source information, the same button) shows a panel on the right of the window, narrow as the information panel of ld-stacker-gui is, that can be moved to the left side or **detached** from the window (the button at the top of the panel) and goes on being there while the program is used. It has what is known of the source that is open: where it is and how big, how its metadata are kept, the video (system, frames and fields, size of a field, sample rate, black and white levels, shape, who decoded it) and, for an LDX file, the captures it holds and its history. For an LDX file that has a **cover** (a picture of the capture, the disc or the tape, see the container format, section 9) the picture is shown whole at the top, in a frame that fits its shape. The cover can also be **kept outside the file** (`cover.url`, a web address or a path relative to the folder of the file): a path is read and the picture shown; a web address is **never fetched by itself**, the window shows it with a **Show the picture** button (a file given to someone must not make their computer ask a server), and what was fetched is kept until the program ends. When the file has a **link** (`link.url`), a click on the picture opens it in the browser. `--source-information-picture FILE` saves the window as a picture. When an LDX file holds **several captures**, a **Track** menu appears next to File, with a line for each video track (the open one is ticked): choosing one opens that capture. When the file also keeps a **session** (`session.stack`, which is what opening the file shows: the stack of its sources), the menu begins with **Stack**, ticked while the stack is shown: choosing a track turns the stack off (the capture is opened by itself), and choosing Stack turns it on again. The menu appears when the file has more than one of these. **Opening a .stack file** gives the same menu: Stack, and each source of the session as a line of its own (choosing one shows that source alone; Stack stays in the menu to go back). The line scope and the vector scope are made in a thread of their own, so that they do not slow the playback down.

## Save Metadata

This action saves any changes you've made to the metadata of the current TBC file, in the format it was loaded from (SQLite `.tbc.db` or JSON `.tbc.json`). For a CVBS capture the changes go to its companion file (`.cvbs.db`, or `.cvbs.json`), and `.meta` and `.dropouts.meta` are updated alongside it. The menu item is greyed out if no changes have been made. The loaded format is shown in the status bar ("Metadata: SQLite", "Metadata: JSON", or for a CVBS capture "Metadata: CVBS" or "Metadata: CVBS + SQLite" when it has a companion file), with the metadata file name in its tooltip.

## Save frame as PNG

This option saves the currently selected frame as a PNG image.  The image saved contains both the visible and non-visible frame image.  The option saves the currently displayed image (however, dropout highlighting is not included).

## Exit

This option quits ld-analyse and closes all windows.

# The View Menu

The view menu contains a number of options used to control the main window's frame view.

## Zoom in

This option zooms into the frame image.  Note: if dropout highlighting is selected, highlighting will also zoom to make it easier to see DO areas.

![](assets/ld-analyse_Zoom.png)

## Zoom out

This option zooms out of the frame image.

## Zoom to field height

Half the original size (Ctrl+0): the picture as high as a field. It is for a compact screen, a monitor beside another program for one: in a monitor it is the **½** button of the bar, beside the original size button. A monitor's window can then be as small as its picture: the buttons of the bar are as narrow as their labels, and when the picture is well narrower than the bar, the buttons of the view go on a second line under the controls of the sound and the zoom. If the bar is still wider than the picture, the picture is as wide as the window, and as high as that makes it, rather than having black bars on its sides.

## Zoom to original size

The zoom to original size option causes the main window to resize the frame viewer to the actual size of the captured frame (i.e. a 1:1 pixel representation).

## Zoom to 2x size

This option zooms the frame viewer to 2 times the original size.

## Zoom to 3x size

This option zooms the frame viewer to 3 times the original size.

## Toggle auto-resize on zoom

When checked, the main window resizes to fit the frame each time the zoom changes.

## Resize frame with window

When checked, the frame is scaled to fit the window whenever the window is resized. Off by default.

## Toggle chroma during seek

When checked, chroma decoding is switched off while the next/previous frame buttons are held down, which makes seeking much faster; the colour comes back when the button is released.

## Remote control, Disc numbers over the picture, Full screen

See [Remote control](#remote-control) and [Full screen](#full-screen).

## Theme

* **Auto (follow system)** - Light or Dark, as the system is set
* **Light** and **Dark** - the system's own light and dark colours (where the system has no dark colours to offer, such as Linux, Dark uses the Dark grey palette)
* **Soft light**, **Dim** and **Dark grey** - fixed neutral-grey palettes: a calmer light, a softer dark, and the dark palette earlier versions of ld-analyse used
* **Custom** - your own palette, made with Customize...
* **Customize...** - edit the colours (window, fields, buttons, selection, tooltips, links, disabled text...), starting from the current colours or one of the fixed palettes. Every change is applied to the whole application as you make it, including while dragging in the colour picker; OK keeps it as the Custom theme, Cancel restores the previous theme. The last two entries are the colours of the audio waveform (analogue audio, and audio decoded from EFM)

## Style

Lists every widget style available on the machine. **Auto** uses the classic Windows 10 look on Windows (and the Windows 11 style for a dark theme on Windows 11), and the platform's default style elsewhere. The classic style cannot draw dark controls itself, so with a dark theme it is shown through Qt's "windows" style with a style sheet keeping the classic look. The Windows 11 style is only offered on Windows 11.

# The Window Menu

The Window menu contains a number of options that open additional windows to assist with analysis.

The windows that set things up are in the **Config** menu, beside it: Video parameters, Chroma decoder configuration, Video filter..., and Audio panel (their descriptions are below).

## Audio panel

The sound device, the waveform, the imported audio and the decoding of EFM. See [Audio](#audio).

## Dropout analysis

The dropout analysis window shows a graph of dropouts detected in the whole TBC file.  The dropouts are averaged over multiple fields to simplify the view (the number of fields used per average increases as the total number of fields increases).  The graph shows the dropouts on the X axis (represented by the total length in picture 'dots' of all detected dropouts in the field) and the field number on the Y axis:

![](assets/ld-analyse_Dropout_loss_analysis.png)

## Visible dropout analysis

The visible dropout analysis shows a similar view to the overall dropout analysis however, on the dropouts in the visible area of a frame are counted:

![](assets/ld-analyse_Visible_dropout_loss_analysis.png)

This view is useful as only dropouts in the visible area will be noticeable to the end-viewer; therefore sources that have less visible dropouts are more desirable that sources with more visible dropouts.

## Black SNR analysis

The Black SNR analysis window shows the reported black peak SNR across the whole TBC video file (the orange line) and the average (the red line).  Black SNR (Signal to Noise Ratio) gives a view of the quality of the original source (and the capture set-up).

Higher values represent a better source signal and can be gained by the use of clean, undamaged source material as well as carefully calibrated and tested capture environments.

A rule of thumb scale is as follows:

* 44-50 - Excellent Signal
* 35-40 - Good signal
* 30-35 - Ok signal
* 25-30 - Poor signal
* 10-20 - Severe Signal loss (rotten or badly damaged media)

### Video Tape

Generally the signal will be quite "flat" profile of SNR per recording segment, excluding areas of high mould or damage or multible years diffrance between recordings on a particular tape, however of course any thermal shift, magnetic or moisture exposure can be a verying factor in terms of cause of dropout and loss of signal, alongside the inital level of clean amplifcation the VCR provides for capture.

### LaserDisc


Generally the signal will be worst at the beginning of a LaserDisc disc (due to the MTF effect on the optics) and then reach a peak quality around frame 15,000.  Some discs exhibit quality loss towards the end of the disc (as this area is most likely damaged by both handling and edge-rot issues).

![](assets/ld-analyse_BlackSNR.png)

## White SNR analysis

White SNR signal analysis is similar to black SNR however, the measurement is taken at the white IRE video point rather than the black.  White SNR is a measure of signal quality but is less important (in general) than the black SNR result (since noise at the white level has generally less visible effect on the overall image):

![](assets/ld-analyse_WhiteSNR.png)

## VBI

The VBI (Vertical Banking Interval) contains a number of metadata fields providing information about the current frame and LaserDisc such as frame number, audio type and disc type.

* SMPTE VITC TimeCode - Runtime & segment runtime timecode
* Disc type - CAV or CLV
* Picture number - The current frame number (only for CAV discs), written with no zeros before it (123)
* CLV time code - The current time code (only for CLV discs), written hours:minutes:seconds.picture with the hours as they are and the other parts on two digits (1:23:45.06); a part that is not read is shown as xx. The status bar of the main window and the disc label of ld-stacker-gui write it the same way
* Chapter number - The current chapter number
* Lead in - a special flag found at the start of LaserDiscs
* Lead out - a special flag found at the end of LaserDiscs
* User code - a code included by the mastering process
* Picture stop code - a flag indicating the player should pause on the current frame

### Original specification VBI

The original specification VBI tab shows the interpretation of the raw VBI data according to the original LaserDisc specification.  This generally applies to very early LaserDiscs (pre-1986).

* CX - CX audio mode is on/off
* Disc size - 12 or 8 inches
* Disc side - 1 or 2
* Teletext - True if teletext is present anywhere on the disc
* Programme dump - Not defined
* FM/FM Multiplex - Not defined
* Digital - Not defined
* Sound mode - Mainly mono, stereo or bilingual (dual-mono)
* Parity correct - a parity flag for the VBI (programme status part only)

![](assets/ld-analyse_VBI_Original.png)

## Amendment 2 specification VBI

The amendment 2 tab shows the VBI according to the amendment 2 version of the LaserDisc specifications (and generally covers most LaserDiscs).

* CX - CX audio mode is on/off
* Disc size - 12 or 8 inches
* Disc side - 1 or 2
* Teletext - True if teletext is present anywhere on the disc
* Copy allowed - True if copying is allowed
* Standard video - True if main content is standard video
* Sound mode - Mainly mono, stereo or bilingual (dual-mono)

![](assets/ld-analyse_VBI_Ammend2.png)

## Line scope

The line scope provides an oscilloscope style view of a video line.  The current video line can be selected by clicking on the current frame (this will also open the line scope window if required).

The view is divided into sections by several vertical lines.  The sections are as follows:

* Pilot/Vertical Sync
* Colour burst
* Front-porch
* Visible line
* Back porch

The top horizontal line represents the expected white-level IRE and the bottom horizontal line represents the expected black level IRE.

The two spinboxes on the right show the selected position within the frame using 0-based coordinates within the uncropped output image. The 'Previous' and 'Next' buttons move up or down a line; you can also use the mouse scrollwheel over the spinboxes. When in interactive mode, a green crosshair shows the selected position in the main frame view window.

Left-clicking on the scope view will select the corresponding X position in the main window. Shift-left-clicking will set the black or white level (see 'Video Properties' below).

The number of the selected line is shown using the standard line numbering convention for the current video standard, and as a 1-based line number within the field as used in the ld-decode metadata.

The YC tick-box shows the combined Y (Luminance) and C (Chrominance) values (the combined YC signal is the actual signal present in the original TBC video):

![](assets/ld-analyse_osc-yc.png)

The 'dropouts' tick-box will highlight any dropouts detected on the line in red (in the YC view).  Unticking this box removes the highlighting:

![](assets/ld-analyse_osc-yc-no-do.png)

The Y tick-box filters the original signal to present just the Luminance signal:

![](assets/ld-analyse_osc_y.png)

The C tick-box filters the original signal to present just the Chrominance signal:

![](assets/ld-analyse_osc-c.png)

If you select YC and Y or C, the YC line will dim to allow easier viewing of the sub-signals:

![](assets/ld-analyse_osc-all.png)

## Vectorscope

The vectorscope shows the colour information within the current frame.

Colour information within composite video is represented using two coordinates, U and V, for each point in the image. The vectorscope is a scatterplot of the U and V colour coordinates for all the samples in the frame. An image consisting of a single solid colour will show a single blob on the vectorscope, and an image consisting of patches of several different colours will show a blob for each colour (with faint lines between them for the transitions between colours).

The angle around the chart represents the hue -- red is top left, blue is to the right, green is bottom left -- and the distance from the centre of the chart represents the saturation.

The vectorscope is normally used along with [colour bars](http://web.archive.org/web/20190506044324/http://www.radios-tv.co.uk/Pembers/Test-Cards/Test-Card-Technical.html#Bars) to check that colours are being decoded with the correct hue and saturation, and two graticules are provided that show the correct positions of the colour bar colours for 75% and 100% bars. For NTSC, the graticule also shows lines for the I/Q axes which should line up with elements of SMPTE colour bars.

If your video includes colour bars (or a different test signal with patches of the same colours), you can use the vectorscope to adjust the 'Chroma Gain' and 'Chroma Phase' chroma decoder settings. The gain control zooms the vectorscope in and out, and the phase control rotates it. Some LaserDiscs and videotapes include colour bars as part of the programme; many discs also have colour bars in the lead-in or lead-out, if your player can reach them in service mode.

The screenshot below shows 75% PAL colour bars on the vectorscope. These are correctly adjusted -- the blobs for the colours land in the centre of the graticule targets:

![](assets/ld-analyse_Vectorscope.png)

The 'Defocus' checkbox blurs the dots on the display a little; this can be useful if you have a very good-quality source video and the colour blobs are hard to see.

## Closed Captions

On some NTSC sources closed caption subtitle information is included.  When the closed caption window is open it is possible to scroll through a contiguous sequence of frames (using the next frame button) - if CC information is present it will be typed out into the closed caption window.  Text in the CC window can be cut and pasted into another application if required.  For export of closed-captions from the entire source please see the ld-export-metadata tool.  Note that skipping over more than a single frame will automatically clear the CC output window.

The closed captions viewer is as follows:

![](assets/ld-analyse_ClosedCaptions.png)

## Video parameters

The Video Parameters window allows you to adjust some of the metadata for the current TBC file. You can save these parameters back to the TBC's metadata file using 'File > Save Metadata'.

![](assets/ld-analyse_Video_parameters_NTSC.png)

### Black/white level

The 'Black level' and 'White level' adjust the signal levels in the input file that correspond to black and white. The 'Black level' control is like the Brightness control on a monitor, and the difference between the two is equivalent to the Contrast control.

By default, these are set by ld-decode or vhs-decode to the standard values for the current video system. They are shown here as 16-bit hexadecimal numbers, corresponding to the sample values in the TBC file -- digital video standards usually refer to 8-bit values, which correspond to the first two digits here.

You can also set the black and white level in the Line Scope window, by holding down Shift and left-clicking on the scope view. Clicking in the top half of the scope will set the white level, and in the bottom half will set the black level.

The 'Reset' buttons return the black or white level to their standard values. For NTSC video, there are two black level reset buttons, one for standard NTSC and one for the Japanese NTSC-J standard; if you selected the wrong NTSC variant when decoding the video, you can use this to switch between NTSC and NTSC-J.

Note that the difference between the white and black levels is used to adjust the scaling of colour information, so you should set the black/white levels correctly before adjusting the chroma gain.

### Display aspect ratio

'Display aspect ratio' allows you to choose the aspect ratio at which the video is intended to be displayed.

For most video, this should be set to 4:3. You should only change it to 16:9 if your video consists of anamorphic widescreen material, filling the whole screen and compressed horizontally (e.g. "Squeeze LD" LaserDiscs).

## Chroma decoder configuration

The decoder the window starts with is the one **kept in the metadata of the capture** if there is one, and if not one capture is decoded in 3D, a stack of LaserDiscs in 3D and a stack of tapes in 2D, with the phase compensation turned on for a tape (a tape format in the metadata, or a capture made by vhs-decode). The log says which. *Config > Keep the decoder settings for this capture* writes the decoder and its settings now in the window (chroma gain and phase, noise reduction, adaptive filter thresholds, phase compensation) in the metadata of the capture (its `.tbc.db`, `.tbc.json` or LDX file; a backup of a metadata file is kept as `name.bup`): ld-analyse and ld-chroma-decoder take them as their default for the capture from then on.

This window lets you adjust the chroma decoder's settings. Most of the options here correspond to command-line arguments to the `ld-chroma-decoder` tool, so you can use it prior to decoding to find the best settings.

### Chroma gain

The 'Chroma gain' slider adjusts the saturation of the colour information in the image; it's like the Colour control on a monitor.

In an ideal world, this should be set to 1.0. Because colour information is stored in high frequencies in composite video, and high frequencies are usually the first to be lost in low-quality video, in practice you will often need to set this to a higher value in order to get correct colour reproduction. Make sure that you've set the black and white levels correctly first, though (see Video Parameters above).

### Chroma phase

The 'Chroma phase' slider adjusts the phase of the chroma signal before it is decoded into colour information. For NTSC, this behaves like the Hue control on a monitor. PAL monitors don't have a Hue control because they cancel phase errors automatically at the cost of reduced saturation; you can adjust this to maximise saturation with a standard PAL decoder, or to minimise Hanover bars with a Simple PAL decoder.

The best way to adjust chroma gain and phase is to use the vectorscope display with colour bars; see above.

### Luma noise reduction

Luma noise reduction applies a simple noise reduction algorithm to the luma signal.  High-frequency signals will be discarded unless they're larger than the value set here.

Many LaserDisc players use this kind of noise reduction. For command-line decoding, you usually want to disable this and use a better-quality external noise reduction algorithm (ffmpeg provides several).

### Standard and decoder

The window shows the **standard** of the capture (PAL, PAL-M or NTSC), and a **Decoder** list for it: *Comb PAL (PALcolour)* and *Transform PAL* (PAL and PAL-M) or *Comb NTSC* (NTSC), which are the decoders ld-chroma-decoder has had, and *HVD*, the holographic-variational decoder, which works for all three standards. What is below the list changes with the decoder: its own chroma filter and settings, then the chroma gain, chroma phase and luma noise reduction that every decoder shares (HVD uses them all). For a **VideoDisc (NTSC-VHD)** the list has *HVD* only, and the non-standard subcarrier is on and cannot be turned off (a VideoDisc has a subcarrier that is not the standard one); a SECAM capture is decoded as PAL for now (there is no SECAM decoder).

### HVD

HVD separates luma and chroma by solving for the picture that fits the composite signal and is smooth in chroma, instead of filtering it. It is slower than the others and often cleaner on fine detail (cross-colour, dot crawl). The page has the separation (HVD 2D takes each field by itself, `hvd2d` at the command line; HVD 3D also uses the frames around it, `hvd3d`), the **fast mode** (on by default: the solver stops early and has a smaller budget, at about the same quality; `--hvd-no-fast`), the **GPU** box (the solver runs on the OpenCL GPU of the machine, with the same picture and faster, 3D most of all; it is greyed out when there is no such GPU, and it is a choice of the machine kept in the settings of the program, not with the capture; `--hvd-gpu`), the solver iterations (`--hvd-iterations`: more is slower and cleaner) and, in 3D, the weight of the neighbouring fields (`--hvd-strength`, 0 is measured on the picture), the frames each side that are looked at (`--hvd-overlap`), the fields after a field as well as before (`--hvd-no-bidirectional`), the selective 3D (`--hvd-selective`: 3D only where the picture is ambiguous) and the passes (`--hvd-passes`). It also has the order of the fields (from the metadata, or forced), the automatic colour control, monochrome, the chroma smoothness (`--hvd-smoothness`), the spectral-symmetry initialisation, and the **non-standard subcarrier** with its frequency in Hz (`--hvd-subcarrier`), for a source whose colour subcarrier is not the standard one, such as the VHD (2556818.2 Hz); with the box on and a wrong frequency the picture is black and white, so leave it off for ordinary NTSC, PAL and PAL-M. The settings are kept with the capture as the others are (`hvdIterations`, `hvdStrength`, `hvdOverlap`).

### Transform PAL and Comb NTSC settings

Each of the two decoders has some options that control how chroma (colour) and luma (brightness) information are separated - the chroma filter - and then some that control how chroma information is turned into actual colours.

### PAL

![](assets/ld-analyse_ChromaPAL.png)

The 'Chroma filter' radio buttons let you select between three different chroma filters, corresponding to `pal2d`, `transform2d` and `transform3d` at the command line. PalColour is a simple PAL-D decoder, like most monitors, that will give reasonably good results on very poor quality or nonstandard video. The others use the BBC's high-quality Transform PAL algorithm: Transform PAL 2D uses a single field, and Transform PAL 3D uses multiple fields for better quality (but is slower).

The 'Transform threshold' slider controls how Transform PAL identifies chroma information. The default value of 0.4 is usually appropriate, but you can adjust the threshold to make it treat more or less information as chroma, which may be useful on extremely noisy video. (The command-line tool has an additional mode that lets you specify per-frequency thresholds; this isn't supported in ld-analyse yet.)

'Overlay FFT visualisation' draws a visualisation of the Transform PAL frequency bins on top of the video. If you know a bit about how the Transform PAL algorithm works, you can use this to see how much chroma information it's detecting (brighter colours mean more chroma) and where the symmetries are.

Normally the output of Transform PAL is fed through PalColour's PAL-D decoder to produce colour output. 'Use Simple PAL decoder' uses a PAL-S decoder instead - it produces better vertical colour resolution, but it's sensitive to phase errors in the input (producing "Hanover bars", where adjacent pairs of lines have different hue).

### NTSC

![](assets/ld-analyse_ChromaNTSC.png)

The 'Chroma filter' radio betters let you choose between three different chroma filters, corresponding to `ntsc1d`, `ntsc2d` and `ntsc3d` at the command line. The 1D decoder is a simple notch filter, producing very poor quality output. The 2D decoder is an adaptive 3-line decoder that uses a heuristic to combine information from adjacent lines within a single field. The 3D decoder uses a heuristic that combines information from lines across five fields. 3D will give the best results, particularly for material like animation that often has repeated content between fields, but it's much slower than 2D.

The 3D filter uses the output from the 2D filter, which in turn uses the output of the 1D filter. So if you're seeing an artefact in the 3D output, you can often check the 2D output and the 1D output to see where it came from.

'Phase compensating decoder' adjusts automatically for small chroma phase errors by measuring the colourburst on each line. ld-decode and vhs-decode already do a first pass at this during decoding, but enabling this option will usually improve things further, especially for noisy sources. It is turned on by default for tape-sourced video.

Unticking 'Enable adaptive filter' disables the 3D filter's heuristic, making it always compute chroma based on the difference from the previous frame. This will produce horrible results for moving images, but essentially perfect output for a still image, so you can use it to get the best quality output if there is absolutely no motion between this frame and the previous one.

'Overlay adaptive filter visualisation' shows you what source the 3D heuristic is using for each sample in the image. Red means the same line, yellow the same field, green field -1 or +1, blue field -2 and purple field +2.

'Chroma noise reduction' applies a simple noise reduction algorithm to the chroma signals.  High-frequency signals will be discarded unless they're larger than the value set here. Many LaserDisc players use this kind of noise reduction. For command-line decoding, you usually want to disable both of these and use a better-quality external noise reduction algorithm (ffmpeg provides several).

# The Help menu

The help menu contains an about option that displays information about the application.

## Opening a stacking session

The sources of the session can be TBC or CVBS captures (all of one kind); the status bar says which, for example "NTSC stack (2 sources, CVBS)". A `.stack` stacking session (see [ld-stacker-gui](ld-stacker-gui.md) and [ld-disc-stacker](ld-disc-stacker.md)) can be opened in its place: the stack of its sources is made as the frames are asked for, so it is shown, played and decoded without being written to a file first. It is the same stack that ld-disc-stacker writes for the session, and decoding it gives the same picture as decoding the file. The sources are lined up by the numbers of the disc that their VBI gives (then by their offsets), and the stack goes from the earliest frame of any source to the latest of any: where no source has a frame it is a blank, padded frame. A source that has a mapping (the file beside it with _map in its name, or the track of an LDX file that is its mapping) is read from that mapping if its metadata do not say it is mapped already and its `followMap` is not off in the session; a source that has none is used as it is (nothing is mapped from here). The metadata is that of the first source that is on for the parameters, and of the first source that has each frame for the fields, with no dropouts (the stack has filled them) and no VITS measurements. The SNR of the stack is therefore measured from the video as soon as the session is opened (Measure from the video is ticked, and the graphs fill as it goes), and gives the values ld-stacker-gui shows for the stack. The metadata of a session cannot be saved, but if the session keeps the SNR that was measured of its stack (see the container format, section 13), the metadata have it as the SNR of the fields, as the metadata of a capture do.

## Reading the graphs

Move the cursor over an analysis graph (SNR, dropouts) to read it: a dotted line follows it, and a box gives the frame number and the value of each curve at that frame, in dB for the SNR graphs.

## LDX files

An LDX file (see [the container format](../Specifications/container-format.md)) can be opened where a TBC file is: `capture.ldx` is the capture it holds (or the stack of the session it keeps), and `capture.ldx#3` is the track 3 of a file that holds several captures. The fields and the metadata are read from the file, and nothing is written to it.

## LDX stream

With `-`, an input that begins as a Matroska file does is an LDX stream, whatever `--system` says (it is looked at, not assumed) (`ld-container pack capture.tbc -o - | ld-analyse -`): the video system and TBC or CVBS come from it, and its video is shown as the video of any pipe is, as it arrives. `--input-format ldx` says so. Its audio and EFM tracks are used too (see Audio, above).

# A capture that ends early

A capture that is cut short (a file that was not finished, or that is still being written), or whose metadata describe more video than the file holds, is shown as far as it goes. The frames end at the last whole one: the frame count, the slider and the playback stop there, and what is asked of the end of the file is a blank field (and a warning in the console), not a fatal error. The same goes for an LDX file or a stream that ends inside a field. The tools that process video (`ld-chroma-decoder` and the others) still stop with an error on such a file, as they should.
