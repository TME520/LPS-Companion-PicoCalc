# LPS-Companion v1.17

**A pocket-sized daily activity tracker for the PicoCalc.**

<p>
  <img src="./screenshots/v115_home.jpg" alt="LPS Companion v1.15 home menu on a PicoCalc" title="Home menu (v1.15)" width="48%"><br />
  <img src="./screenshots/v115_meal_planner.jpg" alt="LPS Companion v1.15 Meal Planner on a PicoCalc" title="Meal Planner (v1.15)" width="48%">
</p>

LPS-Companion helps you record daily activities and compare your expected and actual weight.

It runs offline on the original **RP2040 PicoCalc**, with a **320 × 320 display** and physical keyboard. Your entries are saved to the SD card.

**Status:** v1.2 was confirmed working on the user's PicoCalc. v1.17 labels the meal row **Extra**, paints Extra on the card ribbon, and adds a third Extra card (17-card deck). A v1.16 save loads and, if the third Extra has not been played, resaves byte-identically (including with DOS v1.17). It still needs device testing. See `BUILD-VALIDATION.md` for host checks, PicoCalc vs DOS notes, and physical-test limits.

## Changes in v1.17

- **Title** (LPSC117-CHG04): the title bar reads `LPS COMPANION v1.17`.
- **Extra label** (LPSC117-FEAT01-CHG01): the meal-card row that was labelled **Blank** on screen is now **Extra** in English and French (planner header **Extra n/3**, Daily Review **Extra: x/3** / **Extra : x/3**). The file identifier stays **Blank** (CSV category and card name, `MealDeck` English/French names). The weight-tracker wording **Blank = not recorded** / **Vide = non renseigné** is unchanged.
- **Extra on the card art** (LPSC117-FEAT01-CHG02): the word on the grey ribbon of the existing blank-card picture (`assets/meal_deck_sheet2.png`, card 6) is now **Extra**, in the same style as DOS v1.17 (initial capital, centred). The sprite id stays `Blank`.
- **Third Extra card** (LPSC117-FEAT02-CHG03): the deck has 17 cards — **Drinks** (6), **Food** (8) and **Extra** (3), one Extra per meal. The new card sits at index 16, right after the two existing Extra cards, and reuses the same picture. Down from the last Food card lands on Extra 3/3. The Daily Review still has three counter lines; the 69-line worst case is unchanged.

**Save compatibility.** The file identifier stays **Blank** in the Meal Planner CSV (category and card name; an empty portion). The JSON save stays at schema 2 and still writes only indices in `"meals":{"played":[…]}`. A v1.16 save loads in v1.17 with the third Extra unplayed; resaving without playing that card is byte-identical to v1.16 and to DOS v1.17. A save with the third Extra played (index 16 in `"played"`) is valid in v1.17 and byte-identical with DOS v1.17, but **DOS v1.16 and PicoCalc v1.16 reject it** (damaged save, writes blocked). Update both machines together.

## Changes in v1.16

- **Title** (LPSC116-CHG07): the title bar reads `LPS COMPANION v1.16`.
- **Kanban focus** (LPSC116-FEAT01-CHG01/CHG02): **F** toggles focus on the selected card. A focused card shows a `*` before its name. Moving a card to DONE clears focus; **F** on a DONE card does nothing. In the JSON save a focused card is written as `"focus":true` after the name; an unfocused card stays in the v1.15 form, so a save with no focus is byte-identical to v1.15. Focus is not stored in archived days, not in the old `.BIN` wire, and not in the ICS or CSV exports. The schema version stays 2.
- **Daily Review layout** (LPSC116-FEAT02-CHG03/CHG04): the first line is the full date with the ISO week in the language in use, for example **Monday 16 November 2026 - Week 47** / **Lundi 16 novembre 2026 - Semaine 47** (weekday capitalised, French month in lowercase, no leading zero). Then **DAILY REVIEW** / **REVUE JOURNALIÈRE**, the day's actual weight as **Actual weight: 81.200 Kg** / **Poids effectif : 81.200 Kg** (or **-- Kg** if none), **KANBAN** and each focused card on its own line (**No focused card** / **Aucune carte en focus** if none), a blank line, then **MEAL PLANNER** / **PLANIFICATEUR DE REPAS** with **Drinks: 3/6**, **Food: 4/8**, **Blank: 1/2** (French puts a space before the colon) and **Next:** / **Prochain :** alone on one line, then the first unplayed Food card and the first unplayed Drink in parentheses on the next line, or **--** / **(--)** when a row is exhausted — then **ACTIVITIES** / **ACTIVITÉS** and one ticked activity per line (**No activity** / **Aucune activité** if none).
- **Scrolling** (LPSC116-FEAT02-CHG05): a page of 16 lines on rows 1–16. **Up/Down** move one line and do not wrap; **Left/Right** (as in v1.15) and **PgUp** / **PgDn** (Shift+Up / Shift+Down, official PicoCalc codes `0xD6` / `0xD7`) move a page; **Home** / **End** (Shift+Tab / Shift+Del, `0xD2` / `0xD5`) jump to the ends. Drawn up/down arrow glyphs at column 39 mark that more text sits above or below (the 8×12 font has no CP437 arrows). On the review only, the range footer replaces the generic help on line 19: **Up/Down: scroll  1-16/19  Esc back** / **Haut/Bas : défiler 1-16/17 Échap retour** (French uses single spaces around the range so the longest form fits in 40 columns); a short form when the list fits on one page. Opening the review starts at the top; Tab and Space overlays come back to the same place, with the offset clamped if the list has shrunk.
- **Archived-day review** (LPSC116-FEAT02-CHG06): the archived-day menu is **1 Activities, 2 Weight tracker, 3 Daily review** / **1 Activités, 2 Suivi du poids, 3 Revue journalière**. That review shows the archived day's full date, the archive banner, that day's weight, no KANBAN section, meal lines **--** (including **Next:** then **--** on the next line), and the frozen activity names. Esc returns to the archive menu with the cursor on entry 3. Tab and Space stay on the review and show **Archived day: read-only** / **Jour archivé : lecture seule**. A per-day meal snapshot is postponed, so the meal lines of an archived day are always **--**, even if cards were played before the day was closed.

### PicoCalc and the MS-DOS v1.17 port

The two programs share JSON, ICS and CSV files (byte-identical with [DOS v1.17](https://github.com/TME520/Book8088-slopware) when the third Extra has not been played). These PicoCalc choices differ from DOS v1.17:

- **Next line:** **Next:** / **Prochain :** sits alone, then the food (drink) pair or `--` on the next line. DOS keeps a single line (`Next: Light Cheese Wrap (Tea)` / `Prochain : --`).
- **20-row screen:** the review page is 16 lines on rows 1–16; status and messages sit on row 17 and the range footer on row 19. DOS uses 21 content rows, the footer on row 22 and the message on row 23. The archive menu is on rows 6–8 here, 7–9 on DOS.
- **French footer:** single spaces around the range so the longest form (`Haut/Bas : défiler 65-80/80 Échap retour`) is 40 columns. The DOS wording with double spaces would overflow.
- **Shift shortcuts:** Home, End, PgUp and PgDn are Shift+Tab, Shift+Del, Shift+Up and Shift+Down (`0xD2`, `0xD5`, `0xD6`, `0xD7`). Unshifted Tab, Del, Up and Down keep their usual meaning. DOS has dedicated keys.
- **No fast-scroll:** DOS v1.16 CHG07b is not ported. Up/Down always move one line.

## Changes in v1.15

- **Title** (LPS-115-CHG06): the title bar reads `LPS COMPANION v1.15`.
- **Tab opens Config** (LPS-115-CHG01): **Config is no longer in the home menu**; press **Tab** on today's home screen to open it. The home menu is renumbered: **0 Date, 1 Activities, 2 Weight tracker, 3 Kanban, 4 Christian Rosary, 5 Daily review, 6 Reminders, 7 Timer, 8 Close the day** (key `9` now does nothing). The home footer shows the hint `Tab:Config`.
  - **Tab toggles**: pressing Tab again closes Config entirely and returns to the screen you opened it from, with the cursor where you left it, even from the **Language** or **Colors** sub-screen. Unsaved choices are dropped, as with Esc.
  - **Esc goes up one level**: from Language or Colors it returns to Configuration; from Configuration it returns to the screen you came from.
  - **Save** in Configuration (and Enter in Colors) saves and then returns to that screen.
  - From an archived day, Tab shows `Archived day: read-only`, as Config already required today's screen.
- **Tab and Space from any screen** (LPS-115-CHG02): on today's day, **Tab** opens/closes Config and **Space** opens/closes the Meal Planner from every screen except text entry and confirmations. Closing either one (with the same key, or Esc from its top level) returns to the exact screen and cursor you came from: same page, Kanban column, review scroll or Rosary prayer.
  - **Not available** while typing (Date, Kanban task, activity name, reminder editor), where Space stays a space character, and on confirmations (`Delete X?` on Activities, Close the day). The reminder popup at start-up is still dismissed by any key, Tab and Space included.
  - **Weight** (LPS-115-CHG02b): Tab opens Config like everywhere else; it no longer switches between Expected and Actual (Up/Down do). Closing Config returns to Weight on the same field with the digits typed so far, still unsaved; Enter then saves both weights as before. Space stays ignored on Weight.
  - **Tab inside the Meal Planner** opens Config; closing Config returns to the planner on the same card, and closing the planner then returns to where you were before it. **Space inside Config** (or Language/Colors) does nothing.
  - Leaving the Meal Planner always rewrites `MPYYMMDD.CSV`, wherever it returns to; an export error is shown on that screen.
  - The **timer keeps counting** (or stays paused) while Config or the Meal Planner is open over it. If it ends there, the `TIMER FINISHED!` screen takes over: Config closes without saving and the Meal Planner is left with its CSV written. Esc on the running timer still cancels it.
  - Archived days are unchanged: Tab and Space show `Archived day: read-only`.
- **Config → 3 Activities / Activités** (LPS-115-CHG03): a new Config entry lists the nine home menu entries with a checkbox each (`[x]` shown, `[ ]` hidden). **Up/Down** move, **Enter** shows or hides the entry. **Date** and **Close the day** are always shown: they are marked `(locked)` / `(verrouillé)` and Enter only says `Always shown`. No reordering. Configuration now reads **1 Language, 2 Colors, 3 Activities (with the count shown, e.g. `8/9`), 4 Save**: **Save moves from 3 to 4**.
  - Like Language, the choice is pending until **4 Save** in Configuration. Esc goes back up to Configuration and keeps it; Tab (or Esc from Configuration) closes Config and drops it. A finished timer that takes over also drops it.
- **Home menu shows only the checked entries** (LPS-115-CHG04): today's home menu lists the entries ticked in Config → Activities, in the usual order, **numbered 0..n without gaps**. Example, with Activities and Daily review hidden: **0 Date, 1 Weight tracker, 2 Kanban, 3 Christian Rosary, 4 Reminders, 5 Timer, 6 Close the day**. Number keys follow the numbers shown (keys past the last entry do nothing) and Up/Down move over the shown entries only.
  - After a Config save the cursor stays on the same entry; if that entry was just hidden, it moves to the next shown entry below it (Close the day is always there).
  - Hiding only removes the menu line: the data, reminders popup at start-up, ICS/CSV exports, running timer, Tab (Config) and Space (Meal Planner) work as before. The `x/22 activities` line stays on Home. The archived-day menu (1 Activities, 2 Weight tracker) is unchanged.
- **Home menu choice saved** (LPS-115-CHG05): Config's Save writes the hidden entries to `SAVE_A.JSN`/`SAVE_B.JSN` together with the language, so the filtered menu survives a restart. The optional key `"homeHidden"` lists them by stable id (`activities`, `weight`, `kanban`, `rosary`, `daily_review`, `reminders`, `timer`; `date` and `close_day` are locked), for example `"homeHidden":["activities","daily_review"]`. Saves without the key (v1.14 and earlier) show every entry; unknown ids are ignored, and `date`/`close_day` are never hidden even if listed. The schema version stays 2.

## Changes in v1.14

- **Title** (LPS-114-CHG03): the title bar reads `LPS COMPANION v1.14`.
- **Meal Planner** (LPS-114-CHG01): a hidden mode for your 24-hour meal cards. Press **Space** on the home menu to open it (there is no menu entry); **Space** or **Esc** returns to the menu. The deck is fixed at 17 cards in three rows, in this order, with duplicates as separate cards:
  - **Drinks / Boissons** (6): Coffee (Latte) / Café (Latte), Coffee (Black) / Café (Noir) ×2, Tea / Thé, Mint Tea / Thé à la menthe, Light Juice / Jus léger.
  - **Food / Nourriture** (8): Light Cheese Wrap / Wrap fromage léger ×2, Tomato Salad / Salade de tomates, Biscuit, Cheese / Fromage, Apple / Pomme, Orange, Soup / Soupe.
  - **Extra** (3): mystery food, nothing to type. The file identifier stays **Blank**.
  - One card is shown at a time, drawn like your paper cards (LPS-114-CHG01b): the card's own pastel border (peach latte, pink black coffee, yellow wrap, green salad, lavender biscuit, blue cheese…), a header band naming the row, your illustration (88 × 64 pixels shown at 176 × 128), the name, and the portion on a ribbon (for example `1 mug` / `1 tasse`). The Extra card shows your Extra design: the grey `Extra` ribbon with its burst lines. Above the card: the row and position (`Drinks 1/6` / `Extra 1/3`) and the cards left (`11/17 left` / `11/17 restantes`).
  - **Left** / **Right** move between the cards of a row and wrap at the ends. **Up** / **Down** move between the rows (Drinks, Food, Extra) and wrap; the position in the row is kept when the new row is long enough, otherwise the last card is shown.
  - **Enter** plays the card: it turns grey and the header shows its place in the order of play (`PLAYED #3` / `JOUÉE #3`). **Enter** on a grey card puts it back in the deck; the cards played after it move up one place. The PicoCalc has no clock, so the order of play is the only order kept.
  - Each play or put-back is saved at once in `SAVE_A.JSN`/`SAVE_B.JSN`, like an activity tick (`"meals":{"played":[…]}`, deck positions in order of play). The key is optional, so v1.13 saves load with a full deck and the schema version stays 2.
  - The Meal Planner opens on the first card still in the deck. It works on today only; from an archived day, Space shows the read-only message.
  - **New day, new deck**: closing the day (9) deals 17 fresh cards. Played cards are not added to the archive or to the ICS export.
  - The pictures come from your two card sheets, kept in `assets/meal_deck_sheet1.png` and `assets/meal_deck_sheet2.png`. `tools/meal_sprites.py` (Python 3 + Pillow) crops each illustration, removes the white background, reduces it to 88 × 64 with 15 colours of its own, and writes `src/meal_sprites.h` (13 distinct pictures, 4 bits per pixel, about 37 KB in flash).

- **Meal Planner CSV** (LPS-114-CHG02): leaving the Meal Planner (**Space** or **Esc**) rewrites `LPS/EXPORT/MPYYMMDD.CSV` for the current day (for example `MP261114.CSV` for 14 November 2026), next to the ICS files. It lists the played cards in the order they were played, with English names whatever the screen language so other tools can read it:

  ```
  order,category,card,portion
  1,Drinks,Coffee (Latte),1 mug
  2,Food,Tomato Salad,1 bowl
  3,Blank,Blank,
  ```

  Lines end in CRLF, text is UTF-8, and a field holding a comma, a quote or a line break is quoted (RFC 4180). Blank cards have an empty portion. If no card is played, no file is created, but an existing file for that day is reset to its header line. If the write fails, the incomplete file is removed and `Meal CSV export failed` / `Export CSV repas échoué` appears on Home. The deck itself is already saved, and the next exit tries again. Closing the day does not write this file.

## Changes in v1.13

- **Title** (LPS-113-CHG09): the title bar reads `LPS COMPANION v1.13`.
- **JSON save files** (LPS-113-CHG06): the save is now `LPS/SAVE_A.JSN` and `LPS/SAVE_B.JSN`, still written alternately with a generation number and a CRC-32 check, so a damaged or half-written file falls back to the other one exactly as before. The app writes and reads them as a stream with a small hand-written parser (no library, no dynamic memory). The files are managed only by the app; do not edit them by hand.
  - **Migration**: on first start, if there is no `.JSN` save yet, v1.13 reads your existing `SAVE_A.BIN`/`SAVE_B.BIN` (any format from v1.0 to v1.12) and writes `SAVE_A.JSN` at the first save. The `.BIN` files are never modified or deleted and stay on the card as a backup. A save written by v1.13 cannot be read by v1.12.
  - Each day stores its ticked activities **by name** (`"activities":["Marche","Messe"]`, French names) rather than as bit positions, ready for user-defined activities.
  - ICS and CSV exports are unchanged.
- **User-defined activities** (LPS-113-CHG07): you can rename, add, delete and reorder the list from the Activities screen. **E** renames the selected activity, **N** adds one at the end (up to 30), **Del** deletes it after confirmation, **F4** / **F5** move it up or down and wrap at the ends (the same keys as the Kanban, CHG07b). A name is stored only in the language you are using; if the other language has no name, the same name is shown in both. Past days keep the names that were ticked then, so renaming or deleting an activity does not rewrite history or old ICS exports. The default list of 22 is used for a new profile, when loading a v1 JSON save, and when migrating a `.BIN` save.
- **22 activities** (LPS-113-CHG08): six activities are added after the existing 16: **Sport / Sport, Cooking / Cuisine, Chores / Ménage, Family / Famille, Friends / Amis, Meditation / Méditation**. The Activities screen now has three pages (10 + 10 + 2), and the home counter reads `x/22`. The first 16 keep their order, so days from v1.12 saves migrate unchanged. When ticked, the new activities appear by name in the ICS export, with the same format as before. The list is user-defined (CHG07). The Activities screen always opens on page 1 (CHG08b). Number keys 1–9 and 0 act on the current page (CHG08b). Each row is labelled with that key: `1`–`9` for the first nine rows of the page, and `0` for the tenth (CHG08c).

## Changes in v1.12

- **TIMER / MINUTEUR**: keys **1**, **2** and **3** start a duration directly, without Enter (LPS-112-CHG01). On the completion screen they start a new countdown at once; while a countdown runs they are ignored.
- **TIMER / MINUTEUR** now offers **5, 30 or 60 minutes** instead of 5, 15 or 30 (LPS-112-CHG02). A 60-minute countdown starts at `60:00`.
- **No more gamification** (LPS-112-CHG03): XP and keepsakes no longer appear on any screen. Line 1 of every screen now shows the long date and ISO week, for example **Dimanche 8 Novembre 2026 (semaine 45)** / **Sunday 8 November 2026 (week 45)**; it stays blank for undated history. The ICS description keeps an empty `XP:` line so its structure stays compatible with earlier exports; the save format is unchanged.
- **Notepad removed** (LPS-112-CHG05): Kanban and Reminders cover its use. The home menu is renumbered so every entry has a single-key shortcut: **0 Date, 1 Activities, 2 Weight tracker, 3 Kanban, 4 Christian Rosary, 5 Daily review, 6 Config, 7 Reminders, 8 Timer, 9 Close the day**. The archived-day menu becomes **1 Activities, 2 Weight tracker**. A note already present in a save (typed before v1.12) is no longer shown but is still exported to the ICS when its day is closed; the save format is unchanged.

## Changes in v1.11

- **9 TIMER / MINUTEUR** offers 5, 15 or 30 minutes.
- The centred countdown uses 160 × 64 pixels and turns red at **00:59**.
- **Enter** pauses/resumes; **Esc** cancels. At zero, a completion screen remains until acknowledged.
- **10 Close the day / Terminer le jour** is selected with the arrows and **Enter** (or **Up** from the first Home entry).
- The timer uses elapsed monotonic time, requires no SD writes and has no history. Cancelling or restarting discards it.

## Changes in v1.10.2

- The French word **Retour** is normal weight in helper text. The previous/current day hint moves to the next line, and the header date shifts three columns to the right. Home screen status messages remain visible on the line above the day hint.

## Changes in v1.10.1

- **Config → Colors / Couleurs** now offers **PAL4 Orange** and **PAL5 Pink / Rose** alongside red, green, and blue. Up/Down previews; Enter saves, and Esc cancels the preview. New palettes persist in the existing version 6 save format.
- Key names in on-screen hints, including **Enter/Entrée**, **Esc/Échap**, **N**, **Delete/Suppr**, and the arrow keys, use bold character strokes on the PicoCalc display.

## Changes in v1.8

- Added **5 Christian Rosary / Rosaire chrétien** to today's main menu.
- Every new session begins by choosing one of four modes: **one decade (3–5 min)**, **full Rosary (15–20 min)**, **Scripture and short meditations (20–30 min)**, or **slow contemplation (30–40 min)**.
- The app proposes the traditional mysteries for the selected date: Joyful on Monday/Saturday, Sorrowful on Tuesday/Friday, Glorious on Wednesday/Sunday, and Luminous on Thursday. Any cycle can be selected manually.
- One-decade mode asks which of the five mysteries to pray.
- Complete English and French guidance includes the opening prayers, mystery announcements, five decades where applicable, Fatima Prayer, Hail Holy Queen, closing prayer and Sign of the Cross.
- Guided and contemplative modes add a short Scripture passage and meditation for every mystery. Contemplative mode also adds a dedicated silent pause.
- The prayer view displays the current prayer, mystery/decade progress, Hail Mary count and a ten-bead indicator. Long prayers are paginated safely for the 40-column display.
- **Enter/Right** advances, **Left** returns to the previous page or prayer, and **Esc** leaves the session. Rosary progress is intentionally session-only and does not modify saved data.

## Changes in v1.7

- A bold red **`[!] Low battery!`** / **`[!] Batterie faible !`** warning appears when the estimated battery level falls below 20%. Hysteresis prevents flicker near the threshold.
- Added **Lecture / Reading** as activity 15.
- Added **Shopping** as activity 16 in both languages.
- Both activities appear on the second Activities page and are included in XP totals and calendar exports.
- Added a persistent **Kanban** for up to 24 user-defined tasks, each with a 32-character name.
- Tasks move between **TODO / À FAIRE**, **DOING / EN COURS**, and **DONE / FINI** and may be renamed, deleted or reordered.
- Kanban displays contextual key reminders and always opens on TODO / À FAIRE.
- **5 Config** remains unchanged; **Close the day / Terminer le jour** moves to item **6**.

The save format introduced in v1.7 was version 5. Existing version 1–4 saves import with an empty Kanban. Back up the complete SD-card `LPS` directory before updating; older firmware cannot read a save after v1.7 has rewritten it.

## Changes in v1.6

- A cold start without an SD card displays a **bold red** **`[!] Missing SD card!`** warning and blocks writes. English is used because the saved language preference cannot be read while the card is absent.
- Main and selection menus use consecutive rows for a denser, faster-to-scan layout.
- Activities now show **10 entries per page**; Weekend, Sortie/Outing, Jeu/Gaming and Docteur/Doctor appear on the second page.
- ICS descriptions use RFC 5545 newline escapes, so activities, XP, weights and note import as separate lines in calendar applications.

## Changes in v1.5

- **5 Config → 2 Colors / Couleurs** opens a live palette preview. Its labels follow the active language: **red/green/blue/Orange/Pink** in English or **rouge/vert/bleu/Orange/Rose** in French.
- **PAL1** is red/rouge, **PAL2** is green/vert (**default**), and **PAL3** is blue/bleu.
- Use Up/Down or `1`–`5` to preview a palette across the complete interface. Press **Enter** to save it immediately; the full screen is redrawn in the new palette. Esc returns to Configuration without saving the preview.
- Existing v1.4 saves import unchanged and retain the default green palette until a colour is chosen.

## Changes in v1.4

- **0 Date** is a new current-day menu entry in both languages.
- The field is pre-filled as `YYYY-MM-DD`. New profiles begin with the build's suggested date, **2026-09-17**; imported v1.0–v1.3 entries are explicitly undated until you confirm Date.
- The built-in Gregorian calendar covers **2000-01-01 through 2099-12-31**, including leap years. No separate calendar file is needed on the SD card: the rules are compiled into the firmware, so there is no extra file to corrupt or maintain.
- Closing a dated day automatically gives the new day the next valid calendar date.
- Closing a dated day also appends its weight values to `LPS/WEIGHTS/YYYY.csv` on the SD card. The columns are `date,expected_kg,measured_kg`; an unrecorded weight is left blank. Repeating a failed close does not duplicate the date.
- Every successfully closed dated day writes `LPS/EXPORT/YYYY-MM-DD_LPS-Companion.ics` to the SD card. It is a standard all-day calendar event containing activities, an empty `XP:` line, recorded weights, and note.

Closing is blocked until Date is valid. ICS export happens before the A/B snapshot is committed: a failed export leaves the day open and removes its incomplete ICS file. If the snapshot write fails after a successful export, retrying replaces that same date-named export; it never creates a duplicate event.

**Back up the entire SD `LPS` folder before updating.** v1.0–v1.3 cannot read the new format. Old history remains viewable but is marked undated; past entries are never exported retrospectively.

## Changes in v1.3

- **English** is the default for new profiles and imported v1.0–v1.2 saves.
- **5 Config → 1 Language** offers **English** and **Français**.
- Choose a language with Up/Down and Enter (or 1/2), then use **3 Save / 3 Enregistrer** in Configuration. The language takes effect only after a successful save.
- Esc from Language returns to Configuration without selecting the highlighted choice. Esc from Configuration discards unsaved changes.
- Device labels, activity names, help text, errors and keepsake names are translated. Proper names such as Gurumed and user-authored notes remain unchanged.
- The language survives restart and is stored in the protected A/B snapshots alongside your daily data.
- Old saves load automatically without losing activities, notes, weights, XP or history. The first successful save writes format 2, adding one language byte. Mixed old/new snapshots are supported during upgrade.

**Back up the entire SD `LPS` folder before updating.** v1.0–v1.2 cannot read the new format; restore your pre-upgrade backup if downgrading. Fallback to an older v1.2 snapshot also returns the language to English.

## Changes in v1.2

- On the home screen, **Left** steps back one saved day. Press again to go further back, up to the 31 retained completed days.
- On the home screen, **Right** returns directly to the current day.
- Past days are marked **JOUR ARCHIVE - LECTURE SEULE**. Open Activities or Weight to inspect that day's entries. Historical entries cannot be edited or closed again.
- **Esc** returns to the selected day's menu. In Activities, Left/Right still switches activity pages; return to the menu before navigating days.
- The existing save format is unchanged: v1.0/v1.1 history loads automatically. Browsing never writes either save file or awards XP.

## Changes in v1.1

- Repas renamed to **Régime**.
- **Congé** and **Weekend** added.
- The **Pour demain** screen and its navigation removed.
- **Terminer le jour** is now menu item **4**.
- Existing v1.0 saves load without conversion. The previous Repas checkbox becomes Régime; all other existing activity positions are retained.

Back up the SD card’s `LPS` folder before updating. New activity flags are not supported by v1.0; restore your backup if reverting to that version.

## Build

### Requirements

- Original PicoCalc with a Raspberry Pi Pico/Pico H (RP2040).
- FAT16- or FAT32-formatted SD card.
- Linux development computer; the instructions below use Fedora.
- Internet access for the first build to download dependencies.

### Install the Fedora build tools

```bash
sudo dnf install git cmake ninja-build gcc-c++ python3 \
  arm-none-eabi-gcc-cs arm-none-eabi-gcc-cs-c++ arm-none-eabi-newlib
```

### Compile the firmware

Extract the source package, open a terminal in its directory, and run:

```bash
cd LPS-Companion-PicoCalc
bash build.sh
```

The script downloads the pinned dependencies, compiles the application, and checks the generated UF2 file.

**Output:** `build/lps_companion.uf2`

Subsequent builds reuse the downloaded dependencies. To reduce memory usage while compiling:

```bash
LPS_JOBS=2 bash build.sh
```

Build the v1.8 UF2 from the included source using `build.sh`.

## Install

This project produces standalone firmware for **direct BOOTSEL flashing**. Compatibility with UF2 launchers and other Pico modules has not been established.

1. Insert a FAT16/FAT32 SD card into the PicoCalc.
2. Hold the **BOOTSEL** button on the Pico module while connecting the module's USB port to your computer.
3. When the **`RPI-RP2`** drive appears, release BOOTSEL.
4. Copy `build/lps_companion.uf2` onto that drive.
5. The Pico restarts into LPS-Companion.

Use the **Pico module's USB port** for BOOTSEL flashing, rather than assuming the case USB-C port provides it.

Flashing replaces the current Pico firmware, including any installed interpreter or launcher. Keep its UF2 if you want to restore it later. LPS-Companion creates its save directory automatically; no graphics or other asset files need copying to the SD card.

## Usage

### Quick start

1. Open **0 Date**, check or enter the current date, then press Enter.
2. Open **Activities / Activités** and check the activities you have completed.
3. Open **Weight tracker / Suivi du poids** to enter your expected and actual weight.
4. Optionally open **Kanban** to create or update persistent tasks.
5. Optionally open **Christian Rosary / Rosaire chrétien** for a guided prayer session.
6. At the end of the day, choose **8 Close the day / Terminer le jour** and press Enter to confirm. The ICS export is written automatically.
7. The next day begins.

Days advance manually. Leaving the device switched off does not automatically start a new day.

### Main menu

Press **Tab** on today's home screen to open Config, where you select the language, colour palette and the home menu entries shown (Tab again or Esc closes it). Accented French labels are supported.

| Key | English | Français | Purpose |
| --- | --- | --- | --- |
| `0` | Date | Date | Set or correct today's `YYYY-MM-DD` date. |
| `1` | Activities | Activités | Check or uncheck today's activities. |
| `2` | Weight tracker | Suivi du poids | Enter expected and actual weight. |
| `3` | Kanban | Kanban | Manage persistent user-defined tasks. |
| `4` | Christian Rosary | Rosaire chrétien | Start a guided Rosary session. |
| `5` | Daily review | Revue journalière | Full date, actual weight, focused Kanban cards, meal counts and ticked activities. |
| `6` | Reminders | Rappels | Create, edit, and delete up to three reminders. |
| `7` | Timer | Minuteur | Start a 5, 30 or 60-minute countdown. |
| `8` | Close the day | Terminer le jour | Save and close today, then advance. |
| `Tab` | Config | Config | Choose language or colour palette (not a menu entry since v1.15). |

Entries can be hidden in Config → 3 Activities (v1.15); the menu then shows the remaining ones numbered 0..n without gaps. Use **Up/Down** to select an item, **Enter** to open it, and **Esc** to return to the main menu.

In read-only history, only items **1 Activities, 2 Weight tracker, 3 Daily review** are available. Press Right on the home screen to return to today before opening Date or Config.

### Reminders / Rappels (v1.10)

Choose **8** to manage a maximum of **three stored reminders**. Press N to create, Up/Down to select, Enter to edit, and Delete to remove one. In the editor, Up/Down switches between **From** (`YYYY-MM-DD`), **Days** (`1–365`), and **Text** (up to 32 ASCII characters); Enter validates and saves. Esc cancels. Edit the prefilled date with Backspace.

Every startup shows **one screen containing all active reminders, one per line**; any key dismisses it for that launch. A reminder starting on October 1 for three days appears October 1–3 and expires October 4. Expired reminders are permanently removed from the SD save on startup, freeing their slots. Future reminders occupy a slot until they expire or are deleted. The app uses its saved **today** date, which advances when you close the day or edit Date; it has no automatic real-time calendar. An SD save failure leaves the old reminder record intact and displays an error. Version 5 saves migrate automatically to version 6 on the next successful write. Back up the SD card's `LPS` folder before installing; older firmware cannot read version 6 saves.

### Daily review / Revue journalière

Choose **5** to open today’s Daily Review: the full date with the ISO week, **DAILY REVIEW** / **REVUE JOURNALIÈRE**, the day’s actual weight, the focused Kanban cards (or **No focused card** / **Aucune carte en focus**), the Meal Planner counts and the **Next:** / **Prochain :** pair on the following line, then the ticked activities. Unrecorded weight and empty lists are shown explicitly.

A page shows 16 lines (rows 1–16). **Up/Down** move one line and do not wrap; **Left/Right** and **PgUp** / **PgDn** (Shift+Up / Shift+Down) move a page; **Home** / **End** (Shift+Tab / Shift+Del) jump to the ends. Arrows at column 39 mark that more text sits above or below. The range footer on line 19 replaces the generic help while this screen is open. Esc returns to the home menu. Tab and Space still open Config and the Meal Planner on today, and come back to the same scroll position.

On an archived day, choose **3** for a read-only review of that day (no KANBAN section, meal lines `--`). Esc returns to the archive menu with the cursor on entry 3. Tab and Space stay on the review and show **Archived day: read-only** / **Jour archivé : lecture seule**. The review does not change saved data.

### Christian Rosary

The mode is chosen at the beginning of every new session:

| Mode | Contents | Expected duration |
| --- | --- | --- |
| One decade | One selected mystery and one decade | 3–5 minutes |
| Full Rosary | Five mysteries and prayers | 15–20 minutes |
| Scripture + guidance | Full Rosary, Scripture and short meditations | 20–30 minutes |
| Slow contemplation | Guided Rosary with silent contemplative pauses | 30–40 minutes |

After choosing the mode, accept the proposed mysteries for today's saved date or select Joyful, Luminous, Sorrowful or Glorious manually. One-decade mode then asks for one of the five mysteries.

During prayer, press **Enter** or **Right** to advance. A long prayer may occupy several pages; Enter advances the page before proceeding to the next prayer. Press **Left** to return to the previous page or prayer. **Esc** leaves the current session and returns home.

### Date and calendar

Date accepts exactly `YYYY-MM-DD`, from **2000-01-01** to **2099-12-31**. Press Backspace to edit and Enter to save. It is manual because the base PicoCalc has no dependable real-time clock.

After closing a day, the next date is set automatically, including month/year boundaries and 29 February in leap years. You may correct it through Date before closing the next day. The final supported date, 2099-12-31, cannot be closed because no supported next day exists.

### Activities

Each row is labelled with the key that toggles it on that page (`1`–`9`, and `0` for the tenth row), in the same style as the home menu (`1  Activities`).

**Page 1**

| Key | English | Français |
| --- | --- | --- |
| `1` | Walk | Marche |
| `2` | Diet | Régime |
| `3` | Bible | Bible |
| `4` | Mass | Messe |
| `5` | Work | Travail |
| `6` | Project | Projet |
| `7` | Nap | Sieste |
| `8` | Gurumed | Gurumed |
| `9` | Illness | Maladie |
| `0` | Day off | Congé |

**Page 2**

| Key | English | Français |
| --- | --- | --- |
| `1` | Weekend | Weekend |
| `2` | Outing | Sortie |
| `3` | Gaming | Jeu |
| `4` | Doctor | Docteur |
| `5` | Reading | Lecture |
| `6` | Shopping | Shopping |
| `7` | Sport | Sport |
| `8` | Cooking | Cuisine |
| `9` | Chores | Ménage |
| `0` | Family | Famille |

**Page 3**

| Key | English | Français |
| --- | --- | --- |
| `1` | Friends | Amis |
| `2` | Meditation | Méditation |

Activities are displayed across up to three pages of 10 (the default list is 10 + 10 + 2). Opening the screen from Home or from an archived day always starts on page 1, with the cursor on the first row. **Left/Right** changes page and wraps around; **Up/Down** selects an activity; **Enter** toggles its checkbox. Keys **1–9** toggle rows 1–9 of the page you are on, and **0** toggles row 10 when the page has one. On a short last page, keys that point past the last row are ignored.

On the current day you can also edit the list. Names are limited to 24 letters (the space before the checkbox). An empty name cancels; a duplicate name in the current language is refused. The list holds at most 30 activities. An archived day is read-only: those keys do nothing, and any activity that was ticked that day but later renamed or removed still appears at the end, already checked.

| Key | Action |
| --- | --- |
| `E` | Rename the selected activity (Enter saves, Esc cancels). Only the current language is changed. |
| `N` | Add a new activity at the end (refused at 30). |
| `Del` | Delete the selected activity, after `Confirm? Enter/Esc`. |
| `F4` / `F5` | Move the selected activity up or down, wrapping from first to last and last to first (same keys as the Kanban). |


Each checkbox can be counted once per day. Checking or unchecking an activity saves immediately.

### Kanban

The Kanban is one persistent global board. It is not reset when a day is closed and is not attached to archived days. It holds up to **24 tasks**, with names of up to **32 printable ASCII characters**.

It has three circular columns:

| English | Français | Meaning |
| --- | --- | --- |
| TODO | À FAIRE | Work not started. |
| DOING | EN COURS | Work currently underway. |
| DONE | FINI | Completed work. |

Kanban always opens on **TODO / À FAIRE**. The screen shows the active column, its task count, the selected task, and compact reminders for the available keys.

| Key | Action |
| --- | --- |
| `N` | Create a task in the current column. |
| Left / Right | Move between columns, wrapping at either end. |
| Up / Down | Select the previous or next task, wrapping through the list. |
| Enter | Edit the selected task name. |
| Del | Delete the selected task immediately. |
| `F1` | Move the selected task to TODO / À FAIRE. |
| `F2` | Move the selected task to DOING / EN COURS. |
| `F3` | Move the selected task to DONE / FINI. |
| `F4` | Move the selected task up, wrapping from top to bottom. |
| `F5` | Move the selected task down, wrapping from bottom to top. |
| `F` | Toggle focus on the selected card (a `*` before the name). Moving a card to DONE clears focus; **F** on a DONE card does nothing. |
| Esc | Return to the main menu, or cancel name editing. |

New names and every Kanban operation are saved immediately. If a save fails, the previous board remains intact.

### Daily note (removed in v1.12)

The notepad was removed in v1.12; use Kanban or Reminders instead. Notes typed with earlier versions stay in the save file and are still exported to the ICS when their day is closed.

### Weight tracking

The two optional fields are:

- **Expected / Attendu:** expected weight for today.
- **Actual / Effectif:** actual measured weight for today.

Enter values in **kilograms**, using either a decimal point or comma, with up to three decimal places. For example, `110.5` and `110,500` represent the same weight.

Use **Up/Down** or **Tab** to switch fields, **Backspace** to edit, **Enter** to save both fields, and **Esc** to cancel. Leave a field blank when it is not recorded.

The displayed difference is **actual minus expected**. For example, expected `110.5 kg` and actual `111.2 kg` gives `+0.700 kg`.

Expected weight is entered manually. The app does not calculate a diet target or schedule. Both weight fields start empty on the next day.

### XP and keepsakes (removed in v1.12)

Since v1.12 the Companion shows no XP or keepsakes. Earlier saves keep their XP value internally so old and new save files remain compatible, but it is never displayed.

### Finishing the day

Open **Close the day / Terminer le jour** to review the day's activity count. Press **Enter** to confirm or **Esc** to return without closing the day.

Confirmation saves the completed day and clears the activity checkboxes and weight fields for the next day. The following screen confirms the save. Press Enter to continue.

### ICS exports

On closing a dated day, LPS Companion creates:

```text
LPS/EXPORT/YYYY-MM-DD_LPS-Companion.ics
```

For example: `LPS/EXPORT/2026-09-17_LPS-Companion.ics`.

Each file is an iCalendar 2.0 file with one all-day event. It can be copied from the SD card and imported into desktop calendar software. The event description records activities, an empty `XP:` line (kept for compatibility), any weights, and your note. LPS Companion overwrites the same date's export on a retry, so it remains one event per closed day.

## Saved data

LPS-Companion stores data in the SD card's `LPS` directory:

- `SAVE_A.JSN`
- `SAVE_B.JSN`
- `SAVE_A.BIN`, `SAVE_B.BIN`: saves from v1.12 and earlier. Since v1.13 they are only read once, to migrate to JSON, and are left untouched as a backup.

Each file is a complete snapshot of the current day, total XP, retained history, configuration and global Kanban; the two files are not assigned to different days. The app alternates writes between them. At startup it checks both records and loads the highest-generation valid snapshot. If the newest is missing or fails validation, it uses the older intact snapshot, which may lack the latest change. If loading fails due to an I/O error or neither existing record is valid, writes are blocked. A JSON save written by a newer version of the app (a higher `version`) also blocks writes, so it is never overwritten.

Since v1.13 each file is a single JSON object (schema `version` 2 since CHG07; v1 files still load and receive the default list of 22 activities):

```json
{"format":"lps-companion","version":2,"generation":3,
"state":{"language":"en","palette":"green","xp":0,
"activities":[{"id":1,"fr":"Marche","en":"Walk"},{"id":2,"fr":"Messe","en":"Mass"}],
"today":{"date":"2026-09-17","number":1,"activities":["Marche","Bible"],"expected":null,"actual":null,"note":""},
"history":[],
"kanban":[
{"status":"todo","name":"Write \"JSON\" doc"}],
"reminders":[]},
"crc32":"825db3bc"}
```

`generation` increases with every save; the higher valid one wins. `crc32` is the standard CRC-32 (the same as Python's `zlib.crc32`) of every byte before `"crc32"`, and must be the last member. History is stored oldest first. Weights are integer grams, or `null` when not recorded. The top-level `activities` array is the editable list (id plus French and English names). Each day still stores only the names that were ticked that day, so renaming or deleting an activity later does not rewrite past days. Since v1.14 `state` may end with `"meals":{"played":[…]}` and since v1.15 with `"homeHidden":[…]` (hidden home menu entries by id); both are optional. Since v1.16 a focused Kanban card is written `"focus":true` after the name; cards without focus keep the v1.15 shape, so a save with no focus is byte-identical to v1.15. Unknown keys are ignored, so later versions can add fields. Since v1.17 the meal deck has 17 cards: a `"played"` index of 16 is valid here, but v1.16 rejects that save (writes blocked). The Meal Planner CSV identifier stays **Blank**.

Day navigation uses the history from that loaded snapshot in RAM. It indexes backwards from the history ring's next-write position, so the correct day is selected even after the 31 slots wrap. It does not reload the card at every arrow press, switch between A and B to change days, or write while browsing. Back up the **whole `LPS` directory** to preserve your data.

The save contains the language and palette preferences, current date, total XP, global Kanban and the last **31 completed days**. Older completed days are replaced as new days are added. Browse the retained entries with Left on the home screen. The total XP shown remains your current cumulative total; the activity summary shows XP for the selected day.

If saving fails, restart with a working SD card before continuing. A missing, unreadable or corrupt card does not silently become a new saved profile. Avoid removing the SD card while the app is running.

## Current limits

- Battery charge is estimated from RP2040 VSYS voltage; the 20% warning must be calibrated on the physical PicoCalc.
- Date is manually entered; there is no RTC/autonomous clock integration.
- Activities are daily checkboxes, without duration or repetition counts. The list holds at most 30 names of up to 24 letters each.
- Notes support ASCII text only.
- Kanban is limited to 24 tasks; task names support 32 printable ASCII characters.
- Saved history is limited to 31 completed days; earlier days cannot be recovered by browsing. Past days are read-only.
- The current build targets the original RP2040 model.

## Development

| File | Role |
| --- | --- |
| `src/lps_companion.cpp` | Application logic, screens and host tests. |
| `src/main.cpp` | PicoCalc display, keyboard and persistent storage adapter. |
| `src/hw_config.c` | SD-card SPI configuration. |
| `CMakeLists.txt` | Firmware build and memory layout. |
| `build.sh` | Dependency download and compilation. |
| `test.sh` | Application tests and A/B storage integration tests with host files. |
| `tests/json_save_test.cpp` | JSON save writer/parser: round trip, truncation, CRC, unknown keys, escaping and limits. |
| `tests/migration_test.cpp` | Migration of v1.2 and v1.12 binary saves to JSON through the real adapter. |
| `tests/kanban_test.cpp` | Kanban navigation, editing, movement, ordering, rollback and persistence tests. |
| `tests/` | Hardware/FatFs stand-ins used only for host tests of the actual firmware adapter. |
| `verify_uf2.py` | UF2 format, target and address checks. |

Run the application tests on your development computer with:

```bash
bash test.sh
```

Built with the [Raspberry Pi Pico SDK](https://github.com/raspberrypi/pico-sdk), [ClockworkPi PicoCalc drivers](https://github.com/clockworkpi/PicoCalc), and [Carl Kugler's FatFs SPI library](https://github.com/carlk3/no-OS-FatFS-SD-SPI-RPi-Pico). Dependency revisions are pinned in the build configuration; third-party components retain their upstream licensing and notices.
