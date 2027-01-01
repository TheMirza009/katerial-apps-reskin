# Share picker for Hyprland

Status: **approved on 2027-01-01, steps 1 to 4 are next.** Nothing is built yet. Tracker row 224. Tried with Hyprland 0.57.2, its portal (`xdg-desktop-portal-hyprland`) 1.5.0, Quickshell 0.3.2 and Qt 6.12.

The dialog that asks which monitor, window, workspace or region to share, in Material 3 Expressive and with live previews. The look is the approved mock-up `expressive-2`, and it is not designed again. It is our own code, not a copy of another picker.

## What was found

The mock-up was started by the real portal, in an invisible desktop with two monitors. A test program asked to share, as a browser does, and saved the picture it received.

| Tried | Result |
|---|---|
| Monitor, window, workspace | The right one each time |
| Region, also on a monitor at scale 1.5, and on a turned one at 1.25 | Exactly the part that was drawn |
| Region pulled over to another monitor | Ends at the edge of the first one |
| Our picker under the name of the standard one, in `~/.local/bin` | The portal starts it, without any change to `xdph.conf` |
| 18 windows | Open in 0.5 seconds, smooth, 15 % of one processor core, 260 MB |

These went wrong in the mock-up. Fixes marked "tried" work in a throwaway copy:

| Problem | Fix |
|---|---|
| With `QT_SCALE_FACTOR` set, **another area was shared than the one drawn** | `run.sh` unsets it and `QT_SCREEN_SCALE_FACTORS` (tried) |
| The picker's monitor is unplugged: the picker stays open without a window, Escape does not reach it, and nobody can share any more | It ends as "cancelled" when the monitors change (tried) |
| Quickshell crashes: its own crash window opens, and sharing waits until that is closed | `QS_DISABLE_CRASH_HANDLER=1`, then the standard picker opens (tried) |
| `hyprctl` does not answer: an empty dialog opens | "Open" is only written when there is something to choose, so the standard picker opens (tried) |
| A helper program that is left running holds up the portal until it ends | Everything that `run.sh` starts gets no output of the portal (tried) |
| The dialog is 840 wide and up to 652 high: too large for a turned monitor that is 720 wide, or one that is 600 high | It gets narrower with fewer columns, and the list shorter (to do) |
| Workspaces with a name instead of a number are missing | The list of the portal decides (to do) |

## How it works

1. Like all our skins, the picker gets a stand-in in `~/.local/bin`, here for the command `hyprland-share-picker`. `menu.sh` already does this from `app.desktop`, with `Exec=hyprland-share-picker`.
2. An app wants to share. The portal starts that command, and so our `run.sh`.
3. `run.sh` opens our picker with Quickshell and waits.
4. The picker writes "open" to a temporary file once it shows something to choose, and then the choice or "cancelled".
5. `run.sh` prints the choice for the portal, in the line it expects: `[SELECTION]r/region:DP-2@120,100,700,400`, or `screen:`, `window:` or `workspace-id:`. The `r` is there only when "Remember" is on.

**The standard picker opens instead** when Quickshell is missing, when ours has not opened within 5 seconds (it is stopped then), or when it ends without a choice or "cancelled". It gets the same lists, and its answer goes to the portal unchanged. `run.sh` must look for it with `real_command`: under its plain name it would find itself, without end.

`xdph.conf` is never needed, read or changed. So switching it off or uninstalling leaves nothing that could break: the stand-in goes, and the portal finds the standard picker again.

**If `custom_picker_binary` is set in `xdph.conf`, that picker wins and ours is never asked.** The user then removes that line and restarts the portal (`systemctl --user restart xdg-desktop-portal-hyprland`), because it reads the file only when it starts. This ends a share that is running. README and `install.sh` say so.

**What is offered** comes from the lists of the portal (`XDPH_WINDOW_SHARING_LIST`, `XDPH_OUTPUT_SHARING_LIST`, `XDPH_WORKSPACE_SHARING_LIST_V3`). `hyprctl -j` only adds places and sizes for the previews. A window without a preview is still offered, with its icon. Without a list of workspaces, as older portals have none, that tab is not there.

## Files

All in `src/skins/share-picker/`. Nothing in `src/shared/` changes, so the other skins cannot either.

| File | What it does |
|---|---|
| `run.sh` | Starts ours or the standard picker, and passes on the answer |
| `app.desktop` | Name, icon and `Exec=hyprland-share-picker`. **No `X-Katerial-DBus`**: that would replace the whole portal |
| `shell.qml` | Lists, colours, previews and the answer |
| `Picker.qml` | The dialog |
| `Areas.qml` | Drawing a region |
| `Badge.qml`, `Cookie.qml`, `Shapes.js` | The shapes, from Google (Apache 2.0, with its licence) |
| `Symbols.ttf` | The few symbols it uses, which can be filled. The shared symbol font cannot |

About 700 lines. Quickshell is optional: without it only this picker is missing.

**Colours.** Quickshell removes the variable that loads our style, so `Katerial.Theme` cannot be used. `shell.qml` reads the same files itself, by the same rules as `theme.h`: the shell's wallpaper colours, else `dark.json` or `light.json`, with the main colour and mode of the page. It follows changes of them.

## What changes from the mock-up

- **"Remember this choice" starts switched off**, as in the standard picker, unless the portal passes `--allow-token`. With it, an app can share again without asking.
- The dialog fits small and turned monitors.
- The keyboard focus gets a visible outline.
- No example pictures, and no names of windows in any log.
- Quickshell does not watch our files, or an update of the skin would restart an open dialog.

## Steps

1. `run.sh` with the fallback, and `src/tests/share_test.sh` with every way to fail. First, because it protects screen sharing. Start from `trial/`, where both were tried.
2. The picker, from the mock-up, with the changes above.
3. The other cases of `share_test.sh`.
4. Show pictures, and give the user one command to try it on the real monitors without sharing anything. **Stop for approval.** Until here there is no `app.desktop`, so nothing offers or installs it.
5. Only then: `app.desktop`, README, `install_test.sh`, `compatibility.md`, tracker, version 0.13.0 (Discover becomes 0.14.0). Then the user updates, switches it on, and shares from a real browser.

**On or off after installing:** the rule that is already there. A new installation asks, and Enter means all skins. An update leaves a new skin off until it is switched on under Material Reskin.

`share_test.sh` uses throwaway home folders, a bus of its own and invisible Hyprland windows, a few at once. It skips itself when Hyprland or its portal is not installed, as on GitHub.

## Risks

| Risk | What is done about it |
|---|---|
| An update of Hyprland, Qt or Quickshell breaks ours. Most likely after an update of Qt, when Quickshell was not built again | The standard picker opens. `share_test.sh` shows what broke |
| Hyprland changes the line it reads | Ours opens, but sharing fails, and `run.sh` cannot notice. Switching ours off brings the standard one back. All other pickers use this line too, so it rarely changes |
| Ours freezes after it has opened | Nobody can share until it is closed. `run.sh` cannot tell a frozen dialog from one that is being read, and the standard picker has the same problem |
| `~/.local/bin` does not come first in the portal's PATH | The standard picker opens. Hyprland passes its own PATH on, so this is the same as for our other commands, and README explains it |
| `install_test.sh` and `compat.sh` go through all skins | `compat.sh` leaves it out, as it cannot open without Hyprland. `install_test.sh` expects it only where `hyprland-share-picker` is installed |
| Hyprland asks for permission to take pictures (`enforce_permissions`, off by default) | Not tried. README says to allow Quickshell |
| Hidden windows show an old picture | Apps stop drawing them. This cannot be changed |

## Success criteria

Each one is a case in `share_test.sh`, or a picture that was looked at. "Received" means the picture that the test program got.

| # | Passes when |
|---|---|
| 1 | Monitor, window, workspace and region are received with the right content and size: on both monitors, at scale 1, 1.25 and 1.5, and turned. A size may differ by 1 pixel |
| 2 | Of two windows with the same name and app, the chosen one is received |
| 3 | A region drawn from all four corners and over the edge is right. A plain click, Escape and right click share nothing. "Select Again" replaces it |
| 4 | With `QT_SCALE_FACTOR=1.5` the region is still the one that was drawn |
| 5 | Escape, Cancel and a click outside share nothing, and the standard picker does not open |
| 6 | The standard picker opens within 6 seconds **and shares the right monitor**: without Quickshell, with a mistake in `Picker.qml`, when ours crashes before and after opening, when it freezes before opening, and when `hyprctl` fails |
| 7 | After unplugging the monitor in the dialog and while drawing, the portal can be asked again right away |
| 8 | "Remember" off: the app gets no permission to ask again silently. On: it does. It starts off |
| 9 | Nothing of ours is running or left in the temporary folder one second after each case |
| 10 | Workspaces with a name are offered and received. Without the list of the portal, the tab is not there |
| 11 | Pictures in dark, light and with a green main colour; with 1 and 18 windows, long and Arabic names; on monitors of 1000 × 600 and 720 × 1200; without animations. Nothing is cut off, every text has a contrast of at least 4.5 to 1, and it looks like the mock-up |
| 12 | Open within 0.6 seconds, also with 18 windows |
| 13 | No title of a test window is in any file that the picker leaves |
| 14 | After step 5: `install_test.sh` shows that the stand-in is there when it is on and gone when it is off or uninstalled, that an update leaves it off, and that `xdph.conf` is unchanged. Then `compat.sh` passes |
| 15 | By the user: it is smooth on the real monitors, and a real browser shares a window and a region |

## Grilled

**Round 1, gaps.** The first plan did not know about the variables for scaling, unplugged monitors, Quickshell's crash window, an empty dialog when `hyprctl` fails, or turned and narrow monitors. Two of them shared the wrong thing or blocked sharing. All are in the table at the top.

**Round 2, contradictions.**
- The plan needed a line in `xdph.conf`, which stops all sharing once our folder is gone, and promised a switch that only worked with that line. Our usual stand-in needs neither.
- "The portal's lists decide" did not fit "a window without a match is not offered". It is offered, without a preview.
- "On after installing" did not fit our rule for updates. The rule stays.
- "Colours follow the page" was to use a part that cannot be loaded in Quickshell.
- "`install_test.sh` passes" did not fit its fixed list of skins.

**Round 3, oversights.** `run.sh` could start itself without end. A service entry in `app.desktop` would have replaced the whole portal. An update of the skin could restart an open dialog. A program left behind holds up the portal. One suspicion was wrong: closing an output early does not lose the answer.

## Prompt for a new chat

```text
Build steps 1 to 4 of Docs/plans/share-picker.md: our own screen-share picker for Hyprland. I have approved the plan and the look. Nothing is built in the project yet.

READ FIRST, in full: AGENTS.md, CONTRIBUTING.md, Docs/workflows/claude.md and clean_monolith.md, and the plan. Then ~/Projects/katerial-mockups/share-picker/README.md.

WHERE THINGS ARE, all in ~/Projects/katerial-mockups/share-picker/
- expressive-2/ is the approved look. Copy from it, do not redesign it. Live previews and drawing a region already work there (try-live.sh).
- trial/ has the tried run.sh with the fallback, a picker that writes its answer to a file (proto/), and rig.sh, which runs the cases in cases.d/ with the real portal in an invisible Hyprland. Example: OUT=$(mktemp -d) OWN=1 ./rig.sh f-normal
- This is trial code: rewrite it cleanly for the project. proto/ cannot answer for windows and workspaces yet; picker.sh shows how to find their numbers in the portal's lists.
- Never change or delete anything in that folder. Its pictures show private names, so never copy them into the project.

WHAT TO DO, in this order
1. src/skins/share-picker/run.sh with the fallback to the standard picker, and src/tests/share_test.sh with every way to fail. Show that the standard picker can also share, not only that it opens.
2. The picker itself, with everything under "What changes from the mock-up".
3. The other cases of share_test.sh.
4. Pictures of every state in criterion 11, and one command for me to try it on my real monitors without sharing anything.
Then STOP and show me. Do not add app.desktop, change the installer, README or version, or start step 5 or the Discover skin before I approve.

EASY TO GET WRONG
- run.sh must find the standard picker with real_command, or it starts itself without end.
- Unset QT_SCALE_FACTOR and QT_SCREEN_SCALE_FACTORS, or another area is shared than the one drawn.
- Set QS_DISABLE_CRASH_HANDLER=1, and give nothing that run.sh starts the portal's output.
- Write "open" only when there is something to choose.
- Quickshell reports the workspaces of this Hyprland wrongly. Use the portal's lists and hyprctl -j.
- Do not name a QML property onPrimary or similar: QML reads it as a signal handler.
- "Remember this choice" starts off.

RULES
- No git commands that change anything. I commit.
- Never touch ~/.config/hypr, ~/.local/bin, my running portal, my settings or default apps. Never run install.sh on my system.
- Test only in throwaway home folders and invisible windows, with made-up windows. Never use ydotool: it moves my real mouse.
- Stop only programs that you started, by their id. No "rm -rf" on a variable in scripts.
- Change nothing in src/shared or the other skins.
- Run independent tests at the same time, about 4 invisible desktops at once. Never run compat.sh and install_test.sh together, and do not edit src/shared or src/skins while a test runs.
- Look at every picture you make.
- Add every bug you find to BUG TRACKER.md right away. This work is row 224.
- Do not start other agents. Use plain, simple language with me.

DONE WHEN criteria 1 to 13 of the plan pass. Give me a list with each criterion and the test or picture that shows it. If one cannot be met, say so instead of changing it, and tell me honestly what was not tested.
```
