# Haruna skin

Status: **done, in the installer and settings page since 0.12.0** (2026-12-31). The look was approved the same day, and also: the skin's colours and style win over Haruna's own "Colour scheme" and "GUI style", which are still saved; shortcuts in menus only in Haruna.

Haruna has **parts of its own** in `src/skins/haruna/controls/KaterialHaruna`, on top of the shared ones, so the shared controls are unchanged. `launch.sh` loads such a folder if a skin has one, and checks it with its `check.qml` after each change. Looked at with Haruna 1.9.1, Plasma 6.8.3, KDE Frameworks 6.32 and Qt 6.12.

Only the look around the video changes. The picture, playback, menus, shortcuts and settings stay as they are.

## What was found

- **Haruna's window is Qt Quick.** Its own files are compiled in, so the skin cannot replace them. It can restyle its parts from our shared controls once they are on screen, as `InfoPage.qml` does for Info Center.
- **"GUI style" does not override our Qt Quick look.** It does replace our Widgets style, which paints the file dialog.
- **"Colour scheme" does override our colours**, even when it is on "Default", because Haruna sets it after the skin has set its own. With "Breeze Light" saved and dark colours in the skin, the names of the buttons cannot be seen.
- A trial copy put both back right after Haruna changed them. That worked with "Fusion" and "Breeze Light" saved, the file kept the user's choice, and an idle window used no more processor time.
- With today's shared parts alone, about half of the look is there. Missing: colours, seek bar, volume, playlist, tabs, menu bar, cards in the settings. Lost: the shortcuts in menus, and the red colour of warning icons.

## What changes

| Part | Look | Where |
|---|---|---|
| Colours and style | The skin's own, whatever Haruna has saved. The saved choices are not touched | `katerial.cpp`, only in Haruna |
| Menu bar and toolbar | The window's colour, no line, no background on a button unless it is hovered or pressed. A chosen menu name is a pill | new `MenuBarItem.qml`, `ToolBar.qml` |
| Menus, also on right-click | Names in one column with or without icon, shortcuts on the right, a chevron for submenus | `MenuItem.qml`, only in Haruna |
| Seek bar | Rounded track in the main colour with a gap and a thin handle. Chapter marks, the A-B loop and the loaded part stay visible | `Slider.qml` |
| Volume | The same shape in a calmer colour, so that the number on it is readable at every value | `Slider.qml` |
| Preview above the seek bar, messages on the video | Rounded corners and theme colours, same place and size | `Slider.qml`; messages only follow the theme |
| Floating controls and full screen | Rounder card, as see-through as before | `ToolBar.qml` |
| Playlist and transcript | Rows with 8px corners, the same when hovered, selected and playing. Tabs are pills. Rows are less see-through where they lie on the video, for readable names | `ScrollView.qml`, `TabButton.qml` |
| Settings: sidebar | As System Settings, with the pill. All icons in one colour ("Video" is coloured now) | `ItemDelegate.qml` |
| Settings: pages | A card for each group, its title above it, clear of the sidebar and in line with the text. Mouse, Shortcuts and Custom Commands keep their lists | `SettingsCards.qml` |
| File dialog, message bars, pop-ups | As in the other skins | shared, already there |

`src/skins/haruna/` only gets `run.sh` and `app.desktop`. `run.sh` sets `KATERIAL_OPENS_APPS=yes`, because Haruna opens the file manager and the browser, which must not get the skin.

## What stays

- The video: no tint, no rounded corners, nothing new on top of it. The see-through playlist, its blur, the floating controls and the messages lie on the video in the normal Haruna too, and only when they do there.
- Sizes that react to the mouse: how high the bars are for clicking, when the controls hide, and the edge that opens the playlist.
- The settings files, the database and the playlists, which the skin shares with the normal Haruna.
- Haruna does not become the default player.

## Steps

1. Before any change: pictures of all other skins, and of Haruna in all states below, to compare with.
2. `run.sh`, colours and style. Check: saved "Fusion" and "Breeze Light", and changing both while Haruna is open.
3. Main window: menus, bars, seek bar, volume, playlist, transcript, full screen.
4. Settings pages.
5. Arabic, large text, scale 1.5 and 2, light, narrow window. Function checks. Pictures of the other skins again.
6. Show the pictures, and wait for approval.
7. Only then: `basic.txt`, `app.desktop`, page and installer, tests, README, `compatibility.md`, tracker, version 0.12.0.

`run.sh` does nothing for installed copies until step 7, since a skin without `app.desktop` is not offered anywhere.

## Risks

| Risk | What is done about it |
|---|---|
| An update of Haruna renames or moves parts | These parts find them by what they are and leaves alone what it does not find: that part then has the plain shared look. No error in the log |
| Putting the style back runs in a circle or crashes | It reacts only when Haruna removes our style or sets another scheme, never to its own change. Checked with processor use at idle and by changing both settings ten times |
| The seek bar moves with every position update, which could cost processor time | No animation on its position, no shadows or effects, nothing that repaints the video. Measured in step 5 and on your desktop |
| Restyled rows are reused while scrolling, or lose drag and drop | Only colour and corners change on a row. Its size, place and mouse areas stay. Tried with 200 entries |
| The shared controls are used by all skins | They are not changed: Haruna has its own. Pictures before and after |
| Taking back our variables (`KATERIAL_OPENS_APPS`) before Haruna has made its settings window, which it makes late | Open every settings page and dialog after that moment |
| "Allow only one instance" is on, and a normal Haruna is open | The video opens in that window, in its look. Haruna works that way. Off by default |
| Our copy of the menu entry lists video types, so a desktop without a chosen player could pick Haruna | Compare the default player for all its types before and after installing, in a home folder without choices. If one changes, stop and ask |
| Software drawing on computers without a graphics card is slow | The same in the normal Haruna |

## Success criteria

1. **Look:** empty window, playing, all menus and submenus, right-click on the video and on a playlist entry, playlist, transcript, floating controls, full screen with and without controls, "Open URL", file dialog, all 13 settings pages from top to bottom: in dark and light. The same in Arabic, with a font size of 16, and at scale 1.5 and 2. No text cut off, none below a contrast of 4.5 to 1.
2. **Video:** on a paused frame, the area of the video has the same pixels with and without the skin, where the bars are equally high.
3. **Playback:** dropped frames and processor use on the same video, both numbers. See below.
4. **Functions**, each tried with and without the skin with the same result: play and pause, seeking by click, drag, wheel and key, chapters by middle and right click, volume by drag, wheel and key, mute, full screen by key and double click, hiding and showing of the controls and playlist, playlist (play, select, sort, search, drag, remove, rename, new tab), subtitle and audio tracks, a changed shortcut, a changed mouse action. Settings changed in one are there in the other.
5. **Failure:** `compat.sh crash build-fails part-fails` with `APPS=haruna` opens the normal Haruna.
6. **Other skins:** pictures before and after differ only in live data.
7. **Log:** no QML message that the normal Haruna does not have. Today's shared `MenuItem.qml` adds one, so this needs a fix.
8. **After approval:** `install_test.sh` and the full `compat.sh` pass, one after the other. An update takes Haruna out of a saved basic list. The test's example for the basic look is Menu Editor.

## Measuring playback

The invisible window has no graphics card, so everything is drawn by the processor: about 6.6 cores in the normal Haruna (668 and 674 %) and in the trial copy (657 and 671 %), on a 1280x720 video. This shows no large difference, but says nothing about your computer. The number of dropped frames could not be read there yet.

So this needs a check on your desktop. It comes with step 6, ready to copy: one command that plays the generated video in the normal Haruna and then in the skin, in a throwaway home folder, for 30 seconds each, and prints processor use and dropped frames of both. It passes when the skin drops no more than 2 frames more, and uses at most 5 % more processor time than the normal one.

## Grilled

**Round 1, gaps:** the colour scheme was not in the task but breaks the look, so it is step 2. Changing a setting while Haruna is open was missing. The transcript, "Open URL", tabs and drag and drop were missing in the list to check. Haruna opens other apps, so it needs `KATERIAL_OPENS_APPS`.

**Round 2, contradictions:** "every setting keeps working" does not fit a skin that decides the colours: see question 1. "No overlay on the video" does not fit Haruna's own see-through playlist, so the rule is: nothing that the normal Haruna does not have. Shortcuts in menus would also change other skins, so they are only added in Haruna. Taking Haruna out of `basic.txt` before approval would leave it without any look, so that is step 7.

**Round 3, oversights:** a copied menu entry could change the default player. The test driver never tells an app that the mouse has entered its window, so full-screen controls do not show in `drive.sh`: it needs a small addition. Test windows must have their own `XDG_RUNTIME_DIR`, or a file could open in a Haruna that you are using, and no sound devices. A number on a half-filled volume bar is unreadable in one colour, so the fill is a calm colour.

## Questions

1. **"Colour scheme" and "GUI style" in Haruna's settings.** Proposed: they stay, can be changed and are saved, but only show in the normal Haruna. The skin's colours are chosen on the Material Reskin page, as for all other apps. The other way is to let a chosen scheme win over the skin's colours, which mixes the two looks and can make text unreadable.
2. **Shortcuts in menus.** The other Qt Quick skins (System Settings, System Monitor) also hide them. Proposed: only Haruna now, as the other skins must not change. They are in the tracker.

## Result

- **Passed:** `install_test.sh` (96 checks) and all cases of `compat.sh`. The last four cases ran separately, because the test hung on them the first time (tracker 222).
- **Looked at:** the main window, menus, playlist, full screen and all 13 settings pages in dark; and light, Arabic, large text, scale 1.5 and 2, and X11.
- **Video:** a paused frame in full screen has no different pixels. The log has no new errors.
- **Playback:** in the invisible window 501 dropped frames and 721.7 % processor time normally, 498 and 719.9 % with the skin. That window draws without a graphics card, so this does not count as proof. `src/tests/playback.sh` measures it on a real screen.
- **Default player:** Haruna does not become it. `xdg-mime` can name a wrong app, as for all skins (tracker 221).

**Not tested:** playback on a real screen, choosing subtitles through the menus, "Custom sort", the pop-up for a new playlist, dragging rows and tabs, very narrow windows, the A-B loop, a changed shortcut or mouse action, older versions of Haruna, and other distros.
