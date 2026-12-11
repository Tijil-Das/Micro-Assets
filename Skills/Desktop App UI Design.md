# Desktop App UI Design — Agent Ruleset

**Audience:** every AI agent that designs or builds UI for a desktop application (Electron, Tauri, native, or a desktop-class web app).
**Purpose:** make it structurally hard to ship an ugly, confusing, inconsistent, or broken interface.
**Status:** MANDATORY. Read fully before writing any UI code. Re-read §20 (Pre-flight) and §21 (Review checklist) on every task.

Keywords: **MUST / MUST NOT** = non-negotiable. **SHOULD** = default; deviate only with a written reason. **MAY** = optional.

---

## 0. How to use this document

1. If you are about to invent a new UI pattern, stop. Find the closest pattern in §5 and §9 and copy its structure. Successful desktop apps are boring where it matters and distinctive only in one or two places.
2. Do §20 (the pre-flight) **before** writing component code. Design tokens come first, screens second, polish last.
3. When two rules conflict, resolve in this order: **(1) Correctness & data safety → (2) Accessibility → (3) Platform conventions → (4) Consistency within the app → (5) Aesthetics.**
4. When a requirement is ambiguous, choose the convention used by VS Code, Finder/Explorer, Slack, Linear, Figma, Notion, Spotify, or Mail. Do not choose the "creative" option.
5. Never claim the UI is done without running the verification in §21, including screenshots at the required window sizes.

---

## 1. The Ten Laws (memorize these)

1. **Clarity beats cleverness.** A user must be able to say what any screen is for within 3 seconds, and what to do next within 5.
2. **One primary action per view.** One visually dominant button/target. Everything else is visually subordinate.
3. **Consistency is a feature.** Same thing looks the same and behaves the same everywhere. Every deviation must buy something.
4. **Density is respect.** Desktop users have large screens, precise pointers and keyboards. They are working, not browsing. Do not build a stretched mobile app.
5. **The keyboard is first-class.** Every action reachable without a mouse; every frequent action has a shortcut; focus is always visible.
6. **Never lose the user's work.** Autosave, undo, confirm-or-undo on destructive actions, draft recovery after crash.
7. **Always acknowledge.** Every click gets visible feedback within 100 ms. Every long operation shows progress. Every failure explains what happened and what to do.
8. **Hierarchy through restraint.** Neutral surfaces, one accent colour, 2–3 text sizes per screen, generous alignment. Emphasis only works when it's rare.
9. **Every state is designed.** Empty, loading, error, partial, offline, disabled, first-run, huge-data, tiny-window. A screen with only a "happy path" is unfinished.
10. **Feel native.** Respect OS conventions (window controls, menus, shortcuts, fonts, dark mode, scrollbars, file dialogs). The app should look like it belongs on the machine.

---

## 2. User psychology → design rules

Each row is a human-behaviour fact and the rule it forces. If a design violates the rule, it is fighting the user's brain.

| Principle | What it means | Rule for agents |
|---|---|---|
| **Hick's Law** | Decision time grows with number of choices | Max ~7 top-level nav items, ~5–7 items in any toolbar group. Hide secondary actions in menus / "More". Never show 12 equal-weight buttons. |
| **Fitts's Law** | Big, close targets are faster to hit; screen edges/corners are infinitely deep targets | Primary targets ≥ 28×28 px (never < 24×24). Put frequent controls near the pointer's work area. Put persistent nav on window edges. Use menu bar / edge-docked toolbars. Never put destructive buttons adjacent to frequent ones without spacing. |
| **Miller's / chunking** | Working memory ≈ 4±1 chunks | Group related controls into labelled sections of ≤ 5–7 items. Use dividers, spacing, cards. Long forms get sections or steps. |
| **Jakob's Law** | Users expect your app to work like the apps they already use | Copy conventions: Ctrl/Cmd+S saves, Ctrl/Cmd+Z undoes, Ctrl/Cmd+, opens settings, Ctrl/Cmd+K opens command palette/search, Esc closes the top layer, right-click opens context menu. |
| **Recognition over recall** | Seeing is easier than remembering | Show options (menus, pickers, recent items, autocomplete) instead of requiring typed memory. Labels beat icon-only. Show shortcuts inside menus and tooltips. |
| **Progressive disclosure** | Show essentials now, details on demand | Defaults visible; advanced in an "Advanced" section, popover, or inspector. Never dump all options on first view. |
| **Gestalt: proximity** | Near things are related | Space between groups ≥ 2× space within groups. Label sits closer to its field than to the previous field. |
| **Gestalt: similarity** | Alike-looking things are perceived as same-kind | Same-function elements share style; different-function elements must look different (primary vs secondary vs destructive). |
| **Gestalt: alignment / common region** | Aligned edges and containers read as order | Align to a grid; every element's left edge must line up with something. Use a container/background to show grouping instead of borders on everything. |
| **Von Restorff (isolation) effect** | The odd one out gets remembered | Use accent colour/weight on ONE thing per view. If everything is highlighted, nothing is. |
| **Visual hierarchy / F-pattern** | Eyes scan top-left → right, then down the left edge | Put identity + primary nav top-left, primary action top-right of its container, key labels left-aligned. |
| **Doherty threshold (~400 ms)** | Productivity collapses when response > ~400 ms | Optimistic UI; show feedback < 100 ms; skeletons/spinners for anything > 300 ms; never freeze the main thread. |
| **Zeigarnik effect** | Unfinished tasks stay in mind | Progress indicators, checklists, "3 of 5 complete", drafts that persist. Resume where the user left off. |
| **Peak–end rule** | People remember the peak and the end | Make completions (saved, sent, exported, finished) feel clearly successful. Make error recovery graceful, not scolding. |
| **Aesthetic–usability effect** | Pretty is perceived as easier and more trustworthy | Polish is not decoration — alignment, spacing, consistent radii/shadows directly raise perceived quality and tolerance for friction. |
| **Cognitive load (intrinsic/extraneous)** | Everything extra competes with the task | Remove decorative noise: no gradients-on-gradients, no 5 border styles, no redundant labels, no animated backgrounds. |
| **Postel / error tolerance** | Be liberal in what you accept | Accept pasted formatting, trailing spaces, case differences, multiple date formats. Validate gently, fix automatically where safe. |
| **Error prevention > error messages** | Best error is the one that can't happen | Disable invalid options (with a reason tooltip), constrain inputs (pickers, steppers), confirm irreversible actions, provide Undo. |
| **Affordance & signifiers** | Things must look like what they do | Buttons look pressable, inputs look typeable, draggable things show grips/cursors, links look clickable. Hover must change cursor/appearance. |
| **Mental models & mapping** | Controls should map to outcomes naturally | Left/right, up/down spatial logic matches the effect. Sliders for continuous values, toggles for instant on/off, checkboxes for choices submitted later. |
| **Flow state** | Interruptions destroy focus | No modal for non-critical info; use toasts/inline messages. No focus theft. No popups on launch. No "tips" over the user's work. |
| **Loss aversion** | Losing hurts ~2× more than gaining | Never silently discard. Always provide Undo, trash/archive, version history, "Restore". |
| **Choice architecture / defaults** | Most users accept defaults | Defaults must be safe, sensible, and the most common choice. Settings should work great at zero configuration. |
| **Habit formation / muscle memory** | Experts stop reading and start doing | Never move frequent controls between releases/screens. Stable positions. Predictable shortcuts. |
| **Novice → expert continuum** | Same app serves day-1 and day-1000 | Menus and visible buttons for novices; shortcuts, command palette, multi-select, bulk actions for experts. Both must exist. |
| **Trust & predictability** | Surprise = distrust | Same action → same result. Show what will happen before it happens (previews, diffs, counts: "Delete 14 files"). |

---

## 3. What makes desktop different (never port mobile/web layouts blindly)

**Desktop affordances to exploit:** large canvas, precise pointer, hover, right-click, drag-and-drop, multi-select, keyboard shortcuts, multi-window, multi-monitor, resizable panes, persistent panels, system menus, file system access, notifications, tray/dock.

**Desktop mistakes to avoid:**
- Single centered narrow column on a 1920 px window with 70 % empty space.
- Giant touch-sized buttons (48 px+), huge paddings, hamburger menus that hide everything.
- Hover-only functionality with no keyboard equivalent.
- Full-screen modals/steppers for tasks that fit in a panel.
- Web-style page navigation that loses scroll position, selection, and context.
- Fixed pixel layouts that break when the window is resized or the OS scale is 125–200 %.
- Ignoring the OS: custom scrollbars that feel wrong, no dark mode, non-native file dialogs, missing menu bar on macOS.

**Window sizing contract:**
- Design target default window: **1280 × 800**.
- **Minimum window size: 800 × 600** (enforce it in the window config). Below that, the app MUST NOT break; it may collapse panels.
- MUST work 800 → 3840 px wide, and at OS scale factors 100 %, 125 %, 150 %, 200 %.
- Restore last window size, position, maximized state, and panel widths on relaunch. Validate against current monitors (window may now be off-screen).

---

## 4. Platform conventions (check the OS before deciding)

| Aspect | macOS | Windows 11 | Linux |
|---|---|---|---|
| Window controls | Top-left traffic lights (close/min/zoom) | Top-right min/max/close | Follow DE; usually top-right |
| Menu bar | **Global top menu bar** (required for real Mac apps: App, File, Edit, View, Window, Help) | In-window menu bar or hamburger; optional | In-window |
| Primary modifier | **Cmd (⌘)** | **Ctrl** | **Ctrl** |
| Settings shortcut | ⌘, | Ctrl+, (common) | Ctrl+, |
| Quit | ⌘Q | Alt+F4 / app menu | Ctrl+Q |
| System font | SF Pro (`-apple-system`) | Segoe UI Variable / Segoe UI | System UI / Cantarell / Inter fallback |
| Default body size | 13 px | 14 px | 13–14 px |
| Dialog button order | Primary at right; Cancel left of it | Primary at left of Cancel (Windows) — follow your component lib consistently | Follow DE |
| Close window vs quit | Closing last window often keeps app running | Closing last window quits (unless tray app) | Varies |
| Tray | Menu-bar extras (use sparingly) | Notification-area tray | AppIndicator |

**Rules:**
- Use the **system font stack** by default: `-apple-system, BlinkMacSystemFont, "Segoe UI Variable", "Segoe UI", system-ui, Roboto, "Helvetica Neue", Arial, sans-serif`. A bundled font (Inter is the safe choice) is allowed only if applied consistently and loaded locally (no network font fetch).
- Show shortcuts using platform glyphs: `⌘ ⇧ ⌥ ⌃` on Mac, `Ctrl+Shift+Alt` on Windows/Linux. Detect platform; never hard-code "Ctrl" in a Mac UI.
- Respect **system theme** (light/dark) and **accent colour** where feasible; offer "System / Light / Dark" in settings, default System.
- Respect **reduced motion**, **high contrast / forced colors**, **text scaling**.
- Frameless/custom title bars (Electron/Tauri): MUST define a draggable region, MUST keep native window controls (or faithful replicas) functional, MUST keep double-click-to-maximize, snap layouts (Win 11), and keep traffic lights inset correctly on macOS. A broken title bar is the #1 tell of an amateur desktop app.
- Native menus, file dialogs, notifications, and context menus SHOULD use the OS implementation when the framework allows.

---

## 5. Proven structural patterns (copy these, don't invent)

Pick ONE shell archetype per app. Mixed archetypes = confusion.

### 5.1 Sidebar + Content (the dominant modern pattern)
*Seen in: Slack, Notion, Linear, Finder, Spotify, Discord, Obsidian, Apple Notes, 1Password.*
- Left sidebar 220–280 px (resizable 180–400, collapsible), main content fills the rest.
- Sidebar holds navigation/organization; content holds the work.
- Sidebar sections: workspace/account switcher at top → primary nav → collections/favorites → footer (settings/help/user).
- Active item: filled background (accent-tinted or neutral-raised) + stronger text weight. Hover: subtle fill.

### 5.2 Three-pane / Master–Detail
*Seen in: Mail, Apple Notes, Outlook, Things, many email/RSS/note apps.*
- Sidebar (folders) | List (items) | Detail (selected item).
- List width 280–420 px. Selection in the list drives detail. Arrow keys move selection. Detail has an empty "Nothing selected" state.
- On narrow windows collapse to two panes, then one with a back control.

### 5.3 Editor / Workbench shell
*Seen in: VS Code, JetBrains, Figma, Photoshop, Blender, DAWs, Xcode.*
- Activity/tool rail (40–52 px) | side panel | central canvas/editor with tabs | optional right inspector (280–360 px) | bottom panel (terminal/console/timeline) | status bar (22–28 px).
- Everything docks, resizes, collapses; layout persists. Central canvas gets all spare space.
- Inspector shows properties of the current selection and updates live; never a modal.

### 5.4 Document-centric (single document windows)
*Seen in: Word, Pages, Sketch, Preview.*
- Title bar with document name + save state, toolbar/ribbon, canvas, optional sidebars, status bar (page/zoom/word count).
- Multi-document = tabs or multiple windows; pick one.

### 5.5 Dashboard / Data tool
*Seen in: Grafana, Postman, DB clients (TablePlus), Activity Monitor.*
- Toolbar with filters/time range → summary tiles (≤ 4–6) → main chart/table → detail drawer.
- Tables are the workhorse (see §9.10). Charts have titles, units, legends, tooltips, empty states.

### 5.6 Utility / Menu-bar / Tray app
- One small popover (320–420 px wide) with ≤ 1 primary job. Settings in a separate normal window. Don't turn a popover into a full app.

### 5.7 Wizard / Installer / Onboarding window
- Only for rare, linear, one-time flows. Fixed size, step indicator, Back/Next, final Done. Never use for routine work.

### 5.8 Global patterns that make apps feel "pro"
- **Command palette** (Ctrl/Cmd+K or Ctrl/Cmd+Shift+P): fuzzy search over commands, navigation, and objects. Show shortcut hints. Required for any app with > ~30 actions.
- **Global search** in sidebar/top bar with recent items and typed filters.
- **Contextual toolbars/inspectors** that change with selection.
- **Tabs** for open items (closable, reorderable, middle-click close, overflow handling, dirty dot).
- **Split views** and drag-to-rearrange where content is spatial.
- **Status bar** for ambient info (sync state, cursor position, zoom, connection) — never for primary actions.
- **Undo/redo** global and reliable, plus history where state is complex.
- **Autosave + sync state** indicator ("Saved", "Saving…", "Offline – changes queued").
- **Recent items / Quick open** on launch for file-based apps.

---

## 6. Layout system

### 6.1 Spacing scale (use ONLY these)
`2, 4, 8, 12, 16, 24, 32, 48, 64` px. Base unit 4; rhythm 8. No 5, 7, 9, 13, 15, 22 px values — ever. Define as tokens (`--space-1` … `--space-9`).

| Use | Value |
|---|---|
| Icon ↔ label gap | 4–8 |
| Inline control gap (toolbar buttons) | 4–8 |
| Label ↔ its field | 4–6 |
| Between form fields | 12–16 |
| Inside compact container (padding) | 8–12 |
| Inside standard card/panel (padding) | 16 |
| Between sections | 24–32 |
| Page/content outer padding | 16–24 (desktop panes), 32 for reading/settings pages |

**Proximity rule:** inter-group spacing ≥ 2× intra-group spacing.

### 6.2 Grid & alignment
- Align to a 4 px baseline grid; main layouts to an 8 px grid.
- Every text block's left edge aligns with something (icon edge, heading, container). No orphan offsets.
- Optical alignment for icons next to text (icon visual centre on text x-height centre).
- Left-align text. Centre only short headings/empty-state content. Never justify.
- Numbers in tables right-aligned with tabular figures; text left-aligned; headers match their column's alignment.

### 6.3 Content width
- Reading/forms/settings content: max-width **640–760 px**, left-aligned or centred within the pane.
- Data tables, canvases, lists: fill the pane.
- Never stretch forms/inputs full-width on wide windows. Line length 45–90 characters.

### 6.4 Resizing behaviour (MUST design explicitly)
- Fixed: toolbar height, rail widths, status bar.
- Flexible: main content (takes remaining space).
- User-resizable: sidebars/inspectors/bottom panels (drag handle 4–6 px hit area with visible 1 px line, `col-resize`/`row-resize` cursor, double-click to reset, min/max constraints, persistence).
- Breakpoints by **window width** (not device): ≥1200 full layout; 900–1199 collapse inspector to overlay; 800–899 collapse sidebar to icon rail; <800 not supported.
- Use flex/grid; avoid absolute positioning for layout. Every scroll region is explicit (`overflow: auto`) — the window itself MUST NOT scroll; panes scroll independently.
- Long text MUST truncate with ellipsis + full text in tooltip, or wrap — it MUST NOT overflow or push layout.

### 6.5 Z-order / layering
`base 0 → sticky headers 10 → dropdowns/popovers 100 → tooltips 200 → modals 300 → toasts 400`. Define as tokens. Only one modal layer at a time. Esc closes the topmost layer only.

### 6.6 Dimensions cheat sheet (desktop)
| Element | Size |
|---|---|
| Title bar | 32–40 px (mac up to 52 with toolbar integrated) |
| Toolbar | 40–48 px |
| Tab bar | 32–36 px |
| Status bar | 22–28 px |
| Activity rail | 40–52 px |
| Sidebar | 220–280 px (min 180, max 400) |
| Inspector | 280–360 px |
| List/table row | compact 28–32, default 32–36, comfortable 40–44 |
| Button | small 24–26, default 28–32, large 36 |
| Text input | 28–32 (default), 36 (large/search-hero) |
| Icon (UI) | 16 px default, 14 compact, 20 emphasis, 24 empty-state/feature |
| Icon button hit area | ≥ 24×24 (prefer 28×28) |
| Dialog width | small 360–420, medium 480–560, large 720–880 |
| Popover/menu | min 160, max 320 |
| Scrollbar (custom) | 8–12 px, auto-hide ok, never invisible-only |
| Border radius | 4 (inputs/small), 6 (buttons/cards), 8 (panels/dialogs), 12 (large cards); pick ONE scale and stick to it |

---

## 7. Typography

- **One typeface family** (system stack or Inter). A second family ONLY for monospace (code/IDs). Never 3+.
- **Type scale (px):** 11 (meta/badges) · 12 (secondary, captions, table meta) · **13 (default body — dense desktop)** or 14 (comfortable) · 16 (subheading) · 20 (section title) · 24–28 (page title; rare) · 32+ (empty-state hero / marketing only).
- Max **3 sizes + 2 weights per screen** in normal app chrome.
- **Weights:** 400 regular, 500 medium (labels/controls), 600 semibold (headings/emphasis). Avoid 700+ and thin (≤300) weights in UI.
- **Line height:** body 1.4–1.5; UI controls/single-line labels 1.2–1.3; headings 1.2–1.3. Always unitless.
- **Letter spacing:** default 0. Slight +0.02–0.05em for ALL-CAPS micro labels only. ALL-CAPS only for tiny section labels (11–12 px), never for sentences or buttons.
- **Case:** Sentence case for buttons, menu items, headings, and labels ("Save changes", not "SAVE CHANGES" or "Save Changes") unless the OS convention is Title Case for menu items (macOS menus use Title Case).
- **Numbers:** `font-variant-numeric: tabular-nums` for tables, counters, timers, prices.
- **Minimum text size:** 11 px (decorative/meta), 12 px for anything the user must read. Never < 11 px.
- **Text colours:** primary (high contrast), secondary (muted; ≥ 4.5:1 still), tertiary/placeholder (≥ 3:1 for placeholders is *not enough for content* — don't put essential info there), disabled (exempt from contrast but must look disabled and have an explanation available).
- Truncate: single-line labels → ellipsis (`text-overflow: ellipsis`) + tooltip. Multi-line → clamp 2–3 lines with "Show more" where appropriate. Middle-truncate file paths/filenames so extensions stay visible.
- Don't bold for emphasis AND colour AND size all together. Use one cue.
- Selection: UI chrome is `user-select: none`; content (text, logs, values) MUST be selectable and copyable.

---

## 8. Colour, theme, elevation

### 8.1 Strategy: neutral-first, one accent
- **60 / 30 / 10 rule:** ~60 % background neutrals, ~30 % surfaces/secondary neutrals, ~10 % accent + semantic.
- **One brand/accent colour.** Used for: primary button, active nav, selection, focus ring, links, key data highlight. Not for decoration.
- **Semantic colours** (only for meaning): success (green), warning (amber), danger (red), info (blue). Never use red/green for non-status decoration. Never convey status by colour alone — add icon/text.
- Greys carry the UI. Tint the greys very slightly toward the accent hue for cohesion.

### 8.2 Contrast (WCAG 2.2 AA minimum, MUST)
- Normal text ≥ **4.5:1**; large text (≥ 18.66 px bold / 24 px) ≥ **3:1**.
- UI components & meaningful graphics (borders of inputs, icons that convey info, focus rings) ≥ **3:1** against adjacent colours.
- Test **both** themes. Check hover/selected/disabled/inverted-on-accent states, not just the base state.

### 8.3 Light & dark themes
- Support both unless the product category is inherently one (creative/media tools often dark-first). Default to **System**.
- Dark mode is **not** inverted light mode: use dark greys (e.g., #121212–#1E1E1E range), not pure black (#000) for large surfaces; avoid pure white (#FFF) text — use ~#E6E6E6–#F2F2F2. Desaturate accent colours slightly in dark mode.
- Elevation in dark mode = **lighter surface** (not heavier shadow). Elevation in light mode = subtle shadow + 1 px border.
- All colours via CSS variables/tokens (`--bg`, `--surface`, `--surface-raised`, `--border`, `--text`, `--text-muted`, `--accent`, `--accent-text`, `--danger`, …). **Hard-coded hex values in components are forbidden.**

### 8.4 Surfaces & depth (3-level model)
1. **App background** (lowest, window chrome).
2. **Surface / panel** (sidebars, content panes).
3. **Raised** (cards, popovers, menus, dialogs) — gets border + shadow/lighter fill.
- Separate regions with **1 px hairline borders or tonal differences, not heavy lines or big shadows.** Pick one primary separation method per app.
- Shadows: soft, low-opacity, small offset (e.g., `0 1px 2px rgba(0,0,0,.08)` small; `0 8px 24px rgba(0,0,0,.16)` for popovers/dialogs). No coloured neon glows; no stacked heavy drop-shadows.
- Gradients/glass/blur: allowed sparingly (macOS vibrancy/Win Mica are *native* effects — use via framework). No decorative gradients on controls.

### 8.5 Colour don'ts
- No more than one accent + semantics visible at once on a normal screen.
- No coloured text on coloured backgrounds without checking contrast.
- No pure `#000`/`#fff` large fields with saturated accents (vibrating, tiring).
- No rainbow category colours without a legend and without ensuring distinguishability (colour-blind safe palettes; add shape/label).

---

## 9. Component specifications

For **every** interactive component implement the full state set in §10. Use an existing accessible primitive library (e.g., Radix/React Aria/Headless UI/Fluent/native controls) rather than hand-rolling menus, dialogs, comboboxes, tabs, and tooltips.

### 9.1 Buttons
- **Hierarchy:** Primary (filled accent) → Secondary (outlined/tonal) → Tertiary/Ghost (text/transparent) → Destructive (red; filled only in confirm dialogs, otherwise outlined/ghost-red).
- **Max one Primary per view/dialog.** Primary sits at the end of the action row (right), Cancel next to it.
- Label = verb or verb+noun ("Save", "Export CSV", "Delete 3 files"). Never "OK/Yes/No" for consequential actions; never "Submit", "Click here".
- Height 28–32 px, horizontal padding 12–16 px, radius from scale, label 13 px/500.
- Icon+label gap 6–8 px. Icon-only buttons MUST have `aria-label` + tooltip (with shortcut).
- Disabled button: reduced contrast, `not-allowed` cursor optional, **and** discoverable reason (tooltip/helper text) when non-obvious.
- Loading button: show spinner inline, keep width stable, disable re-click, label stays ("Saving…").
- Toolbar buttons: grouped, separated by dividers; toggle buttons show pressed state clearly.

### 9.2 Text inputs & forms
- Label above (or left-aligned in dense settings) the field — **never placeholder-as-label**. Placeholder = example/format hint only.
- Height 28–32; padding 8–10 horizontal; 1 px border (≥ 3:1 vs bg), radius 4–6; focus = 2 px accent ring + border change.
- Helper text below (12 px, muted). Error text below, in danger colour with icon, **specific and actionable**: "Port must be between 1 and 65535", not "Invalid input".
- Validate on blur (and on submit); clear error as soon as it's fixed. Don't show errors on a pristine untouched field. Don't block typing with aggressive live validation.
- Required fields: mark the *optional* ones if most are required (or use `*` consistently). Keep forms short; one column; related fields grouped with section headings.
- Use the right control: number → stepper/number input with units; date → date picker + typed entry; choice among ≤ 5 → radio/segmented; > 7 → select/combobox with search; boolean applied instantly → toggle; boolean submitted later → checkbox; continuous range → slider with value input; path → input + "Browse…" + drag-drop.
- Preserve input on error. Autofocus the first field in dialogs. Enter submits single-line forms; Esc cancels.
- Inputs show units/format as suffix/prefix ("MB", "px", "$"). Support paste, undo, select-all inside inputs.

### 9.3 Selects / Comboboxes / Menus
- Menus: item height 28–32, icon column aligned, shortcut right-aligned in muted text, separators between logical groups, submenus ≤ 2 levels, hover & keyboard-highlight same style, destructive items at bottom in danger colour.
- Type-ahead and arrow-key navigation; Esc closes; opens under trigger and flips near window edge.
- Comboboxes: search/filter, empty result state ("No matches"), clear button, creatable option when appropriate.

### 9.4 Checkboxes, radios, toggles, segmented controls
- Hit area includes the label (click the text toggles). 16 px box minimum visual, 24 px hit.
- **Toggle = immediate effect.** If it needs a Save, use a checkbox.
- Indeterminate state for parent checkboxes in trees/tables.
- Segmented control for 2–5 mutually exclusive view modes; labels short.

### 9.5 Tabs
- Two kinds: **content tabs** (switch view within a page) and **document tabs** (open items; closable). Don't mix.
- Active tab has clear indicator (underline/filled) ≥ 3:1; inactive muted; hover subtle.
- Overflow: scroll or "▾ more" menu — never shrink labels to unreadable or wrap to a second row unpredictably.
- Document tabs: close ✕ on hover/active, dirty dot, middle-click closes, Ctrl/Cmd+W closes, Ctrl/Cmd+Tab/Ctrl+PgUp/PgDn cycle, drag to reorder, restore on relaunch.

### 9.6 Sidebar / Tree navigation
- Item height 28–32, icon 16, indent 12–16 per level, chevron toggles at the left, expand/collapse persists.
- Keyboard: ↑/↓ move, →/← expand/collapse, Enter opens, F2 rename (where relevant), Delete removes with undo.
- Drag-reorder with drop indicator line; drag into folder highlights target.
- Badges/counters right-aligned, muted unless actionable (unread).
- Group headers: small caps-ish 11–12 px muted, collapsible.

### 9.7 Toolbar
- Left: context (back/forward, title/breadcrumb) → center/left: primary tools → right: search/secondary/overflow. 
- Group with dividers; max ~7 visible groups; overflow into a "»" menu as width shrinks.
- Icon-only toolbar buttons require tooltips within ~500 ms hover; keyboard shortcuts shown.

### 9.8 Dialogs / Modals
- Use ONLY for: required decisions, destructive confirmations, focused small tasks, OS-level flows (open/save). Prefer inline editing, popovers, panels, and toasts.
- Structure: title (what + object) → body (consequence, concise) → actions (right-aligned: [Cancel] [Primary]).
- Focus trapped; first focus on first input or the safest action (for destructive: **Cancel**). Esc closes (unless data-loss; then confirm). Click on backdrop closes only for non-critical.
- Width fixed by size class; height hugs content up to 80 % of window, internal scroll beyond. Never exceeds the window.
- **Destructive confirm:** title "Delete 3 files?" body states scope and reversibility ("This can't be undone." or "You can restore from Trash for 30 days."), button "Delete 3 files" (not "Yes"). Prefer **Undo toast** over confirm modal when the action is reversible.
- No stacked modals. No modal on app start (except essential auth/consent/crash recovery).

### 9.9 Toasts / Notifications / Banners / Inline messages
- **Inline** message next to the thing (best). **Toast** for transient confirmation (3–5 s, bottom-right or bottom-centre, stackable ≤ 3, pausable on hover, dismissible, includes Undo when reversible). **Banner** for persistent app-level state (offline, update ready, license). **Modal** only if blocking.
- Errors never auto-dismiss without the user being able to read/copy them. Provide "Copy details" / "View log" for technical errors.
- Don't toast on every routine action (saved succeeds silently via status indicator).
- System notifications: only for background events the user cares about, off-window; respect Focus/DND; deep-link back.

### 9.10 Tables / Lists / Data grids
- Row height from density scale; zebra OR hairline dividers (not both heavy). Header sticky, sortable (indicator ▲▼), resizable & reorderable columns where useful, column visibility menu for wide data.
- Selection: click selects, Ctrl/Cmd toggles, Shift ranges, Ctrl/Cmd+A selects all, arrow keys move, Space toggles checkbox, Enter opens. Selected row = accent-tinted background with visible focus ring distinct from selection.
- Hover row reveals row actions (right-aligned, ≤ 3 icons + "⋯"); actions MUST also be reachable via right-click and keyboard.
- Numeric right-aligned, tabular; dates consistent format with relative + absolute in tooltip; status as badge with icon+text.
- Virtualize > ~200 rows. Preserve scroll & selection across refresh/sort.
- Empty state, loading skeleton rows, error state with retry, "No results for 'x'" with clear-filter action.
- Bulk-action bar appears on multi-select showing count and actions.
- Inline editing: double-click / Enter / F2 enters edit, Enter commits, Esc cancels, Tab moves.

### 9.11 Search & filter
- Search box top of the list/pane or global; Ctrl/Cmd+F (in-view) and Ctrl/Cmd+K / Ctrl/Cmd+P (global). Debounce 150–250 ms, highlight matches, show result count, ↑/↓ + Enter to navigate, Esc clears/closes, keep focus.
- Filters as removable chips/tokens + a "Clear all"; show active filter count when collapsed.
- Recent searches and suggestions before typing; "No results" with suggestions.

### 9.12 Context menus
- Right-click (and Shift+F10 / Menu key) on every selectable object: items identical to the main menu's relevant subset, ordered: primary action → clipboard → organize → share → destructive last.
- Position at cursor, flip at edges. Keyboard navigable. Disabled (not hidden) when temporarily unavailable, hidden when never applicable.

### 9.13 Tooltips
- Delay ~400–600 ms; hide on press/leave/Esc; 12 px; max ~240 px wide; text ≤ ~8 words + shortcut. Never put essential info only in a tooltip. Not on touch-only. Don't tooltip things already labelled.

### 9.14 Progress & loading
- **< 100 ms:** no indicator. **100 ms–1 s:** subtle (button spinner / optimistic update). **1–10 s:** spinner or skeleton in place. **> 10 s or unknown size:** determinate progress bar with %, what's happening, elapsed/ETA when reliable, and a **Cancel** where possible.
- Prefer **skeletons** matching final layout for content areas; avoid full-pane spinners that blank the UI. Delay showing a spinner ~200–300 ms to avoid flash.
- Never block the whole app; keep UI interactive during background work. Show background-task status in status bar / activity list.
- Optimistic UI for fast, rarely-failing actions; reconcile and show error + revert on failure.

### 9.15 Empty states
Every list/canvas/panel has one: **icon/illustration (24–48 px, muted) → one-line explanation → primary action (+ optional secondary/help link)**. e.g., "No projects yet — Create project". Distinguish *first-use empty*, *no-results (filtered)*, *cleared/done*, and *error/permission*.

### 9.16 Error states
- Say **what happened, why (if known), what to do next**, with a retry/fix action. No raw stack traces to end users (offer "Copy details"). No blame. No "Something went wrong" alone.
- Errors localized to scope: a failed panel shows the error in that panel; the rest of the app keeps working.
- Network/offline: show persistent offline banner, queue work, auto-retry with backoff, show "Last synced …".
- Crashes: recover session/drafts on relaunch; offer to send report (opt-in).

### 9.17 Settings / Preferences
- Separate Settings window or in-app page opened by Ctrl/Cmd+, ; categories in left list (General, Appearance, Editor, Shortcuts, Account, Advanced) or searchable single page with sections.
- Apply instantly where possible (no giant Save); when apply is required, show Apply/Cancel + unsaved indicator.
- Each setting: label, control, one-line description, reset-to-default. Search across settings. Sensible defaults; Advanced collapsed.
- Settings content max-width ~640–720 px, grouped in cards/sections.

### 9.18 Onboarding / first run
- Get to value in ≤ 3 steps. Skippable. No marketing carousel. Prefer **learn-by-doing** (sample data, interactive checklist, empty-state CTAs, contextual hints dismissible and not repeated) over modal tours.
- Ask for permissions (notifications, files, camera) **at the moment of need**, with a reason, never all at launch.
- Never block the app behind sign-up if it can work locally.

### 9.19 Drag & drop
- Show draggable affordance (grip/cursor `grab`), drag ghost, valid drop targets highlighted, invalid dimmed/`not-allowed`, drop indicator line/zone, cancel with Esc, auto-scroll near edges. Always provide a non-drag alternative (menu "Move to…").
- Support dropping files onto the window/relevant zone with a full-pane drop overlay stating what will happen.

### 9.20 Icons
- One icon set, one style (outline OR filled; stroke width consistent, 1.5 px at 16 px). Examples of quality sets: Lucide, Phosphor, Fluent System Icons, SF Symbols, Material Symbols (outlined). Never mix.
- Icons support labels, they don't replace them, except universally understood ones (close, search, settings, add, more, copy, trash, refresh) — and even then give a tooltip.
- Emoji MUST NOT be used as UI icons. Never use random decorative icons next to every list item.
- Colour: inherit text colour; accent only for active/selected; semantic only for status. 16 px default, aligned to pixel grid (crisp at 100 % and 200 %).

### 9.21 Status & sync indicators
- Save state: "Saved ✓ / Saving… / Unsaved changes / Offline". Place in title bar or status bar, subtle, consistent.
- Connection, background tasks, errors count, branch/workspace in status bar (clickable to open detail).

### 9.22 Badges, chips, tags
- Badge = status/count (small, 11–12 px, pill or rounded-4). Chip = filter/token (removable ✕). Tag = user label (colour optional). Don't use them as buttons unless they look and behave like buttons.

### 9.23 Charts (when present)
- Title + units + legend (direct labels preferred), axes start at zero for bars, tooltips on hover with exact values, consistent palette (colour-blind safe, ≤ 6 series), no 3-D, no chart junk, empty/loading/error states, responsive to pane size, keyboard-accessible data access (table view toggle).

---

## 10. Interaction states (MUST implement for every interactive element)

| State | Requirement |
|---|---|
| **Default** | Clearly looks interactive (affordance). |
| **Hover** | Visible change within 1 frame (bg tint/border/cursor). Only on pointer devices. |
| **Pressed / active** | Distinct (darker/inset); feedback < 100 ms. |
| **Focus (keyboard)** | **Visible 2 px focus ring**, ≥ 3:1 contrast, offset 1–2 px, never `outline: none` without replacement. `:focus-visible` for keyboard only. |
| **Selected** | Clear persistent indicator (not only colour); different from hover and focus. |
| **Disabled** | Lowered contrast, no hover/press, `aria-disabled`, reason available. Don't hide—unless never applicable. |
| **Loading** | Spinner/skeleton, no double submit, preserve layout. |
| **Error** | Colour + icon + message, tied to the field via `aria-describedby`. |
| **Success** | Brief confirmation (check icon/toast/status) — not a modal. |
| **Empty** | Designed (see §9.15). |
| **Read-only** | Looks different from disabled (readable, selectable, no input affordance). |
| **Dragging / Drop target** | See §9.19. |

Cursor rules: pointer on clickable non-text items, text I-beam on text inputs, `grab/grabbing` for draggable, `col-resize`/`row-resize` on splitters, `not-allowed` on disabled-with-reason, `default` on everything else (don't make entire rows "pointer" if they aren't navigations).

---

## 11. Keyboard, focus & accessibility (non-negotiable)

- **Everything operable by keyboard.** Logical Tab order = visual order. No keyboard traps (except modals, which trap *and* return focus to the trigger on close).
- **Shortcuts:** use OS-standard ones (Save, Open, New, Close, Find, Copy/Paste/Undo/Redo/Select All, Quit, Preferences, Print). App-specific shortcuts: single modifier+letter for frequent, avoid collisions with OS/browser, **display them** in menus/tooltips, and provide a **shortcut reference** (Ctrl/Cmd+/ or ? ). Allow remapping in apps with many shortcuts.
- **Focus management:** after opening a dialog focus moves inside; after closing returns to trigger; after deleting an item focus moves to the next/prev item; after navigation focus goes to the new view's heading/first control; never lose focus to `<body>`.
- **Roving tabindex** inside composite widgets (toolbars, menus, tabs, trees, grids): Tab enters/leaves, arrows move within.
- **Screen readers:** semantic elements first (`button`, `a`, `input`, `table`, `nav`, `main`), ARIA only to fill gaps. Every control has an accessible name. Landmarks for regions. Live regions (`aria-live="polite"`) for toasts/async status.
- **Target size:** ≥ 24×24 CSS px (WCAG 2.2) — prefer 28+; spacing between adjacent targets ≥ 4 px.
- **Don't rely on colour alone**, **don't rely on hover alone**, **don't rely on drag alone**, **don't rely on sound alone**.
- **Respect user preferences:** `prefers-color-scheme`, `prefers-reduced-motion`, `prefers-contrast`/`forced-colors`, OS text scale / zoom (UI must survive 200 % text size without clipping).
- **Text must be resizable and selectable where content**; avoid fixed heights on text containers.
- **Localization-readiness:** no string concatenation for sentences; allow 30–40 % text expansion; support RTL by using logical CSS properties (`margin-inline-start`) where feasible; format dates/numbers via locale APIs.

---

## 12. Motion

Purpose of motion: **explain change** (where did that come from/go), **give feedback**, **preserve continuity**. Never decorate.

| Type | Duration | Easing |
|---|---|---|
| Hover/press micro-feedback | 80–120 ms | ease-out |
| Menus, tooltips, popovers appear | 120–180 ms | ease-out (disappear faster: 80–120) |
| Panel slide / collapse / expand | 180–260 ms | ease-in-out / cubic-bezier(.2,0,0,1) |
| Dialog open | 160–220 ms (fade + 4–8 px scale/translate) | ease-out |
| Page/view transition | ≤ 250 ms (cross-fade/slide short distance) | ease-in-out |
| Skeleton shimmer | 1.2–1.6 s loop, subtle | linear |

- **Never > 300–400 ms** for UI transitions. Desktop users repeat actions hundreds of times; slow animation is friction.
- Animate **transform and opacity** (GPU-friendly); avoid animating layout properties (`width/height/top/left`) on large trees. Never cause layout jank (> 16 ms frames).
- **Respect `prefers-reduced-motion`**: replace motion with instant or opacity-only change.
- No bouncing, spinning logos, parallax, looping attention-seekers, auto-playing animations that compete with work.
- Exit faster than enter. Stagger lists ≤ 30 ms per item and cap total at ~200 ms, or don't stagger.

---

## 13. Feedback, performance, and reliability

- **Startup:** window visible < 1 s (show shell/skeleton, hydrate data after); restore last state; no splash longer than needed; no blocking network calls on launch.
- **Responsiveness:** input latency < 100 ms; scrolling 60 fps; heavy work in workers/background threads/processes; never freeze the UI thread; show progress for anything > ~1 s.
- **Large data:** virtualize lists/tables/trees; paginate/stream; debounce search; cap rendered DOM nodes.
- **Resilience:** autosave drafts every few seconds; recover after crash/power loss; atomic writes; file-change detection with conflict resolution UI (Keep mine / Keep theirs / Compare).
- **Undo:** multi-level; every destructive or bulk action undoable for at least the session; show "Undo" in toast for ~8–10 s for reversible deletes.
- **Offline-first mindset** for local apps: work without network; clearly label which features need connectivity.
- **Memory/CPU:** idle CPU ≈ 0; pause timers/animations when window is hidden; avoid polling; release resources for closed documents.
- **Window management:** remember positions; support multiple monitors; handle monitor disconnect; respect OS fullscreen & snap; single-instance lock with focus-existing-window on re-launch (unless multi-window design).

---

## 14. Microcopy & content design

- **Tone:** clear, calm, concise, human. No exclamation-mark enthusiasm, no jokes in error states, no blame ("You entered an invalid…").
- **Buttons/menu items:** start with a verb; be specific; match the dialog title ("Delete project?" → "Delete project").
- **Titles** state the thing; **body** states the consequence; **actions** state the outcome.
- **Errors:** [What happened] + [why, if known] + [what to do]. Example: "Couldn't save 'Report.docx'. The disk is full. Free up space or save to another location."
- **Empty states:** value + action, not "No data".
- **Confirmations:** include counts and names ("Delete 14 items from 'Design'?").
- **Placeholders:** examples ("name@company.com"), not instructions duplicating labels.
- **Truncation-safe:** assume any string can be 40 % longer.
- **Consistent terminology:** one name per concept (don't alternate Project/Workspace/Space). Keep a glossary in the design brief.
- **No lorem ipsum, no "Click here", no "Please", no ALL-CAPS shouting, no jargon** unless the audience is expert and it's their jargon.
- **Numbers & dates:** locale-aware; relative time for recent ("5 min ago") with absolute in tooltip; units always.

---

## 15. Visual polish rules (what makes it look "professional")

1. **Alignment is everything.** Pixel-snap borders to 1 px at all scales; no half-pixel blur.
2. **Consistent radii, border widths, shadows, paddings** — from tokens only.
3. **Whitespace is structure.** Add space before adding borders/boxes.
4. **Fewer, calmer colours.** Muted neutrals + one accent. Saturation low except for the accent and status.
5. **Hairline dividers** (1 px, low contrast), not thick rules.
6. **Visual weight budget:** at most 1 heavy element per region (primary button, selected item, key number).
7. **Icon & text optical balance:** same cap-height alignment; consistent stroke.
8. **Density tuned, not cramped:** compact ≠ no padding. Minimum 8 px around clickable clusters; 4 px between adjacent small controls.
9. **No orphan styles:** if a style appears once, it's a bug or needs to become a token/component.
10. **Details checklist:** consistent focus rings, scrollbar styling per theme, selection colour, caret colour, text rendering (`-webkit-font-smoothing: antialiased` on mac; avoid blurry transforms), correct `color-scheme`, no flash of unstyled/white content on dark-mode launch.

---

## 16. State architecture for UI (so screens don't lie)

- Model UI state explicitly: `idle | loading | success | empty | error | partial | stale | offline` — render each; don't infer from nullable data.
- Never show stale data as fresh: show "Last updated", refresh affordance, subtle stale indicator.
- Keep **selection, scroll position, expanded nodes, filters, sort, column widths, panel sizes, open tabs** in persistent state; restore them.
- Separate **ephemeral UI state** (hover, popover open) from **durable app state** (documents, settings).
- Treat inputs as drafts: unsaved edits survive navigation; warn only if truly unrecoverable.
- Async: handle race conditions (cancel/ignore stale responses), double clicks, retries, timeouts, and partial failure (batch: "12 succeeded, 2 failed — Retry failed").

---

## 17. Component & code architecture rules (so UI stays consistent)

1. **Design tokens first:** colours, spacing, radii, typography, shadows, z-index, motion — one file (CSS variables / theme object). Components consume tokens only.
2. **Build a small component library before screens:** Button, IconButton, Input, Select, Checkbox, Radio, Toggle, Tabs, Menu, ContextMenu, Tooltip, Dialog, Toast, Table/List, Tree, Panel/Splitter, Toolbar, Badge, EmptyState, Skeleton, Spinner, Form field wrapper. Screens compose these; they do not restyle them.
3. **No one-off CSS** inside screens except layout. No inline magic numbers. No `!important` wars.
4. **Use accessible primitives** (Radix UI, React Aria, Ark, Headless UI, Fluent UI, native elements). Don't re-implement focus traps, comboboxes, or menus by hand.
5. **Layout via flex/grid** with explicit min/max sizes and `min-width: 0` on flex children that contain truncating text. Explicit scroll containers. `height: 100vh` shell with `overflow: hidden` and panes scrolling.
6. **Handle DPI & scaling:** use rem/px tokens consistently; SVG icons; avoid raster UI assets without @2x/@3x.
7. **Theme switching** by `data-theme` attribute / `color-scheme`, no re-mount flicker; set theme before first paint.
8. **Window chrome contract (Electron/Tauri):** explicit `-webkit-app-region: drag` on title area and `no-drag` on interactive children inside it; safe-area inset for macOS traffic lights; min window size set; prevent text selection in chrome; disable default browser behaviours that break desktop feel (pull-to-refresh/overscroll, drag-navigating to dropped files, default context menu where custom exists, zoom keys unless intended, text-selection on buttons).
9. **IPC/native boundaries:** UI never blocks on synchronous IPC; show state while awaiting native results.
10. **Testing UI:** snapshot/visual tests per theme/size; keyboard-only run-through; axe/Lighthouse-style a11y checks; test with long text, empty data, 10 000 rows, errors, offline.

---

## 18. Information architecture & navigation

- **Max 2 levels of persistent navigation** (e.g., sidebar section → item; or top tabs → sidebar). Deeper = breadcrumbs / search / command palette.
- Always show **where am I** (selected nav, title, breadcrumb) and **how do I go back** (Back/Esc/breadcrumb/Alt+←).
- Name things by user goals/objects ("Projects", "Invoices"), not by system internals.
- Frequently used → always visible. Occasionally used → menus/overflow. Rarely used → settings/advanced.
- Provide **multiple paths** to core actions (button, menu bar, context menu, shortcut, command palette) — expert and novice both served.
- **Object-first, then action:** select an object → actions appear (toolbar/context/inspector). Avoid verb-first wizards for routine work.
- Persistent **primary creation action** (New X) in a consistent place (top of sidebar or toolbar).

---

## 19. Anti-pattern catalogue — what produces "fucked up" UIs (never do these)

**Layout & structure**
1. Mobile layout stretched across a wide window; or a tiny fixed-width app floating mid-screen.
2. Window-level scrolling, double scrollbars, content cut off, horizontal scroll on the whole app.
3. Layout breaks at 800 px / 125 % scaling / long strings / 10 000 rows / zero rows.
4. Mixed spacing values (7 px, 13 px, 22 px), misaligned edges, inconsistent paddings between similar panels.
5. Panels that can't be resized/collapsed on a workbench-style app; panels that reset on relaunch.
6. Fixed heights on text containers; absolute-positioned layouts.
7. Cards inside cards inside cards; borders on every element; boxes around everything.

**Visual**
8. More than one accent colour or rainbow UI; random gradients; neon glows; glassmorphism everywhere; heavy drop shadows.
9. Low-contrast grey-on-grey text; placeholder-as-label; text under 11–12 px.
10. Pure black + pure white + saturated colour combos; dark mode that is just inverted light mode.
11. Mixed icon styles/sizes; emoji as icons; icons with no meaning; icons next to every single label.
12. Inconsistent radii and button styles across screens; three kinds of "primary".
13. Decorative animations, bouncing, parallax, long transitions (> 400 ms).
14. Custom fonts that fail to load → layout shift; 3+ typefaces; faux-bold; ALL-CAPS everywhere.

**Interaction**
15. Multiple primary buttons; ambiguous button labels (OK/Yes/Submit); Cancel and destructive buttons adjacent and identical in style.
16. Hover-only actions with no keyboard path; clickable things that don't look clickable (and vice versa).
17. Invisible or removed focus rings; broken tab order; keyboard traps; no Esc to close.
18. Modals for everything; modal on launch; modal stacking; modals larger than the window.
19. No feedback after click; no loading state; frozen UI during work; spinner with no context for long tasks.
20. Destructive actions without confirm *or* undo; silent data loss on close; no autosave; losing form input on error.
21. Double-submit possible; race conditions show stale results; success shown before it's real.
22. Disabled controls with no explanation; hidden features with no discoverability; settings buried 4 levels deep.
23. Toast spam; errors in auto-dismissing toasts; alert()-style native popups for routine info.
24. Custom scrollbars/selects/menus that break keyboard/screen-reader/OS behaviour.
25. Drag-only interactions; tiny drag handles; no drop indicators.

**Content**
26. "Something went wrong." "An error occurred." Raw stack traces. Lorem ipsum. "Click here".
27. Inconsistent terminology; long paragraphs in UI; jokes in error messages; marketing copy in tools.
28. Empty screens with no guidance; "No data" with no action.

**Desktop-specific**
29. Ignoring OS conventions: wrong modifier keys, no menu bar on macOS, missing system tray behaviour expectations, wrong window-control position, non-native dialogs.
30. Broken custom title bar: can't drag, can't double-click maximize, controls overlap content, traffic lights misaligned, no snap support.
31. App ignores system dark mode, high-contrast mode, reduced motion, text scaling.
32. Window opens off-screen / tiny / not remembering state; can be resized below usable size.
33. Browser behaviours leaking in: text selection on chrome, drag-navigation on dropped files, default context menu, rubber-band overscroll, zoom shortcuts changing layout, visible "web" scrollbars on mac.
34. Blocking the main thread; startup > 3 s with blank window; flash of white in dark mode at launch.
35. Requesting all permissions at launch; forced sign-in/onboarding before any value; tour carousels.
36. Notifications for non-events; tray icon that can't be quit; app that steals focus.
37. Updates that interrupt work with modal prompts or force restart without saving state.

---

## 20. Pre-flight: the mandatory workflow for agents

**Step 1 — Write the Design Brief (≤ 1 page) BEFORE any code.** Copy this template into the task notes or a `DESIGN_BRIEF.md`:

```
APP: <name, one-line purpose>
USERS: <who, expertise (novice/pro), frequency (daily power use vs occasional)>
CORE JOBS (top 3): 1) … 2) … 3) …
PLATFORMS: <macOS / Windows / Linux>   FRAMEWORK: <Electron / Tauri / native / …>
SHELL ARCHETYPE (§5): <sidebar+content | master-detail | workbench | document | dashboard | utility>
PRIMARY ACTION per main view: <…>
DENSITY: <compact | default | comfortable> (default for productivity = compact/default)
THEME: <system light+dark | dark-first | …>  ACCENT: <one colour>
KEY OBJECTS & TERMS (glossary): <…>
KEY STATES TO DESIGN: empty, loading, error, offline, long-text, huge-data, first-run
SHORTCUTS (top 10): <…>
REFERENCE APPS (copy conventions from): <2–3 from §5>
```

**Step 2 — Define tokens** (§6, §7, §8, §12; starter in Appendix A). Verify contrast of every text/background pair in both themes.

**Step 3 — Build the shell:** window config (min size, state restore), title bar/chrome, layout regions with resize/collapse, scroll containers. Test resize 800 → 3840 before adding content.

**Step 4 — Build primitives** (§17.2) with all states (§10). Keyboard + a11y tested at this level, once.

**Step 5 — Build screens by composing primitives.** Real content, not lorem. Start with the most frequent job. For each screen design: default, empty, loading, error, long-content, many-items.

**Step 6 — Add expert layer:** shortcuts, command palette, context menus, multi-select/bulk actions, persistence of layout/state.

**Step 7 — Polish pass:** alignment, spacing audit against the scale, icon consistency, copy review, motion review, dark-mode review, scaling review.

**Step 8 — Verify (§21).** Fix every ❌ before reporting completion. Report honestly what was and wasn't verified.

**When unsure:** (a) pick the pattern used by VS Code/Slack/Linear/Finder/Figma for that situation; (b) prefer the simpler option; (c) prefer reversible; (d) ask the user only for decisions that change product behaviour, not for visual taste.

---

## 21. Review checklist (run before saying "done")

Mark each ✅/❌/N-A. Any ❌ in **A, B, C** blocks the release.

**A. Safety & correctness**
- [ ] No user data can be lost silently (autosave / confirm / undo).
- [ ] Destructive actions: scoped, named, reversible or confirmed with specific button text.
- [ ] No double-submit, no race-condition stale results; errors surfaced, not swallowed.
- [ ] App recovers sanely from crash/offline/permission denial.

**B. Accessibility & input**
- [ ] 100 % keyboard operable; visible focus ring everywhere; logical tab order; Esc closes top layer.
- [ ] Contrast: text ≥ 4.5:1, UI ≥ 3:1 in **both** themes and in hover/selected/disabled states.
- [ ] All icon buttons have accessible names + tooltips; status not colour-only.
- [ ] Targets ≥ 24 px (prefer 28+); reduced-motion respected; usable at 200 % text scale.

**C. Layout & resilience**
- [ ] Verified at **800×600, 1280×800, 1920×1080, 2560×1440**, and OS scale 100/150/200 %.
- [ ] No window-level scroll; panes scroll independently; nothing clipped or overlapping.
- [ ] Tested with: empty data, 1 item, 10 000 items, very long strings, unusual characters/RTL, slow network, error responses.
- [ ] Panels resize/collapse with min/max; layout & window state persisted and restored (off-screen safe).

**D. Visual consistency**
- [ ] Only token values used: spacing scale, type scale, radii, shadows, colours (grep for hard-coded hex/px outliers).
- [ ] One accent colour; one primary button per view; hierarchy readable at a glance (squint test).
- [ ] One icon set/style; consistent alignment; no emoji icons; no decorative clutter.
- [ ] Dark and light themes both polished (no pure black/white glare, no unreadable states, no launch flash).

**E. Desktop nativeness**
- [ ] Platform shortcuts/modifiers correct; native menu/title bar/window controls behave properly (drag, double-click, snap).
- [ ] Follows system theme/accent/reduced-motion/high-contrast; native or faithful file dialogs/notifications.
- [ ] Context menus on objects; drag/drop with indicators; no browser-isms leaking (selection on chrome, default context menu, overscroll, zoom).

**F. Feedback & performance**
- [ ] Feedback < 100 ms; spinners/skeletons for > 300 ms; progress + cancel for long tasks; UI never frozen.
- [ ] Lists/tables virtualized; idle CPU ≈ 0; startup shows UI < 1 s.

**G. Content**
- [ ] Buttons are specific verbs; errors say what/why/next; empty states have actions; terminology consistent; no placeholder text.

**H. Evidence**
- [ ] Screenshots captured at the sizes above, both themes, including empty + error + loading states, and **actually looked at** (not assumed).
- [ ] Keyboard-only walkthrough of the primary job completed.

---

## Appendix A — Starter design tokens (adapt, don't improvise from scratch)

```css
:root {
  color-scheme: light dark;

  /* Spacing (4px base) */
  --space-1: 2px;  --space-2: 4px;  --space-3: 8px;  --space-4: 12px;
  --space-5: 16px; --space-6: 24px; --space-7: 32px; --space-8: 48px; --space-9: 64px;

  /* Type */
  --font-sans: -apple-system, BlinkMacSystemFont, "Segoe UI Variable", "Segoe UI", system-ui, Roboto, "Helvetica Neue", Arial, sans-serif;
  --font-mono: ui-monospace, "SF Mono", "Cascadia Code", Menlo, Consolas, monospace;
  --text-xs: 11px; --text-sm: 12px; --text-md: 13px; --text-lg: 16px; --text-xl: 20px; --text-2xl: 28px;
  --weight-regular: 400; --weight-medium: 500; --weight-semibold: 600;
  --leading-tight: 1.25; --leading-normal: 1.45;

  /* Radii */
  --radius-sm: 4px; --radius-md: 6px; --radius-lg: 8px; --radius-xl: 12px; --radius-pill: 999px;

  /* Sizes */
  --control-h-sm: 24px; --control-h-md: 28px; --control-h-lg: 32px;
  --row-h-compact: 28px; --row-h-default: 32px; --row-h-comfortable: 40px;
  --toolbar-h: 44px; --statusbar-h: 24px; --sidebar-w: 248px; --inspector-w: 320px;
  --icon-sm: 14px; --icon-md: 16px; --icon-lg: 20px;

  /* Motion */
  --dur-fast: 100ms; --dur-base: 160ms; --dur-slow: 240ms;
  --ease-out: cubic-bezier(.2, 0, 0, 1); --ease-in-out: cubic-bezier(.4, 0, .2, 1);

  /* Z-index */
  --z-sticky: 10; --z-popover: 100; --z-tooltip: 200; --z-modal: 300; --z-toast: 400;

  /* Light theme (neutral-first, ONE accent) */
  --bg: #f6f6f7;            /* app chrome */
  --surface: #ffffff;       /* panes */
  --surface-raised: #ffffff;/* popovers, dialogs (+ border/shadow) */
  --surface-hover: #f0f0f2;
  --surface-selected: #e6eefc;
  --border: #e3e3e6;
  --border-strong: #c9c9ce;   /* input borders: keep >= 3:1 vs surface */
  --text: #1c1c1f;
  --text-muted: #5b5b63;      /* >= 4.5:1 on surface */
  --text-disabled: #9a9aa2;
  --accent: #2f6fed;
  --accent-hover: #2560d6;
  --accent-text: #ffffff;
  --focus-ring: #2f6fed;
  --success: #1a7f4b; --warning: #a15c00; --danger: #c62828; --info: #1f5fbf;

  --shadow-sm: 0 1px 2px rgba(0,0,0,.08);
  --shadow-lg: 0 8px 24px rgba(0,0,0,.16);
}

:root[data-theme="dark"] {
  --bg: #17171a;
  --surface: #1e1e22;
  --surface-raised: #26262b;   /* elevation = lighter, not darker */
  --surface-hover: #2b2b31;
  --surface-selected: #26334f;
  --border: #303036;
  --border-strong: #4a4a52;
  --text: #ececf0;
  --text-muted: #a4a4ae;
  --text-disabled: #6b6b74;
  --accent: #6b9bff;           /* desaturated/lighter for dark */
  --accent-hover: #86adff;
  --accent-text: #0e1626;
  --focus-ring: #86adff;
  --success: #4cc38a; --warning: #e0a030; --danger: #ff6b6b; --info: #7aa7ff;
  --shadow-sm: 0 1px 2px rgba(0,0,0,.4);
  --shadow-lg: 0 8px 24px rgba(0,0,0,.5);
}

@media (prefers-color-scheme: dark) {
  :root:not([data-theme="light"]) { /* mirror the dark values above or set data-theme via JS before first paint */ }
}

@media (prefers-reduced-motion: reduce) {
  * { animation-duration: 0.01ms !important; transition-duration: 0.01ms !important; }
}

/* Desktop-feel baseline */
html, body { height: 100%; margin: 0; overflow: hidden; background: var(--bg); color: var(--text);
  font: var(--weight-regular) var(--text-md)/var(--leading-normal) var(--font-sans); -webkit-font-smoothing: antialiased; }
button, [role="tab"], [role="menuitem"], nav, header { user-select: none; }
:focus-visible { outline: 2px solid var(--focus-ring); outline-offset: 2px; }
.truncate { overflow: hidden; text-overflow: ellipsis; white-space: nowrap; min-width: 0; }
.tabular { font-variant-numeric: tabular-nums; }
```

*(Starter colours are neutral placeholders: replace `--accent` with the product's single brand colour and re-verify contrast.)*

---

## Appendix B — Quick decision tables

**Which container for which job?**

| Situation | Use |
|---|---|
| Edit one property of selected object | Inspector panel / inline edit |
| Short, optional info about a thing | Tooltip / popover |
| Confirm reversible action | Do it + Undo toast |
| Confirm irreversible/destructive action | Modal confirm with specific button |
| Small focused task needing input (rename, create) | Small dialog or inline popover |
| Complex multi-field creation | Side panel / dedicated view (not multi-step modal) |
| Persistent app-level condition (offline, update) | Banner |
| Result of a background task | Toast + entry in activity list |
| Rare, linear, one-time setup | Wizard |

**Which control for which data?**

| Data | Control |
|---|---|
| On/off applied immediately | Toggle |
| Option(s) submitted later | Checkbox / radio |
| 2–5 exclusive modes | Segmented control / radio |
| 6–7 options | Select |
| Many options, searchable | Combobox |
| Continuous range | Slider + numeric input |
| Number with units | Numeric input / stepper + unit label |
| File / folder | Path input + Browse… + drop zone |
| Date / time | Picker + typed entry |
| Colour | Swatch popover with hex/HSL input and eyedropper |
| Long text | Textarea, autosize with max height |
| Many items, comparing | Table |
| Items with rich content, browsing | List / grid with thumbnails |
| Hierarchical | Tree |

**Which density?**

| App type | Default density |
|---|---|
| Developer / data / pro creative tools | Compact (row 28–32) |
| Productivity / communication | Default (row 32–36) |
| Consumer / media / occasional-use | Comfortable (row 40–44) |
Offer a density setting for table/list-heavy apps.

---

## Appendix C — Reference patterns by successful app (what to borrow)

| App | Borrow this | Psychology behind it |
|---|---|---|
| **VS Code** | Activity rail + side panel + tabs + bottom panel + status bar; command palette; settings search; everything keyboard-driven | Novice→expert continuum, recognition over recall, habit formation, flow state |
| **Slack / Discord** | Persistent sidebar with unread badges; quick switcher (Ctrl/Cmd+K); threads in side panel (no modal) | Chunking, Zeigarnik (unread), Fitts (edge nav), flow (non-modal) |
| **Linear** | Extreme speed, keyboard-first, minimal chrome, single accent, optimistic UI, command menu | Doherty threshold, Von Restorff, aesthetic–usability |
| **Notion / Obsidian** | Flexible sidebar tree, slash/command insertion, blocks, quick find | Progressive disclosure, recognition, affordance through hover handles |
| **Figma / design tools** | Canvas-dominant, contextual right inspector, left layers tree, tool shortcuts (single keys), zoom/pan conventions | Direct manipulation, mapping, selection-driven contextual UI |
| **Finder / Explorer** | Sidebar + list/grid/column views, type-ahead, Quick Look (Space), drag-drop, context menus | Jakob's law, multiple views for one data set, direct manipulation |
| **Mail / Outlook** | Three-pane master-detail, arrow-key triage, swipe/hover quick actions, search tokens | Efficient scanning (F-pattern), bulk operations, Fitts |
| **Spotify / music apps** | Persistent now-playing bar, sidebar library, hover-reveal controls, queue panel | Persistent context, peak–end, low-friction primary action |
| **Photoshop / pro suites** | Dockable panels, workspaces, tool options bar that changes with tool | Contextual UI, expert efficiency, user-controlled layout |
| **1Password / utilities** | Search-first, minimal choices, safe defaults, clear copy feedback ("Copied") | Hick's law, trust, immediate feedback |
| **System Settings / Preferences** | Searchable settings, grouped sections, instant apply, descriptions | Recognition, chunking, reduced anxiety (instant reversible) |
| **TablePlus / Postman / Grafana** | Dense tables, tabbed queries, split panes, status chips, saved layouts | Pro density, persistent workspace, error-localization |

---

## Appendix D — The 60-second "does this look right?" squint test

1. **Squint** at a screenshot: can you tell the primary action, the main content, and the navigation? If not → fix hierarchy.
2. **Count accents:** more than one accent colour + status colours? → remove.
3. **Count sizes/weights** in one view: > 3 sizes or > 2 weights? → consolidate.
4. **Ruler check:** left edges align? spacing values on the scale? → fix.
5. **Tab through** the whole screen: focus ring visible every step, order logical? → fix.
6. **Resize** the window to minimum and to ultra-wide: anything breaks/clips/looks lost? → fix.
7. **Toggle dark mode:** any glare, invisible text, wrong borders? → fix.
8. **Feed it garbage:** empty, huge, long text, error, offline → every state handled and designed? → fix.
9. **Ask:** "Would this look at home next to Finder/Explorer, VS Code, and Slack?" If not, find out what's different and justify or remove it.

---

*End of ruleset. When this document and a task prompt disagree on safety, accessibility, or data-loss rules, this document wins. On aesthetic specifics the user's explicit brand/design instruction wins — but still obey §1, §10, §11, and §19.*
