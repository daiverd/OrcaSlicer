# Accessible OrcaSlicer 2.5.4-a11y.1 (preview)

I'm fully blind, I use NVDA, and I'm making OrcaSlicer usable with a keyboard and a screen reader. This preview is OrcaSlicer 2.5.4 with that work added, so you can try it before it reaches an official release. It is unofficial: the OrcaSlicer team doesn't publish or support it. The public index of accessibility issues and PRs is [#10093].

David Sexton ([@daiverd](https://github.com/daiverd))

## Download

Get the build for your system from the [2.5.4-a11y.1 release][release]. The builds are unsigned, so expect Windows SmartScreen and macOS Gatekeeper to warn before the first start.

The preview uses the same settings folder as a normal OrcaSlicer install, so your printers and profiles carry over. Back that folder up first: in OrcaSlicer, Help > Show Configuration Folder opens it.

The preview's update check looks for new previews on this fork's releases, not for OrcaSlicer releases.

This is for testing, not for production printing.

## What it is

- [OrcaSlicer 2.5.4][base] (upstream branch `release/v2.5.4`, which was still identical to the 2.5.3 release on 2026-12-11), plus [#16788], the Button and CheckBox accessibility work from upstream main that the widget changes below build on.
- The accessibility branches listed in the [branch guide][guide], replayed onto that base. The source is the [`accessibility-2.5.4`][branch] branch.
- Most screen reader support is Windows-only for now; see [Platforms](#platforms).

## Keyboard

Every key the preview adds or unblocks, by area. Unless an item says otherwise, it was tested with NVDA on Windows 11 on its main-based branch. This 2.5.4 build has not been tested by ear yet. "Windows" marks a fix that only applies there.

### Moving around the main window

- **F6 and Shift+F6** move between the top bar, the main tab strip and the current page, and wrap. The strip lands on the selected tab, a page on its first control.
- **Left, Right, Home and End** on the main tab strip move focus between tabs without opening them. **Enter or Space** opens the focused tab and keeps focus on it.
- **Ctrl+Tab** lands on the selected tab button instead of on the unnamed strip.
- **Tab and Shift+Tab** leave every container instead of cycling inside it. Both tab strips (the main one, and the strip of the Auxiliary and Calibration panels) are one Tab stop each, with arrow keys inside. The object list, the per-object settings grid and the object search popup let Tab out. Separators, hidden side tools and other decorative controls are no longer Tab stops.
- **Tab** out of a multi-line text box (the custom G-code boxes, Notes) reaches the next control. Windows.
- **Arrow keys** move only inside composite widgets (tab strips, lists, toolbars), never between ordinary buttons.
- **Page Up and Page Down** on a sidebar control page the settings list, not the main tab.

### Tab strips, combo boxes and lists

- **Home and End** jump to the first and last tab of the Process, Settings and Preferences page strips.
- **Alt+Down, Alt+Up and F4** open a combo box's list. **Alt+Space** opens the window's system menu, as elsewhere.
- **On a closed combo box**, Up and Down browse the values and skip action rows such as "Add/Remove filament". Left and Right no longer change the value. Home, End, Page Up and Page Down work.
- **In an open drop-down list**, Up and Down move, Enter picks, Escape closes. In a grouped list (filament presets by vendor), Right or Enter opens a group, Left or Escape goes back to its header.

### Settings and dialogs

- **One Tab stop per Preferences row.** **F1** on any control of a row opens that setting's wiki page, and NVDA reads "Press F1 to open the wiki page for this setting." as the control's description.
- **Tab** reaches the reset and Edit Custom G-code buttons beside a full-width field (custom G-code boxes, Notes, Post-processing Scripts).
- **Tab** in the unsaved-changes dialog skips the decorative panels and reaches each change's checkbox. The dialog opens on its first action button.
- **Tab** reaches the sidebar printer edit button. After editing, focus returns to the printer box.
- **Tab** reaches File, the main menu, Save, Undo, Redo and Calibration in the top bar, and leaves it at either end.
- **Alt+Enter** opens the Transform dialog for the selection (move, rotate, scale). The object menu's Transform > "Transform dialog..." opens it too.
- **The View menu** has four options that were only in the 3D view's popup: Zoom button, Axes, Wireframe, Realistic View.

### 3D view

- **Tab and Shift+Tab** leave the canvas instead of switching Prepare and Preview or collapsing the sidebar. Both stay available as assignable shortcuts.
- **Tab** stops on each item of the main toolbar, the gizmo bar, the assembly view toolbar and the sidebar collapse button, with a focus ring. Screen readers read the focused item. Windows.
- The Preview layer and move sliders are announced. Windows.

### Web pages

- **Tab** no longer gets stuck in the Home, Device and Project pages, and focus returns to the 3D view when the setup wizard closes.
- **Tabbing into a web page** is meant to land on its first or last element, and tabbing out to follow the window's Tab order. The wxWidgets fix behind this is new in this build and not tested in OrcaSlicer yet. Windows.
- **The setup wizard** works with Tab, arrows, Enter and Space: real buttons, checkboxes and radio buttons, headings, named search fields, spoken result counts. **Escape** closes the "at least one must be selected" notice.
- **The other pages** work the same way: Home, Project, Preset Bundle, Plugins and its Terminal, Speed Dial, Flushing volumes. Popup menus open on their first item; arrows, Home and End move; Escape and Tab close the menu and return focus to its button.

## Screen readers

- Orca's custom-drawn widgets report names, roles and states: tabs read as tabs with only the current one selected, drop-downs as combo boxes with their value, checkboxes and radio buttons with their state, icon-only buttons by name. Windows.
- Settings are named after their row label, sections read as named groups, and combo boxes announce a new value once.
- The object list exposes its rows and is named, without a direction key read after every row. Windows.
- Notification errors, slicing progress, and filaments added or removed in the sidebar are announced.

## Platforms

The keyboard changes apply on Windows, macOS and Linux, but I have tested them only on Windows. On macOS and Linux, screen readers get names and roles only from [#16788]'s Button and CheckBox code; the rest of the screen reader support is Windows-only for now.

## Automated tests

Run on 2026-12-11 against commit [f63144f361] of [`accessibility-2.5.4`][branch], built on Windows 11 with clang-cl by `build_win.bat -d -s -l -x --run-tests -i --no-gettext`.

- 3115 tests: 3102 passed, 2 failed, 11 skipped.
- The 11 skipped tests are in the plugin host: 6 symlink and path tests, and 5 Python array tests. The reason for each skip was not checked.
- Both failures are STEP import tests in `tests/libslic3r/test_step.cpp`. The branch changes nothing under `src/libslic3r`.
  - "A cone with a slightly tilted seam imports as a closed mesh": the mesh had 541 open edges; the test expects 0.
  - "A cone band whose boundary ends past the seam meshes its whole surface": the area was 220.07; the test expects 313.77 within 1%.

## Known gaps

- **Unsaved-changes dialog:** OrcaSlicer 2.5 added a checkbox for each change ([#17461]). The list is not yet one named Tab stop with arrow keys; each checkbox is its own Tab stop.
- **The Design tab** (parametric CAD) has had no accessibility work.
- **ImGui overlays** other than move, rotate and scale (the Transform dialog) are not reachable by keyboard or screen reader.

## Reporting problems

Open an issue on [daiverd/OrcaSlicer](https://github.com/daiverd/OrcaSlicer/issues) and say that you're using 2.5.4-a11y.1. Name your screen reader and system, the control, the keys you pressed and what you heard. Please don't report preview problems to the upstream OrcaSlicer tracker.

[#10093]: https://github.com/OrcaSlicer/OrcaSlicer/issues/10093
[#16788]: https://github.com/OrcaSlicer/OrcaSlicer/pull/16788
[#17461]: https://github.com/OrcaSlicer/OrcaSlicer/pull/17461
[f63144f361]: https://github.com/daiverd/OrcaSlicer/commit/f63144f361
[base]: https://github.com/OrcaSlicer/OrcaSlicer/tree/release/v2.5.4
[branch]: https://github.com/daiverd/OrcaSlicer/tree/accessibility-2.5.4
[guide]: https://github.com/daiverd/OrcaSlicer/blob/accessibility-guide/ACCESSIBILITY.md
[release]: https://github.com/daiverd/OrcaSlicer/releases/tag/v2.5.4-a11y.1
