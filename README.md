# Buzunar
 
A small personal money manager for Linux with the look of Windows 3.11. *Buzunar* is Romanian for "pocket".
 
It is one C++ file, runs on the X Window System, and keeps all your data in one plain text file.
 
![Buzunar](buzunar-preview.png)
 
## Features
 
- Accounts and a register with a running balance
- Income and expense categories with monthly budgets
- Income and expense report, and a yearly graph
- Reconciling with a bank statement
- English, Romanian and Russian interface
- Windows inside the main window that you can move, resize, maximize and minimize to icons
 
## Build
 
Tested on Ubuntu 24.04.
 
```bash
sudo apt install g++ libfltk1.3-dev
g++ -O2 buzunar.cpp -o buzunar $(fltk-config --cxxflags --ldflags)
```
 
## Run
 
```bash
./buzunar                    # uses ~/buzunar/buzunar.txt
./buzunar path/to/file.txt   # uses your own file
```
 
If the file does not exist, Buzunar creates it.
 
## Data file
 
One record per line, with fields separated by `|`:
 
```
ACCOUNT | Checking | 1200.00
CATEGORY | Groceries | expense | 300.00
TXN | 2026-12-12 | Checking | | Corner Market | Groceries | -58.35 | | weekly shopping |
```
 
The fields of a `TXN` line are date, account, number, payee, category, amount, cleared, memo and address. Money out is negative.
 
Every change is saved at once, and the previous version is kept next to it with `.bak` added to the name. You can edit the file by hand; then choose **File > Reload from disk**.
 
The chosen language is stored in `~/.config/buzunar/language`.
 
## Limitations
 
- No bank downloads and no printing
- One currency, with no currency symbol shown
- To move money between accounts, enter it once in each account with the category `Transfer`
