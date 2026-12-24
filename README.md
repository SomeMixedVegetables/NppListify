# NppListify

A Notepad++ plugin that turns the selected lines into a list for a SQL `IN` statement.

| Selected lines | Listify with Quotes | Listify without Quotes |
|---|---|---|
| `1`<br>`2`<br>`3` | `('1'`<br>`,'2'`<br>`,'3')` | `(1`<br>`,2`<br>`,3)` |

## Use

Select the lines, then choose a command under **Plugins > Listify**. To give a command a key, open **Settings > Shortcut Mapper > Plugin commands**, type `Listify` in the filter and double-click the command. No keys are set by default.

- Partly selected lines count as whole lines.
- Blank lines are skipped, also lines with only spaces and tabs.
- **Trim Spaces** in the same menu removes spaces and tabs around each item. It is on by default; choose it to turn it off or on. The choice is kept in `NppListify.ini` in the Notepad++ plugin configuration folder.
- With quotes, a quote inside an item is doubled: `O'Brien` becomes `'O''Brien'`.


## Install

Needs 64-bit Notepad++. Copy `NppListify.dll` to `C:\Program Files\Notepad++\plugins\NppListify\NppListify.dll` (the folder must have this name) and restart Notepad++. The commands are under **Plugins > Listify**.

Versions up to 1.2.0 were called Listify. When updating from one, delete the old `plugins\Listify` folder, or the menu shows up twice, and set your hotkeys again.

## Build

With Visual Studio and its C++ tools installed, run `.\tools\build.ps1`. It runs the tests and makes `build\NppListify.dll`.

## Licence

GNU General Public License v3, see [LICENSE](LICENSE). Includes header files from Notepad++ and Scintilla.
