# Buzunar

A small personal money manager for Linux and macOS with the look of Windows 3.11. *Buzunar* is Romanian for "pocket".

It is one C++ file, runs on the X Window System or on macOS, and keeps all your data in one plain text file.

![Buzunar](buzunar-preview.png)

## How to compile and run on Linux

Tested on Ubuntu 24.04. For a Mac, see [macOS](#macos) below.

**1. Install the compiler and the FLTK library**

```bash
sudo apt update
sudo apt install g++ make libfltk1.3-dev
```

**2. Go to the folder with `buzunar.cpp` and compile**

```bash
make
```

Or without `make`:

```bash
g++ -std=c++17 -O2 buzunar.cpp -o buzunar $(fltk-config --cxxflags --ldflags)
```

**3. Run**

```bash
./buzunar                    # uses ~/buzunar/buzunar.txt
./buzunar path/to/file.txt   # uses your own file
```

If the data file does not exist, Buzunar creates it.

**Optional:** `make install` copies the program to `~/.local/bin`, so you can start it with `buzunar` from any folder. You may need to log out and in once.

**If it does not compile**

- `fltk-config: command not found` or `FL/Fl.H: No such file`: step 1 is missing.
- `undefined reference to Fl...`: the `$(fltk-config ...)` part must come after `buzunar.cpp`.

## macOS

The macOS version is new. The code compiles for Apple Silicon and Intel, but it has not been tried on a real Mac yet.

**1. Install the compiler, and FLTK 1.3 with [Homebrew](https://brew.sh)**

```bash
xcode-select --install
brew install fltk@1.3
```

**2. Go to the folder with `buzunar.cpp` and `Makefile`, compile and run**

```bash
make
./buzunar
```

**Optional:** `make app` makes `Buzunar.app`, which you can move to the Applications folder. It works on the Mac where it was made, because it uses the FLTK installed there.

Shortcuts use **Cmd** in place of **Ctrl**. The data file is the same as on Linux, so you can copy it between them.

## Features

- Accounts and a register with a running balance, shown by month and year
- Income and expense categories with monthly budgets
- Reminders for upcoming bills and income, one-time or repeating, with a month calendar
- Income and expense report, and a yearly graph
- Reconciling with a bank statement
- English, Romanian and Russian interface, in **Settings > Language**
- Eight classic looks in **Settings > Look**: Windows 3.11, Windows 95, Windows XP, Mac OS 9, NeXTSTEP, KDE 2, GNOME 1 and CDE
- Everything can be made larger for laptops with a high-resolution screen
- Windows inside the main window that you can move, resize, maximize and minimize to icons

## Text and windows too small?

Buzunar picks a size for your screen when it starts. To change it, use **Settings > Size** (100% to 300%), or press **Ctrl +** and **Ctrl -**. The size is remembered. **Settings > Size > Automatic** goes back to the size for your screen.

## The register shows one month

The register opens on the current month. Use the arrows next to the month to go back or forward, or choose a month and a year. **(all months)** and **(all years)** show everything. The balance always counts all transactions, also the hidden ones.

## Data file

One record per line, with fields separated by `|`:

```
ACCOUNT | Checking | 1200.00
CATEGORY | Groceries | expense | 300.00
TXN | 2026-12-12 | Checking | | Corner Market | Groceries | -58.35 | | weekly shopping |
REMINDER | 2026-12-31 | monthly | Checking | Maple Apartments | Housing | -900.00 | 5 | Rent
```

The fields of a `TXN` line are date, account, number, payee, category, amount, cleared, memo and address. Money out is negative.

The fields of a `REMINDER` line are next date, repeat (`once`, `weekly`, `monthly`, `quarterly` or `yearly`), account, payee, category, amount, days before and memo.

Every change is saved at once, and the previous version is kept next to it with `.bak` added to the name. You can edit the file by hand; then choose **File > Reload from disk**.

The chosen language, look and size are stored in `~/.config/buzunar`.

## Limitations

- Reminders show only while Buzunar is open
- No bank downloads and no printing
- One currency, with no currency symbol shown
- To move money between accounts, enter it once in each account with the category `Transfer`

## Looks

![The eight looks](buzunar-looks.png)

An experiment: every look is drawn by code, from memory, without original artwork. The names belong to their owners; Buzunar is not connected with them.

## License

[MIT](LICENSE). You may use, change and share Buzunar, also in commercial work, if you keep the copyright notice. There is no warranty.

Buzunar uses the [FLTK](https://www.fltk.org) library, which has its own license.
