// Buzunar - a Windows 3.11 style money manager for Linux (X Window System) and macOS
//
// Author:  Arvat Vladimir
// Linux:   sudo apt install g++ make libfltk1.3-dev
// macOS:   brew install fltk@1.3
// Build:   make
// Run:     ./buzunar [path/to/buzunar.txt]
// Default data file: ~/buzunar/buzunar.txt

#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_File_Chooser.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Tooltip.H>
#include <FL/Fl_RGB_Image.H>
#include <FL/Fl_Return_Button.H>
#include <FL/Fl_Table_Row.H>
#include <FL/Fl_Text_Display.H>
#include <FL/fl_ask.H>
#include <FL/fl_draw.H>
#include <FL/x.H>

#include <sys/stat.h>
#include <unistd.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using std::string;
using std::vector;
namespace fs = std::filesystem;
typedef long long Cents;
typedef std::runtime_error Error;

// --------------------------------------------------------------- languages
enum { EN, RO, RU };
static int lang = EN;

static const struct { const char *en, *ro, *ru; } TEXTS[] = {
    // menus
    {"&File", "&Fișier", "&Файл"},
    {"&New or open...", "&Nou sau deschide...", "&Создать или открыть..."},
    {"&Reload from disk", "&Reîncarcă de pe disc", "&Перечитать с диска"},
    {"&Backup copy...", "&Copie de rezervă...", "&Резервная копия..."},
    {"E&xit", "&Ieșire", "&Выход"},
    {"&Activities", "&Activități", "&Действия"},
    {"&Register", "&Registru", "&Журнал"},
    {"Re&concile", "Re&conciliere", "&Сверка"},
    {"&Lists", "&Liste", "&Списки"},
    {"&Accounts", "&Conturi", "&Счета"},
    {"&Categories and budget", "Categorii și &buget", "&Категории и бюджет"},
    {"&Reports", "&Rapoarte", "&Отчёты"},
    {"&Income and expense", "&Venituri și cheltuieli", "&Доходы и расходы"},
    {"&Graph", "&Grafic", "&График"},
    {"&Window", "F&ereastră", "&Окно"},
    {"&Cascade", "&Cascadă", "&Каскадом"},
    {"Close &all", "Închide &toate", "&Закрыть все"},
    {"Se&ttings", "Se&tări", "&Настройки"},
    {"Loo&k", "As&pect", "&Вид"},
    {"Si&ze", "Mă&rime", "&Размер"},
    {"&Larger", "Mai &mare", "&Крупнее"},
    {"&Smaller", "Mai mi&c", "&Мельче"},
    {"&Automatic", "&Automat", "&Автоматически"},
    {"Lan&guage", "Li&mbă", "&Язык"},
    {"&Help", "Aj&utor", "&Справка"},
    {"&About", "&Despre", "&О программе"},
    // windows, toolbar and buttons
    {"Accounts", "Conturi", "Счета"},
    {"Register", "Registru", "Журнал"},
    {"Reconcile", "Reconciliere", "Сверка"},
    {"Budget", "Buget", "Бюджет"},
    {"Report", "Raport", "Отчёт"},
    {"Graph", "Grafic", "График"},
    {"Categories and Budget", "Categorii și buget", "Категории и бюджет"},
    {"Income and Expense Report", "Raport de venituri și cheltuieli", "Отчёт о доходах и расходах"},
    {"Minimize", "Minimizează", "Свернуть"},
    {"Maximize", "Maximizează", "Развернуть"},
    {"Restore", "Restaurează", "Восстановить"},
    {"Record", "Salvează", "Записать"},
    {"Update", "Modifică", "Изменить"},
    {"Clear", "Golește", "Очистить"},
    {"Delete", "Șterge", "Удалить"},
    {"Add", "Adaugă", "Добавить"},
    {"Open", "Deschide", "Открыть"},
    {"Save", "Salvează", "Сохранить"},
    {"Show", "Arată", "Показать"},
    {"Save as text...", "Salvează ca text...", "Сохранить..."},
    {"Finish", "Finalizează", "Завершить"},
    {"Cancel", "Anulează", "Отмена"},
    {"Close", "Închide", "Закрыть"},
    // fields and columns
    {"Account:", "Cont:", "Счёт:"},
    {"Month:", "Luna:", "Месяц:"},
    {"(all months)", "(toate lunile)", "(все месяцы)"},
    {"(all years)", "(toți anii)", "(все годы)"},
    {"Shown: ", "Afișate: ", "Показано: "},
    {" of ", " din ", " из "},
    {"Find:", "Caută:", "Поиск:"},
    {"Date", "Data", "Дата"},
    {"Num", "Nr.", "Номер"},
    {"Payee", "Beneficiar / plătitor", "Получатель / плательщик"},
    {"Category", "Categorie", "Категория"},
    {"Payment", "Plată", "Расход"},
    {"Deposit", "Încasare", "Приход"},
    {"Payment (out)", "Plată (ieșire)", "Расход"},
    {"Deposit (in)", "Încasare (intrare)", "Приход"},
    {"Clr", "Ok", "Св."},
    {"Balance", "Sold", "Остаток"},
    {"Memo", "Notă", "Примечание"},
    {"Account", "Cont", "Счёт"},
    {"Opening", "Sold inițial", "Нач. остаток"},
    {"Name", "Nume", "Название"},
    {"Type", "Tip", "Тип"},
    {"Actual", "Realizat", "Факт"},
    {"Difference", "Diferență", "Разница"},
    {"Monthly budget", "Buget lunar", "Бюджет в месяц"},
    {"From", "De la", "С"},
    {"to", "până la", "по"},
    {"Amount", "Sumă", "Сумма"},
    {"Bank statement balance:", "Sold din extrasul bancar:", "Остаток по выписке:"},
    {"Click each item that appears on your bank statement:",
     "Faceți clic pe fiecare operațiune din extrasul bancar:",
     "Щёлкните каждую операцию, которая есть в банковской выписке:"},
    {"(none)", "(niciuna)", "(нет)"},
    {"income", "venit", "доход"},
    {"expense", "cheltuială", "расход"},
    {"transfer", "transfer", "перевод"},
    {"Ending balance: ", "Sold final: ", "Конечный остаток: "},
    {"Total: ", "Total: ", "Итого: "},
    {"Cleared: ", "Confirmat: ", "Сверено: "},
    {"     Difference: ", "     Diferență: ", "     Разница: "},
    {"Data file: ", "Fișier de date: ", "Файл данных: "},
    {"     Transactions: ", "     Tranzacții: ", "     Операций: "},
    // report and graph
    {"INCOME AND EXPENSE, ALL ACCOUNTS", "VENITURI ȘI CHELTUIELI, TOATE CONTURILE",
     "ДОХОДЫ И РАСХОДЫ, ВСЕ СЧЕТА"},
    {"INCOME", "VENITURI", "ДОХОДЫ"},
    {"EXPENSES", "CHELTUIELI", "РАСХОДЫ"},
    {"Total", "Total", "Итого"},
    {"NET", "NET", "РАЗНИЦА"},
    {"(no category)", "(fără categorie)", "(без категории)"},
    {"Income", "Venituri", "Доходы"},
    {"Expenses", "Cheltuieli", "Расходы"},
    {"January", "Ianuarie", "Январь"}, {"February", "Februarie", "Февраль"},
    {"March", "Martie", "Март"}, {"April", "Aprilie", "Апрель"}, {"May", "Mai", "Май"},
    {"June", "Iunie", "Июнь"}, {"July", "Iulie", "Июль"}, {"August", "August", "Август"},
    {"September", "Septembrie", "Сентябрь"}, {"October", "Octombrie", "Октябрь"},
    {"November", "Noiembrie", "Ноябрь"}, {"December", "Decembrie", "Декабрь"},
    {"Jan", "Ian", "Янв"}, {"Feb", "Feb", "Фев"}, {"Mar", "Mar", "Мар"}, {"Apr", "Apr", "Апр"},
    {"Jun", "Iun", "Июн"}, {"Jul", "Iul", "Июл"}, {"Aug", "Aug", "Авг"}, {"Sep", "Sep", "Сен"},
    {"Oct", "Oct", "Окт"}, {"Nov", "Noi", "Ноя"}, {"Dec", "Dec", "Дек"},
    // questions and messages
    {"Re&minders", "&Mementouri", "&Напоминания"},
    {"Reminders", "Mementouri", "Напомин."},
    {"Bill Reminders", "Mementouri de plată", "Напоминания о платежах"},
    {"Record now", "Înregistrează", "Провести"},
    {"Skip", "Omite", "Пропустить"},
    {"Status", "Stare", "Состояние"},
    {"Repeat", "Repetare", "Повтор"},
    {"Days before", "Zile înainte", "За сколько дней"},
    {"once", "o dată", "один раз"},
    {"weekly", "săptămânal", "раз в неделю"},
    {"monthly", "lunar", "раз в месяц"},
    {"quarterly", "trimestrial", "раз в квартал"},
    {"yearly", "anual", "раз в год"},
    {"Mo", "Lu", "Пн"}, {"Tu", "Ma", "Вт"}, {"We", "Mi", "Ср"}, {"Th", "Jo", "Чт"},
    {"Fr", "Vi", "Пт"}, {"Sa", "Sâ", "Сб"}, {"Su", "Du", "Вс"},
    {"Today", "Astăzi", "Сегодня"},
    {"Overdue: ", "Întârziat: ", "Просрочено: "},
    {"In ", "Peste ", "Через "},
    {" d.", " z.", " дн."},
    {"Due now or soon: ", "Scadente acum sau curând: ", "Сейчас или скоро: "},
    {"Next 30 days:", "Următoarele 30 de zile:", "Следующие 30 дней:"},
    {"Payments: ", "Plăți: ", "Расходы: "},
    {"Income: ", "Venituri: ", "Доходы: "},
    {"Skip without recording: ", "Omiteți fără înregistrare: ", "Пропустить без записи: "},
    {"Delete reminder: ", "Ștergeți mementoul: ", "Удалить напоминание: "},
    {"Select a reminder first.", "Selectați mai întâi un memento.", "Сначала выберите напоминание."},
    {"The amount must be more than zero.", "Suma trebuie să fie mai mare decât zero.",
     "Сумма должна быть больше нуля."},
    {"Days before must be a number from 0 to 365.", "Zile înainte: introduceți un număr de la 0 la 365.",
     "За сколько дней: введите число от 0 до 365."},
    {"unknown repeat: ", "repetare necunoscută: ", "неизвестный повтор: "},
    {"Delete ", "Ștergeți: ", "Удалить: "},
    {"Delete account ", "Ștergeți contul ", "Удалить счёт "},
    {"Delete category ", "Ștergeți categoria ", "Удалить категорию "},
    {"Replace ", "Înlocuiți fișierul ", "Заменить файл "},
    {"Money manager", "Evidența banilor", "Учёт денег"},
    {"Author: ", "Autor: ", "Автор: "},
    {"Account reconciled.", "Contul a fost reconciliat.", "Счёт сверен."},
    {"Save report", "Salvează raportul", "Сохранить отчёт"},
    {"Save a backup copy", "Salvează o copie de rezervă", "Сохранить резервную копию"},
    {"Open a ledger, or type a new name", "Deschideți un registru sau scrieți un nume nou",
     "Откройте файл или введите новое имя"},
    {"Not a valid amount: ", "Sumă incorectă: ", "Неверная сумма: "},
    {"Use at most 2 decimal places: ", "Folosiți cel mult 2 zecimale: ",
     "Не более 2 знаков после запятой: "},
    {"Amount is too large: ", "Suma este prea mare: ", "Слишком большая сумма: "},
    {"Date must be YYYY-MM-DD: ", "Data trebuie să fie AAAA-LL-ZZ: ", "Дата должна быть ГГГГ-ММ-ДД: "},
    {"Enter one positive amount: a payment or a deposit.",
     "Introduceți o singură sumă pozitivă: plată sau încasare.",
     "Введите одну положительную сумму: расход или приход."},
    {"Enter a payee.", "Introduceți beneficiarul sau plătitorul.", "Введите получателя или плательщика."},
    {"Select a transaction first.", "Selectați mai întâi o tranzacție.", "Сначала выберите операцию."},
    {"Select an account first.", "Selectați mai întâi un cont.", "Сначала выберите счёт."},
    {"Select a category first.", "Selectați mai întâi o categorie.", "Сначала выберите категорию."},
    {"Enter an account name.", "Introduceți numele contului.", "Введите название счёта."},
    {"That account already exists.", "Acest cont există deja.", "Такой счёт уже есть."},
    {"You need at least one account.", "Este necesar cel puțin un cont.", "Нужен хотя бы один счёт."},
    {"This account is in use, so it cannot be deleted.",
     "Contul este folosit, deci nu poate fi șters.", "Счёт используется, его нельзя удалить."},
    {"This category is in use, so it cannot be deleted.",
     "Categoria este folosită, deci nu poate fi ștearsă.", "Категория используется, её нельзя удалить."},
    {"Enter a name and a budget of zero or more.",
     "Introduceți un nume și un buget de cel puțin zero.",
     "Введите название и бюджет не меньше нуля."},
    {"Enter the balance from your bank statement.", "Introduceți soldul din extrasul bancar.",
     "Введите остаток из банковской выписки."},
    {"There is still a difference of ", "Mai există o diferență de ", "Осталась разница: "},
    {"The data file was changed by another program. Nothing was saved.\n"
     "Use File > Reload from disk, then try again.",
     "Fișierul de date a fost modificat de alt program. Nu s-a salvat nimic.\n"
     "Folosiți Fișier > Reîncarcă de pe disc, apoi încercați din nou.",
     "Файл данных изменён другой программой. Ничего не сохранено.\n"
     "Выберите Файл > Перечитать с диска и повторите."},
    {"The data file no longer exists.", "Fișierul de date nu mai există.", "Файла данных больше нет."},
    {"That is your ledger file. Choose another name.",
     "Acesta este fișierul dvs. de date. Alegeți alt nume.",
     "Это ваш файл данных. Выберите другое имя."},
    {"Cannot read ", "Nu se poate citi ", "Не удаётся прочитать "},
    {"Error while reading ", "Eroare la citirea ", "Ошибка при чтении "},
    {"Cannot write in ", "Nu se poate scrie în ", "Не удаётся записать в "},
    {"Could not write ", "Nu s-a putut scrie ", "Не удалось записать "},
    {"Cannot save: ", "Nu se poate salva: ", "Не удаётся сохранить: "},
    {"\nLine ", "\nLinia ", "\nСтрока "},
    {"duplicate account", "cont duplicat", "счёт повторяется"},
    {"duplicate category", "categorie duplicată", "категория повторяется"},
    {"type must be income, expense or transfer", "tipul trebuie să fie income, expense sau transfer",
     "тип должен быть income, expense или transfer"},
    {"cleared must be R or empty", "câmpul cleared trebuie să fie R sau gol",
     "поле cleared должно быть R или пустым"},
    {"unknown record or wrong number of fields", "înregistrare necunoscută sau număr greșit de câmpuri",
     "неизвестная запись или неверное число полей"},
    {"\nNo ACCOUNT line found.", "\nNu există nicio linie ACCOUNT.", "\nНет ни одной строки ACCOUNT."},
    {"\nUnknown account: ", "\nCont necunoscut: ", "\nНеизвестный счёт: "},
    // file dialog
    {"Show:", "Tip:", "Тип:"},
    {"Favorites", "Favorite", "Избранное"},
    {"Add to Favorites", "Adaugă la favorite", "Добавить в избранное"},
    {"Manage Favorites", "Gestionează favoritele", "Управление избранным"},
    {"Filename:", "Fișier:", "Имя файла:"},
    {"Preview", "Previzualizare", "Просмотр"},
    {"Show hidden files", "Arată fișierele ascunse", "Скрытые файлы"},
    {"New Directory?", "Dosar nou?", "Новая папка?"},
    {"Create a new directory.", "Creează un dosar nou.", "Создать папку."},
    {"My Computer", "Calculatorul meu", "Мой компьютер"},
    {"All Files (*)", "Toate fișierele (*)", "Все файлы (*)"},
    {"Custom Filter", "Filtru propriu", "Свой фильтр"},
};
// Names used in a new data file. They are data, so they are never translated.
static const char *STANDARD[] = {
    "Checking", "Salary", "Interest", "Other Income", "Groceries", "Housing", "Utilities",
    "Transport", "Health", "Dining", "Clothing", "Leisure", "Charity", "Other Expense", "Transfer"};

static const char *T(const char *en) {
    if (lang != EN)
        for (auto &t : TEXTS)
            if (!strcmp(t.en, en)) return lang == RO ? t.ro : t.ru;
    return en;
}

// The language and the look are kept in ~/.config/buzunar (plain text).
static fs::path config_file(const char *name) {
    const char *x = getenv("XDG_CONFIG_HOME"), *h = getenv("HOME");
    return (x && *x ? fs::path(x) : fs::path(h ? h : ".") / ".config") / "buzunar" / name;
}
static string read_config(const char *name) {
    string s;
    std::ifstream in(config_file(name));
    std::getline(in, s);
    return s;
}
static void write_config(const char *name, const string &value) {
    fs::create_directories(config_file(name).parent_path());
    std::ofstream o(config_file(name));
    o << value << '\n';
    o.close();
    if (!o) throw Error(T("Could not write ") + config_file(name).string());
}
static void load_language() {
    string s = read_config("language");
    if (s.empty())
        for (const char *v : {"LC_ALL", "LC_MESSAGES", "LANG"})
            if (const char *e = getenv(v)) if (*e) { s = e; break; }
    lang = s.compare(0, 2, "ro") == 0 ? RO : s.compare(0, 2, "ru") == 0 ? RU : EN;
}

// ------------------------------------------------------------- text helpers
static string trim(const string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    return a == string::npos ? "" : s.substr(a, s.find_last_not_of(" \t\r\n") - a + 1);
}

static string lower(const string &s) {
    string o(s.size() * 3 + 1, 0);
    o.resize(fl_utf_tolower((const unsigned char *)s.c_str(), (int)s.size(), &o[0]));
    return o;
}

// Accepts 1234.56, 1234,56, 1,234.56, 1.234,56 and 1 234,56.
static Cents parse_money(const string &text) {
    string s;
    for (size_t i = 0; i < text.size(); i++) {
        if (!text.compare(i, 2, "\xC2\xA0")) i++;                 // no-break space
        else if (!strchr(" \t\r\n", text[i])) s += text[i];
    }
    if (s.empty()) return 0;
    string bad = T("Not a valid amount: ") + s;
    bool neg = s[0] == '-';
    if (s[0] == '-' || s[0] == '+') s.erase(0, 1);
    size_t dot = s.rfind('.'), comma = s.rfind(','), dec = string::npos;
    if (dot != string::npos && comma != string::npos) dec = std::max(dot, comma);
    else if (dot != string::npos && s.find('.') == dot) dec = dot;
    else if (comma != string::npos && s.find(',') == comma && s.size() - comma <= 3) dec = comma;
    string whole = s.substr(0, dec), part = dec == string::npos ? "" : s.substr(dec + 1), digits;
    char group = 0;
    size_t run = 0;
    for (char c : whole) {
        if (c == '.' || c == ',') {
            if ((group && (c != group || run != 3)) || !run || run > 3 ||
                (dec != string::npos && c == s[dec])) throw Error(bad);
            group = c;
            run = 0;
        } else if (c >= '0' && c <= '9') { digits += c; run++; }
        else throw Error(bad);
    }
    if ((group && run != 3) || digits.size() + part.size() == 0 ||
        part.find_first_not_of("0123456789") != string::npos) throw Error(bad);
    if (part.size() > 2) throw Error(T("Use at most 2 decimal places: ") + s);
    if (digits.size() > 12) throw Error(T("Amount is too large: ") + s);
    part.resize(2, '0');
    Cents v = atoll((digits + part).c_str());
    return neg ? -v : v;
}

// The data file always uses 1234.56. The screen follows the language.
enum { FOR_FILE, FOR_EDIT, FOR_SCREEN };
static string money(Cents v, int how = FOR_SCREEN) {
    Cents a = v < 0 ? -v : v;
    string s = std::to_string(a / 100);
    const char *sep = lang == RO ? "." : lang == RU ? "\xC2\xA0" : ",";
    if (how == FOR_SCREEN) for (int i = (int)s.size() - 3; i > 0; i -= 3) s.insert(i, sep);
    char part[8];
    snprintf(part, sizeof part, "%c%02d", how == FOR_FILE || lang == EN ? '.' : ',', (int)(a % 100));
    return (v < 0 ? "-" : "") + s + part;
}

static int month_days(int y, int m) {
    static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return m == 2 && ((y % 4 == 0 && y % 100) || y % 400 == 0) ? 29 : d[m - 1];
}

static string ymd(int y, int m, int d) {
    char b[40];
    snprintf(b, sizeof b, "%04d-%02d-%02d", y, m, d);
    return b;
}

static string parse_date(const string &text) {
    string s = trim(text);
    bool ok = s.size() == 10 && s[4] == '-' && s[7] == '-';
    for (int i = 0; ok && i < 10; i++)
        if (i != 4 && i != 7 && (s[i] < '0' || s[i] > '9')) ok = false;
    if (ok) {
        int y = atoi(s.c_str()), m = atoi(s.c_str() + 5), d = atoi(s.c_str() + 8);
        ok = y >= 1 && m >= 1 && m <= 12 && d >= 1 && d <= month_days(y, m);
    }
    if (!ok) throw Error(T("Date must be YYYY-MM-DD: ") + s);
    return s;
}

static tm now() {
    time_t t = time(nullptr);
    return *localtime(&t);
}
static int this_year() { return now().tm_year + 1900; }
static string today() { tm t = now(); return ymd(t.tm_year + 1900, t.tm_mon + 1, t.tm_mday); }

// Days since 1970-01-01, and back.
static long day_number(const string &d) {
    tm t = {};
    t.tm_year = atoi(d.c_str()) - 1900;
    t.tm_mon = atoi(d.c_str() + 5) - 1;
    t.tm_mday = atoi(d.c_str() + 8);
    time_t v = timegm(&t);
    return long(v >= 0 ? v / 86400 : -((-v + 86399) / 86400));
}
static string date_from(long n) {
    time_t v = (time_t)n * 86400;
    tm t = *gmtime(&v);
    return ymd(t.tm_year + 1900, t.tm_mon + 1, t.tm_mday);
}

static const char *MONTHS[] = {"January", "February", "March", "April", "May", "June", "July",
                               "August", "September", "October", "November", "December"};

static string escape(const string &s) {
    string o;
    for (char c : s) {
        if (c == '\\') o += "\\\\";
        else if (c == '|') o += "\\|";
        else if (c == '\n') o += "\\n";
        else if (c != '\r') o += c;
    }
    return o;
}

static vector<string> split_fields(const string &line) {
    vector<string> f;
    string cur;
    for (size_t i = 0; i < line.size(); i++) {
        if (line[i] == '\\' && i + 1 < line.size()) {
            i++;
            cur += line[i] == 'n' ? '\n' : line[i];
        } else if (line[i] == '|') {
            f.push_back(trim(cur));
            cur.clear();
        } else cur += line[i];
    }
    f.push_back(trim(cur));
    return f;
}

// --------------------------------------------------------------- data layer
struct Txn {
    int id = 0;
    string date, account, num, payee, category;
    Cents amount = 0;
    bool cleared = false;
    string memo, address;
};
static const char *const REPEATS[] = {"once", "weekly", "monthly", "quarterly", "yearly"};
struct Reminder {
    int id = 0;
    string date, repeat;       // next due date
    int day = 0;               // wanted day of the month: a bill on the 31st is due on Feb 28
    string account, payee, category;
    Cents amount = 0;
    string memo;
    int notice = 3;            // days before the date when it starts to show as due

    string next(const string &d) const {
        if (repeat == "once") return "";
        string n;
        if (repeat == "weekly") n = date_from(day_number(d) + 7);
        else {
            int k = atoi(d.c_str()) * 12 + atoi(d.c_str() + 5) - 1 +
                    (repeat == "monthly" ? 1 : repeat == "quarterly" ? 3 : 12);
            n = ymd(k / 12, k % 12 + 1, std::min(day, month_days(k / 12, k % 12 + 1)));
        }
        return n.size() == 10 ? n : "";      // stop after the year 9999
    }
    template <class F> void each(const string &last, F f) const {
        for (string d = date; !d.empty() && d <= last; d = next(d)) f(d);
    }
};
static int parse_notice(const string &s) {
    if (s.empty() || s.size() > 3 || s.find_first_not_of("0123456789") != string::npos || atoi(s.c_str()) > 365)
        throw Error(T("Days before must be a number from 0 to 365."));
    return atoi(s.c_str());
}
struct Account { string name; Cents opening; };
struct Category { string name, kind; Cents budget; };
typedef std::map<string, Cents> Totals;

static const vector<string> HEADER = {
    "# Buzunar data file (UTF-8 plain text)",
    "# ACCOUNT  | name | opening balance",
    "# CATEGORY | name | income, expense or transfer | monthly budget",
    "# TXN | date | account | number | payee | category | amount | cleared | memo | address",
    "# REMINDER | next date | repeat | account | payee | category | amount | days before | memo",
    "# repeat: once, weekly, monthly, quarterly or yearly. 'monthly 31' means the last day of short months.",
    "# Money out is negative. Inside a field: \\| is a pipe, \\n a new line, \\\\ a backslash."};

struct Ledger {
    string path;
    vector<Account> accounts;
    vector<Category> categories;
    vector<Txn> txns;
    vector<Reminder> reminders;
    vector<string> comments;
    string stamp;

    static int next_id() { static int n = 0; return ++n; }

    static string file_stamp(const string &p) {
        struct stat s;
        if (stat(p.c_str(), &s)) return "";
        std::ostringstream o;
#ifdef __APPLE__
        const timespec &t = s.st_mtimespec;
#else
        const timespec &t = s.st_mtim;
#endif
        o << t.tv_sec << '.' << t.tv_nsec << ' ' << s.st_size << ' ' << s.st_ino;
        return o.str();
    }

    Account *account(const string &n) {
        for (auto &a : accounts) if (a.name == n) return &a;
        return nullptr;
    }
    Category *category(const string &n) {
        for (auto &c : categories) if (c.name == n) return &c;
        return nullptr;
    }
    Txn *txn(int id) {
        for (auto &t : txns) if (t.id == id) return &t;
        return nullptr;
    }

    Reminder *reminder(int id) {
        for (auto &r : reminders) if (r.id == id) return &r;
        return nullptr;
    }

    static Ledger open(const string &file) {
        Ledger l;
        l.path = fs::weakly_canonical(fs::absolute(file)).string();
        if (fs::exists(l.path)) { l.load(); return l; }
        for (size_t i = 0; i < std::size(STANDARD); i++) {
            string n = STANDARD[i];
            if (i == 0) l.accounts.push_back({n, 0});
            else l.categories.push_back({n, i <= 3 ? "income" : i + 1 < std::size(STANDARD) ? "expense" : "transfer", 0});
        }
        l.save();
        return l;
    }

    void load() {
        stamp = file_stamp(path);
        std::ifstream in(path);
        if (!in || !fs::is_regular_file(path)) throw Error(T("Cannot read ") + path);
        string line;
        for (int no = 1; std::getline(in, line); no++) {
            string s = trim(line);
            if (s.empty()) continue;
            if (s[0] == '#') {
                if (s == "# Pocket Ledger data file (UTF-8 plain text)") continue;   // old name
                if (std::find(HEADER.begin(), HEADER.end(), s) == HEADER.end()) comments.push_back(s);
                continue;
            }
            vector<string> p = split_fields(line);
            try {
                if (p[0] == "ACCOUNT" && p.size() == 3 && !p[1].empty()) {
                    if (account(p[1])) throw Error(T("duplicate account"));
                    accounts.push_back({p[1], parse_money(p[2])});
                } else if (p[0] == "CATEGORY" && p.size() == 4 && !p[1].empty()) {
                    if (category(p[1])) throw Error(T("duplicate category"));
                    if (p[2] != "income" && p[2] != "expense" && p[2] != "transfer")
                        throw Error(T("type must be income, expense or transfer"));
                    categories.push_back({p[1], p[2], parse_money(p[3])});
                } else if (p[0] == "TXN" && p.size() == 10) {
                    if (!p[7].empty() && p[7] != "R") throw Error(T("cleared must be R or empty"));
                    txns.push_back({next_id(), parse_date(p[1]), p[2], p[3], p[4], p[5],
                                    parse_money(p[6]), p[7] == "R", p[8], p[9]});
                } else if (p[0] == "REMINDER" && p.size() == 9) {
                    Reminder r;
                    r.id = next_id();
                    r.date = parse_date(p[1]);
                    r.day = atoi(r.date.c_str() + 8);
                    std::istringstream in(p[2]);
                    string rest;
                    int day;
                    in >> r.repeat;
                    if (std::find(std::begin(REPEATS), std::end(REPEATS), r.repeat) == std::end(REPEATS))
                        throw Error(T("unknown repeat: ") + p[2]);
                    if (in >> rest) {
                        day = atoi(rest.c_str());
                        if (day < r.day || day > 31) throw Error(T("unknown repeat: ") + p[2]);
                        r.day = day;
                    }
                    r.account = p[3];
                    r.payee = p[4];
                    r.category = p[5];
                    r.amount = parse_money(p[6]);
                    r.notice = parse_notice(p[7]);
                    r.memo = p[8];
                    reminders.push_back(r);
                } else throw Error(T("unknown record or wrong number of fields"));
            } catch (const Error &e) {
                throw Error(path + T("\nLine ") + std::to_string(no) + ": " + e.what());
            }
        }
        if (in.bad()) throw Error(T("Error while reading ") + path);
        if (accounts.empty()) throw Error(path + T("\nNo ACCOUNT line found."));
        for (auto &t : txns) {
            if (!account(t.account))
                throw Error(path + "\nTXN " + t.date + " " + t.payee + T("\nUnknown account: ") + t.account);
            if (!t.category.empty() && !category(t.category))
                categories.push_back({t.category, t.amount > 0 ? "income" : "expense", 0});
        }
        for (auto &r : reminders) {
            if (!account(r.account))
                throw Error(path + "\nREMINDER " + r.date + " " + r.payee + T("\nUnknown account: ") + r.account);
            if (!r.category.empty() && !category(r.category))
                categories.push_back({r.category, r.amount > 0 ? "income" : "expense", 0});
        }
        sort();
    }

    void sort() {
        std::stable_sort(reminders.begin(), reminders.end(),
                         [](const Reminder &a, const Reminder &b) { return a.date < b.date; });
        std::stable_sort(txns.begin(), txns.end(),
                         [](const Txn &a, const Txn &b) { return a.date < b.date; });
    }

    void save() {
        sort();
        std::ostringstream o;
        for (auto &h : HEADER) o << h << '\n';
        for (auto &c : comments) o << c << '\n';
        o << '\n';
        for (auto &a : accounts)
            o << "ACCOUNT | " << escape(a.name) << " | " << money(a.opening, FOR_FILE) << '\n';
        o << '\n';
        for (auto &c : categories)
            o << "CATEGORY | " << escape(c.name) << " | " << c.kind << " | "
              << money(c.budget, FOR_FILE) << '\n';
        o << '\n';
        for (auto &t : txns)
            o << "TXN | " << t.date << " | " << escape(t.account) << " | " << escape(t.num) << " | "
              << escape(t.payee) << " | " << escape(t.category) << " | " << money(t.amount, FOR_FILE)
              << " | " << (t.cleared ? "R" : "") << " | " << escape(t.memo) << " | "
              << escape(t.address) << '\n';
        if (!reminders.empty()) o << '\n';
        for (auto &r : reminders) {
            o << "REMINDER | " << r.date << " | " << r.repeat;
            if (r.repeat != "once" && r.repeat != "weekly" && r.day != atoi(r.date.c_str() + 8)) o << ' ' << r.day;
            o << " | " << escape(r.account) << " | " << escape(r.payee) << " | " << escape(r.category)
              << " | " << money(r.amount, FOR_FILE) << " | " << r.notice << " | " << escape(r.memo) << '\n';
        }
        string data = o.str();

        // Write a temporary file first, so a crash cannot damage the ledger.
        fs::path dir = fs::path(path).parent_path();
        fs::create_directories(dir);
        string tmp = (dir / ".ledger-XXXXXX").string();
        int fd = mkstemp(&tmp[0]);
        if (fd < 0) throw Error(T("Cannot write in ") + dir.string() + ": " + strerror(errno));
        bool ok = true;
        for (size_t done = 0; ok && done < data.size();) {
            ssize_t n = write(fd, data.data() + done, data.size() - done);
            if (n < 0 && errno == EINTR) continue;
            if (n <= 0) ok = false; else done += n;
        }
        struct stat st;
        if (ok && !stat(path.c_str(), &st)) ok = !fchmod(fd, st.st_mode & 07777);
        if (ok) ok = !fsync(fd);
        int err = errno;
        if (close(fd) && ok) { ok = false; err = errno; }
        try {
            if (!ok) throw Error(string(T("Cannot save: ")) + strerror(err));
            if (fs::exists(path))
                fs::copy_file(path, path + ".bak", fs::copy_options::overwrite_existing);
            fs::rename(tmp, path);
        } catch (...) {
            unlink(tmp.c_str());
            throw;
        }
        stamp = file_stamp(path);
    }

    Cents balance(const string &name, const string &upto = "9999-12-31") {
        Cents b = account(name)->opening;
        for (auto &t : txns) if (t.account == name && t.date <= upto) b += t.amount;
        return b;
    }

    // A refund lowers its expense category. Transfers are left out.
    void totals(const string &from, const string &to, Totals &income, Totals &expense) {
        for (auto &t : txns) {
            if (t.date < from || t.date > to) continue;
            Category *c = category(t.category);
            string kind = c ? c->kind : t.amount > 0 ? "income" : "expense";
            string name = c ? t.category : T("(no category)");
            if (kind == "income") income[name] += t.amount;
            else if (kind == "expense") expense[name] -= t.amount;
        }
    }
};

static Cents sum(const Totals &t) {
    Cents s = 0;
    for (auto &x : t) s += x.second;
    return s;
}

// ---------------------------------------------------------------- app state
static const Fl_Color NAVY = fl_rgb_color(0, 0, 128), DESKTOP = fl_rgb_color(32, 136, 240),
                      GREEN = fl_rgb_color(0, 128, 0),
                      RED = fl_rgb_color(190, 0, 0), STRIPE = fl_rgb_color(228, 240, 228);
// -------------------------------------------------------------------- size
// Sizes in this program are written for an ordinary screen. On a screen with
// many small pixels everything is made larger: 1 unit becomes "zoom" pixels.
static double zoom = 1;
static int px(double v) { return int(std::floor(v * zoom + .5)); }

// Drawing in units. Edges are rounded, so neighbours never leave a gap.
static void rectf(double x, double y, double w, double h) {
    if (w <= 0 || h <= 0) return;
    int X = px(x), Y = px(y);
    fl_rectf(X, Y, std::max(1, px(x + w) - X), std::max(1, px(y + h) - Y));
}
static void frame(double x, double y, double w, double h) {
    rectf(x, y, w, 1);
    rectf(x, y + h - 1, w, 1);
    rectf(x, y, 1, h);
    rectf(x + w - 1, y, 1, h);
}
static void write(const char *s, double x, double y, double w, double h, Fl_Align a) {
    fl_draw(s, px(x), px(y), px(w), px(h), a, nullptr, 0);
}

// ------------------------------------------------------------------- looks
// The windows, buttons and icons can imitate several old systems. All of it is
// drawn here by code; there are no original pictures or logos.
enum { WIN311, WIN95, WINXP, MAC9, NEXT, KDE2, GNOME1, CDE, NLOOKS };
enum { ICON_COLOR, ICON_SOFT, ICON_GREY };
static int look_id = WIN311;

struct Look {
    const char *name;
    uchar face[3];                               // buttons and window background
    Fl_Color desktop, accent, stripe;            // stripe: every second row of a list
    Fl_Color title[2], title_text;               // gradient from left to right, or top to bottom
    Fl_Color idle[2], idle_text;                 // the same for windows in the background
    Fl_Color menu;
    int icons, bar;                              // bar: height of the title bar, up to 24
    bool flat_tools;
};
static Fl_Color rgb(int c) { return fl_rgb_color(uchar(c >> 16), uchar(c >> 8), uchar(c)); }
static const Look LOOKS[NLOOKS] = {
    {"Windows 3.11", {192, 192, 192}, DESKTOP, NAVY, STRIPE, {NAVY, NAVY}, FL_WHITE,
     {rgb(0x808080), rgb(0x808080)}, FL_WHITE, FL_WHITE, ICON_COLOR, 18, false},
    {"Windows 95", {192, 192, 192}, rgb(0x008080), rgb(0x000080), FL_WHITE, {rgb(0x000080), rgb(0x000080)}, FL_WHITE,
     {rgb(0x808080), rgb(0x808080)}, rgb(0xC0C0C0), rgb(0xC0C0C0), ICON_COLOR, 18, false},
    {"Windows XP", {236, 233, 216}, rgb(0x3A6EA5), rgb(0x316AC5), rgb(0xF4F7FC), {rgb(0x3C8CF8), rgb(0x0050D8)}, FL_WHITE,
     {rgb(0xA8C0EC), rgb(0x7A96DF)}, rgb(0xE4ECFA), rgb(0xECE9D8), ICON_SOFT, 24, true},
    {"Mac OS 9", {221, 221, 221}, rgb(0x63639C), rgb(0x333399), rgb(0xF3F3FA), {rgb(0xCCCCCC), rgb(0xCCCCCC)}, FL_BLACK,
     {rgb(0xDDDDDD), rgb(0xDDDDDD)}, rgb(0x808080), rgb(0xDDDDDD), ICON_SOFT, 18, false},
    {"NeXTSTEP", {170, 170, 170}, rgb(0x555577), rgb(0x555555), rgb(0xEEEEEE), {FL_BLACK, FL_BLACK}, FL_WHITE,
     {rgb(0x7C7C7C), rgb(0x7C7C7C)}, FL_WHITE, rgb(0xAAAAAA), ICON_GREY, 20, false},
    {"KDE 2", {222, 222, 222}, rgb(0x3B6A93), rgb(0x0A5F89), rgb(0xEEF6FF), {rgb(0x0A5F89), rgb(0x86BBD8)}, FL_WHITE,
     {rgb(0x9A9A9A), rgb(0xCFCFCF)}, rgb(0xEEEEEE), rgb(0xDEDEDE), ICON_SOFT, 20, true},
    {"GNOME 1", {214, 214, 214}, rgb(0x356A6A), rgb(0x00009C), rgb(0xF0F0F0), {rgb(0x8A9CC8), rgb(0x4A5A8C)}, FL_WHITE,
     {rgb(0xC4C4C4), rgb(0x9A9A9A)}, rgb(0x505050), rgb(0xD6D6D6), ICON_SOFT, 20, true},
    {"CDE / Motif", {174, 178, 195}, rgb(0x5D7A8C), rgb(0x3F5F8F), rgb(0xE8EAF0), {rgb(0xB24D7A), rgb(0xB24D7A)}, FL_WHITE,
     {rgb(0x9397A5), rgb(0x9397A5)}, FL_BLACK, rgb(0xAEB2C3), ICON_COLOR, 20, false},
};
static const Look &look() { return LOOKS[look_id]; }

static void gradient(double x, double y, double w, double h, Fl_Color a, Fl_Color b, bool down) {
    const int X = px(x), Y = px(y), W = px(x + w) - X, H = px(y + h) - Y, n = down ? H : W;
    for (int i = 0; i < n; i++) {
        fl_color(fl_color_average(b, a, float(i) / std::max(1, n - 1)));
        if (down) fl_rectf(X, Y + i, W, 1); else fl_rectf(X + i, Y, 1, H);
    }
}
// Two edge lines: light from the top left, or the opposite when sunken.
static void bevel(double x, double y, double w, double h, Fl_Color light, Fl_Color dark, int width = 1) {
    for (int i = 0; i < width; i++, x++, y++, w -= 2, h -= 2) {
        fl_color(light);
        rectf(x, y, w, 1);
        rectf(x, y, 1, h);
        fl_color(dark);
        rectf(x, y + h - 1, w, 1);
        rectf(x + w - 1, y, 1, h);
    }
}
static void round_border(double x, double y, double w, double h, Fl_Color c) {
    fl_color(c);
    rectf(x + 2, y, w - 4, 1);
    rectf(x + 2, y + h - 1, w - 4, 1);
    rectf(x, y + 2, 1, h - 4);
    rectf(x + w - 1, y + 2, 1, h - 4);
    for (int i : {0, 1})
        for (int j : {0, 1}) rectf(i ? x + w - 2 : x + 1, j ? y + h - 2 : y + 1, 1, 1);
}

// The plain grey boxes of Windows 3.11, Windows 95, NeXTSTEP and GNOME 1. FLTK
// draws them itself, but its lines stay one pixel thin when all else is larger.
static bool classic() { return look_id == WIN311 || look_id == WIN95 || look_id == NEXT || look_id == GNOME1; }
static void classic_edge(double x, double y, double w, double h, bool down) {
    auto grey = [](int n) { return fl_gray_ramp(n); };      // 0 is black, 23 is white
    bevel(x, y, w, h, grey(down ? 12 : 22), grey(down ? 22 : 0));
    bevel(x + 1, y + 1, w - 2, h - 2, grey(down ? 0 : 19), grey(down ? 15 : 12));
}

// Replacements for the FLTK boxes that draw buttons, fields and headings.
static void mac_box(double x, double y, double w, double h, Fl_Color c, bool down) {
    fl_color(down ? fl_color_average(FL_BLACK, c, .35f) : c);
    rectf(x + 1, y + 1, w - 2, h - 2);
    bevel(x + 1, y + 1, w - 2, h - 2, down ? rgb(0x666666) : FL_WHITE, down ? rgb(0xBBBBBB) : rgb(0x999999));
    round_border(x, y, w, h, FL_BLACK);
}
// A sunken edge around a black line, as around Mac OS 9 fields and lists.
static void mac_edge(double x, double y, double w, double h) {
    bevel(x, y, w, h, rgb(0xAAAAAA), FL_WHITE);
    fl_color(FL_BLACK);
    frame(x + 1, y + 1, w - 2, h - 2);
}
static void up_box(double x, double y, double w, double h, Fl_Color c) {
    Fl_Color light = fl_color_average(FL_WHITE, c, .7f), dark = fl_color_average(FL_BLACK, c, .4f);
    if (w < 6 || h < 6) { fl_color(c); rectf(x, y, w, h); return; }
    if (classic()) { fl_color(c); rectf(x, y, w, h); return classic_edge(x, y, w, h, false); }
    if (look_id == CDE) {
        fl_color(c);
        rectf(x, y, w, h);
        bevel(x, y, w, h, light, dark, 2);
        return;
    }
    if (look_id == MAC9) return mac_box(x, y, w, h, c, false);
    gradient(x + 1, y + 1, w - 2, h - 2, fl_color_average(FL_WHITE, c, .9f), fl_color_average(FL_BLACK, c, .06f), true);
    round_border(x, y, w, h, look_id == WINXP ? rgb(0x003C74) : dark);
}
static void down_box(double x, double y, double w, double h, Fl_Color c) {
    if (look_id == MAC9 && c == FL_GRAY) return mac_box(x, y, w, h, c, true);      // a pressed button
    fl_color(c);
    rectf(x, y, w, h);
    if (classic()) classic_edge(x, y, w, h, true);
    else if (look_id == CDE) bevel(x, y, w, h, fl_color_average(FL_BLACK, FL_GRAY, .4f), fl_color_average(FL_WHITE, FL_GRAY, .7f), 2);
    else if (look_id == MAC9) mac_edge(x, y, w, h);
    else { fl_color(look_id == WINXP ? rgb(0x7F9DB9) : rgb(0x808080)); frame(x, y, w, h); }
}
static void down_frame(double x, double y, double w, double h, Fl_Color) {
    if (classic()) return classic_edge(x, y, w, h, true);
    if (look_id == MAC9) return mac_edge(x, y, w, h);
    fl_color(look_id == WINXP ? rgb(0x7F9DB9) : rgb(0x808080));
    frame(x, y, w, h);
    fl_color(FL_WHITE);
    frame(x + 1, y + 1, w - 2, h - 2);
}
static void thin_up_box(double x, double y, double w, double h, Fl_Color c) {
    fl_color(c);
    rectf(x, y, w, h);
    bevel(x, y, w, h, fl_color_average(FL_WHITE, c, .7f), fl_color_average(FL_BLACK, c, .25f));
}

// FLTK passes pixels; the functions above work in units.
typedef void Box_In_Units(double, double, double, double, Fl_Color);
template <Box_In_Units *F> static void in_units(int x, int y, int w, int h, Fl_Color c) {
    F(x / zoom, y / zoom, w / zoom, h / zoom, c);
}

static void apply_look() {
    struct Box { Fl_Boxtype type; Fl_Box_Draw_F *ours, *fltk; int dx, dy, dw, dh; };
    static Box boxes[] = {{FL_UP_BOX, in_units<up_box>, nullptr, 0, 0, 0, 0},
                          {FL_DOWN_BOX, in_units<down_box>, nullptr, 0, 0, 0, 0},
                          {FL_DOWN_FRAME, in_units<down_frame>, nullptr, 0, 0, 0, 0},
                          {FL_THIN_UP_BOX, in_units<thin_up_box>, nullptr, 0, 0, 0, 0}};
    bool ours = !classic() || zoom > 1;
    for (auto &b : boxes) {
        if (!b.fltk)
            b = {b.type, b.ours, Fl::get_boxtype(b.type), Fl::box_dx(b.type), Fl::box_dy(b.type),
                 Fl::box_dw(b.type), Fl::box_dh(b.type)};
        Fl::set_boxtype(b.type, ours ? b.ours : b.fltk, uchar(px(b.dx)), uchar(px(b.dy)), uchar(px(b.dw)), uchar(px(b.dh)));
    }
    const Look &l = look();
    Fl::background(l.face[0], l.face[1], l.face[2]);
    uchar r, g, b;
    Fl::get_color(l.accent, r, g, b);
    Fl::set_color(FL_SELECTION_COLOR, r, g, b);
}

static Ledger led;
static string cur_acct;     // the account shown in all windows
static int show_year = this_year(), show_month = now().tm_mon + 1;     // in the register; 0 shows all

struct Child;
static vector<Child *> wins;
static Child *active_child = nullptr;
static Fl_Window *desk;
static Fl_Double_Window *root;
static Fl_Box *status;

static void refresh_all();
static void bring_to_front(Child *c);
enum { ACCOUNTS, REGISTER, REMINDERS, RECONCILE, BUDGET, REPORT, GRAPH, NWIN };
static void open_window(int which);
static void layout_icons();
static void activate_next();

// FLTK gives '@' (and '&' in menus) a special meaning in labels.
static string lbl(const string &s, bool menu = false) {
    string o;
    for (char c : s) {
        o += c;
        if (c == '@' || (menu && c == '&')) o += c;
    }
    return o;
}

static void error(const string &m);

// Apply a change and save it. Returns true once it is on disk.
static bool commit(const std::function<void()> &change) {
    if (Ledger::file_stamp(led.path) != led.stamp) {
        error(T("The data file was changed by another program. Nothing was saved.\n"
                "Use File > Reload from disk, then try again."));
        return false;
    }
    Ledger before = led;
    string before_acct = cur_acct;
    change();
    try {
        led.save();
    } catch (const std::exception &e) {
        led = before;
        cur_acct = before_acct;
        error(e.what());
        refresh_all();
        return false;
    }
    refresh_all();
    return true;
}

// Run an action and show any Error as a message box.
static void on(Fl_Widget *w, std::function<void()> f) {
    w->callback([](Fl_Widget *, void *p) {
        try { (*(std::function<void()> *)p)(); }
        catch (const std::exception &e) { error(e.what()); }
    }, new std::function<void()>(std::move(f)));
}

// Makes a finished window larger, with everything in it.
static void enlarge(Fl_Double_Window &win) {
    struct Place { Fl_Widget *w; int x, y, W, H; };
    vector<Place> all;
    std::function<void(Fl_Group *)> collect = [&](Fl_Group *g) {
        for (int i = 0; i < g->children(); i++) {
            Fl_Widget *c = g->child(i);
            all.push_back({c, c->x(), c->y(), c->w(), c->h()});
            if (c->as_group()) collect(c->as_group());
        }
    };
    collect(&win);
    win.size(px(win.w()), px(win.h()));
    for (auto &p : all) p.w->resize(px(p.x), px(p.y), px(p.x + p.W) - px(p.x), px(p.y + p.H) - px(p.y));
    win.init_sizes();
    win.position(root->x() + (root->w() - win.w()) / 2, root->y() + (root->h() - win.h()) / 2);
}

// A message with one or two buttons. Returns true for the first one.
static bool message(const string &text, const char *yes, const char *no = nullptr) {
    Fl_Group::current(nullptr);
    fl_font(FL_HELVETICA, FL_NORMAL_SIZE);
    int w = px(420), h = 0;
    fl_measure(text.c_str(), w, h, 0);
    const int W = std::max(px(260), w + px(40)), H = h + px(76), B = px(26);
    Fl_Double_Window win(W, H, "Buzunar");
    Fl_Box box(px(20), px(16), W - px(40), h + px(4));
    box.copy_label(lbl(text).c_str());
    box.align(FL_ALIGN_LEFT | FL_ALIGN_TOP | FL_ALIGN_INSIDE | FL_ALIGN_WRAP);
    const int left = no ? W - px(222) : (W - px(100)) / 2;
    Fl_Return_Button ok(left, H - px(40), px(100), B, yes);
    Fl_Button cancel(left + px(108), H - px(40), px(94), B, no);
    if (!no) cancel.hide();
    win.end();
    bool answer = false;
    on(&ok, [&] { answer = true; win.hide(); });
    on(&cancel, [&] { win.hide(); });
    win.position(root->x() + (root->w() - W) / 2, root->y() + (root->h() - H) / 2);
    win.set_modal();
    win.show();
    ok.take_focus();
    while (win.shown()) Fl::wait();
    return answer;
}
static void error(const string &m) { message(m, T("Close")); }
static bool confirm(const string &m) { return message(m, "OK", T("Cancel")); }

// ------------------------------------------------------------------ widgets
struct Choice : Fl_Choice {
    vector<string> names, labels;
    vector<Fl_Menu_Item> items;
    Choice(int x, int y, int w, int h, const char *l = nullptr) : Fl_Choice(x, y, w, h, l) {}
    void set(const vector<string> &n) {
        if (n == names) return;
        string cur = get();
        names = n;
        labels.clear();
        for (auto &s : names) labels.push_back(s.empty() ? T("(none)") : lbl(s, true));
        items.assign(names.size() + 1, Fl_Menu_Item());
        memset((void *)items.data(), 0, items.size() * sizeof(Fl_Menu_Item));
        for (size_t i = 0; i < names.size(); i++) {
            items[i].text = labels[i].c_str();
            items[i].labelsize_ = FL_NORMAL_SIZE;
        }
        menu(items.data());
        pick(cur);
    }
    string get() const { return value() < 0 || value() >= (int)names.size() ? "" : names[value()]; }
    void pick(const string &s) {
        auto i = std::find(names.begin(), names.end(), s);
        value(i == names.end() ? (names.empty() ? -1 : 0) : int(i - names.begin()));
        redraw();
    }
};

struct Column { const char *title; int width; Fl_Align align; };

struct Table : Fl_Table_Row {
    struct Row { vector<string> cells; int id = 0; Fl_Color color = FL_BLACK; bool bold = false; };
    vector<Column> columns;
    vector<Row> data;
    int flex, selected = -1;
    bool stripes = false;
    std::function<void(int)> click, twice;

    Table(int x, int y, int w, int h, vector<Column> c, int flex)
        : Fl_Table_Row(x, y, w, h), columns(std::move(c)), flex(flex) {
        end();
        type(SELECT_SINGLE);
        box(FL_DOWN_FRAME);     // a filled box would hide the scrollbar
        color(FL_WHITE);
        cols((int)columns.size());
        col_header(1);
        col_header_height(px(22));
        when(FL_WHEN_RELEASE);
        fit();
        on(this, [this] {
            if (Fl::event() != FL_RELEASE) return;      // FLTK also calls this on press
            if (callback_context() != CONTEXT_CELL || callback_row() >= (int)data.size()) return;
            selected = callback_row();
            bool dbl = Fl::event_clicks() > 0;
            if (dbl && twice) twice(selected);
            else if (click) click(selected);
        });
    }
    void fit() {
        int rest = w() - px(22);
        for (int i = 0; i < (int)columns.size(); i++)
            if (i != flex) { col_width(i, px(columns[i].width)); rest -= px(columns[i].width); }
        col_width(flex, std::max(px(60), rest));
    }
    void resize(int x, int y, int w, int h) override { Fl_Table_Row::resize(x, y, w, h); fit(); }
    void set(vector<Row> d, bool to_end = false) {
        int keep = selected >= 0 && selected < (int)data.size() ? data[selected].id : 0;
        data = std::move(d);
        rows((int)data.size());
        row_height_all(px(21));
        unselect();
        for (int i = 0; keep && i < (int)data.size(); i++)
            if (data[i].id == keep) { selected = i; select_row(i); }
        if (to_end && selected < 0 && !data.empty()) row_position((int)data.size() - 1);
        redraw();
    }
    void unselect() { selected = -1; select_all_rows(0); redraw(); }
    void draw() override {      // in a long list the handle must not get too small to grab
        if (vscrollbar->slider_size() < .1f) vscrollbar->slider_size(.1);
        Fl_Table_Row::draw();
    }
    int handle(int e) override {
        if (e == FL_MOUSEWHEEL && Fl::event_dy() && vscrollbar->visible()) {      // three rows at a time
            double to = vscrollbar->value() + Fl::event_dy() * 3 * px(21);
            vscrollbar->Fl_Slider::value(vscrollbar->clamp(to));
            vscrollbar->do_callback();
            return 1;
        }
        return Fl_Table_Row::handle(e);
    }
    void draw_cell(TableContext c, int R, int C, int X, int Y, int W, int H) override {
        if (c == CONTEXT_COL_HEADER) {
            fl_push_clip(X, Y, W, H);
            fl_draw_box(FL_THIN_UP_BOX, X, Y, W, H, FL_GRAY);
            fl_font(FL_HELVETICA_BOLD, FL_NORMAL_SIZE);
            fl_color(FL_BLACK);
            fl_draw(T(columns[C].title), X + px(4), Y, W - px(8), H, columns[C].align, nullptr, 0);
            fl_pop_clip();
        } else if (c == CONTEXT_CELL && R < (int)data.size()) {
            bool sel = row_selected(R);
            fl_push_clip(X, Y, W, H);
            fl_color(sel ? look().accent : stripes && R % 2 ? look().stripe : FL_WHITE);
            fl_rectf(X, Y, W, H);
            fl_color(fl_rgb_color(192, 192, 192));
            fl_line(X + W - 1, Y, X + W - 1, Y + H);
            fl_font(data[R].bold ? FL_HELVETICA_BOLD : FL_HELVETICA, FL_NORMAL_SIZE);
            fl_color(sel ? FL_WHITE : data[R].color);
            if (C < (int)data[R].cells.size())
                fl_draw(data[R].cells[C].c_str(), X + px(4), Y, W - px(8), H, columns[C].align, nullptr, 0);
            fl_pop_clip();
        }
    }
};

// A window inside the main window, as in Windows 3.x.
enum { MOVE_X = 1, MOVE_Y = 2, GROW_X = 4, GROW_Y = 8 };

struct Child : Fl_Double_Window {
    struct Anchor { Fl_Widget *w; int how, x, y, W, H; };
    vector<Anchor> anchors;
    string caption;
    int w0, h0, mode = 0, dx = 0, dy = 0;
    int nx = 0, ny = 0, nw = 0, nh = 0;
    bool maximized = false, minimized = false;
    int which = 0, pressed = 0;      // pressed: title bar button held down
    bool inside = false;

    Child(const char *t, int W, int H) : Fl_Double_Window(0, 0, W, H), caption(T(t)), w0(W), h0(H) {
        box(FL_FLAT_BOX);
        resizable(nullptr);
    }
    virtual void refresh() = 0;

    template <class T> T *put(T *w, int how = 0) {
        anchors.push_back({w, how, w->x(), w->y(), w->w(), w->h()});
        return w;
    }
    Fl_Button *button(int x, int y, int w, const char *t, std::function<void()> f, int how = 0) {
        auto b = put(new Fl_Button(x, y, w, 26, *t == '@' ? t : T(t)), how);
        b->labelfont(FL_HELVETICA_BOLD);
        on(b, std::move(f));
        return b;
    }
    Fl_Input *input(int x, int y, int w, const char *t, int how = 0, Fl_Align a = FL_ALIGN_LEFT) {
        auto i = put(new Fl_Input(x, y, w, 24, T(t)), how);
        i->align(a);
        return i;
    }
    Fl_Box *text(int x, int y, int w, int h, const char *t, int how = 0,
                 Fl_Align a = FL_ALIGN_LEFT, bool bold = false) {
        auto b = put(new Fl_Box(x, y, w, h, T(t)), how);
        b->align(a | FL_ALIGN_INSIDE);
        if (bold) b->labelfont(FL_HELVETICA_BOLD);
        return b;
    }
    Choice *account_picker() {
        auto c = put(new Choice(75, 36, 170, 24, T("Account:")));
        on(c, [c] { cur_acct = c->get(); refresh_all(); });
        return c;
    }
    static void sync(Choice *c) {
        vector<string> n;
        for (auto &a : led.accounts) n.push_back(a.name);
        c->set(n);
        c->pick(cur_acct);
    }
    static vector<string> category_names() {
        vector<string> n{""};
        for (auto &c : led.categories) n.push_back(c.name);
        return n;
    }

    // The widgets are placed in units; this turns them into pixels.
    void to_pixels() {
        for (auto &a : anchors) {
            int X = px(a.x), Y = px(a.y);
            a = {a.w, a.how, X, Y, px(a.x + a.W) - X, px(a.y + a.H) - Y};
        }
        w0 = px(w0);
        h0 = px(h0);
        resize(x(), y(), w0, h0);
    }
    void resize(int X, int Y, int W, int H) override {
        Fl_Double_Window::resize(X, Y, W, H);
        int ex = W - w0, ey = H - h0;
        for (auto &a : anchors)
            a.w->resize(a.x + (a.how & MOVE_X ? ex : 0), a.y + (a.how & MOVE_Y ? ey : 0),
                        a.W + (a.how & GROW_X ? ex : 0), a.H + (a.how & GROW_Y ? ey : 0));
        redraw();
    }
    void maximize() {
        if (!maximized) { nx = x(); ny = y(); nw = w(); nh = h(); }
        maximized = !maximized;
        if (maximized) resize(0, 0, std::max(w0, desk->w()), std::max(h0, desk->h()));
        else resize(nx, ny, nw, nh);
    }
    void close() { hide(); minimized = false; activate_next(); }
    void minimize() { hide(); minimized = true; layout_icons(); activate_next(); }

    // Title bar buttons. Their places and shapes depend on the look.
    enum { NONE, CONTROL, MINIMIZE, MAXIMIZE };
    struct Spot { double x, y, size; };
    Spot spot(int b) const {
        const double r = w() / zoom;
        switch (look_id) {
            case WIN311: case CDE: {
                const double s = look_id == CDE ? 20 : 18;
                return {b == CONTROL ? 4 : b == MINIMIZE ? r - 5 - 2 * s : r - 4 - s, 4, s};
            }
            case MAC9: return {b == CONTROL ? 9 : b == MAXIMIZE ? r - 39 : r - 22, 6, 13};
            case NEXT: if (b == MAXIMIZE) return {0, 0, 0};             // double click on the title
                return {b == MINIMIZE ? 7 : r - 22, 6, 15};
            case WINXP: return {b == CONTROL ? r - 25 : b == MAXIMIZE ? r - 47 : r - 69, 4, 20};
            case WIN95: return {b == CONTROL ? r - 21 : b == MAXIMIZE ? r - 38 : r - 53, 6, 15};
            default: return {b == CONTROL ? r - 22 : b == MAXIMIZE ? r - 40 : r - 58, 6, 16};
        }
    }
    int title_end() const { return look().bar + 6; }
    int button_at(double ex, double ey) const {
        for (int b : {CONTROL, MINIMIZE, MAXIMIZE}) {
            Spot s = spot(b);
            if (ex >= s.x && ex < s.x + s.size && ey >= s.y && ey < s.y + s.size) return b;
        }
        return NONE;
    }
    // The signs on the buttons, inside a square of the given size.
    void sign(int b, double x, double y, int size, Fl_Color c) const {
        fl_color(c);
        if (b == CONTROL) {
            for (int i = 0; i < size; i++) {
                rectf(x + i, y + i, 2, 1);
                rectf(x + size - 1 - i, y + i, 2, 1);
            }
        } else if (b == MINIMIZE) rectf(x, y + size - 2, size - 2, 2);
        else if (maximized) {
            frame(x + 2, y, size - 2, size - 3);
            rectf(x + 2, y, size - 2, 2);
            rectf(x, y + 3, size - 2, size - 3);
            Fl_Color hole = look_id == WINXP ? look().title[1] : FL_GRAY;
            fl_color(hole);
            rectf(x + 1, y + 5, size - 4, size - 6);
        } else { frame(x, y, size, size); rectf(x, y, size, 2); }
    }
    void draw_button(int b) const {
        const Fl_Color grey = FL_GRAY, dark = fl_color_average(FL_BLACK, FL_GRAY, .4f);
        Spot s = spot(b);
        if (!s.size) return;
        const double X = s.x, Y = s.y, S = s.size;
        bool down = pressed == b && inside;
        switch (look_id) {
        case WIN311:
            fl_color(b == CONTROL && down ? FL_BLACK : grey);
            rectf(X, Y, 18, 18);
            if (b == CONTROL) {              // flat box with a small white bar and its shadow
                fl_color(dark);
                rectf(X + 6, Y + 8, 8, 3);
                fl_color(down ? FL_WHITE : FL_BLACK);
                rectf(X + 5, Y + 7, 8, 3);
                fl_color(down ? FL_BLACK : FL_WHITE);
                rectf(X + 6, Y + 8, 6, 1);
                return;
            }
            if (down) bevel(X, Y, 18, 18, dark, grey);
            else {
                bevel(X, Y, 18, 18, FL_WHITE, dark);
                rectf(X + 1, Y + 16, 16, 1);
                rectf(X + 16, Y + 1, 1, 16);
            }
            {
                fl_color(FL_BLACK);
                const double cx = X + 8 + down, cy = Y + down;
                auto up = [&](int y) { for (int i = 0; i < 4; i++) rectf(cx - i, cy + y + i, 2 * i + 1, 1); };
                auto dn = [&](int y) { for (int i = 0; i < 4; i++) rectf(cx - 3 + i, cy + y + i, 7 - 2 * i, 1); };
                if (b == MINIMIZE) dn(7);
                else if (!maximized) up(7);
                else { up(3); dn(10); }
            }
            return;
        case WINXP: {
            Fl_Color c = b == CONTROL ? rgb(0xD8492C) : rgb(0x3C72E8);
            if (active_child != this) c = fl_color_average(c, look().idle[1], .5f);
            gradient(X + 1, Y + 1, S - 2, S - 2, fl_color_average(FL_WHITE, c, down ? .1f : .45f), c, true);
            round_border(X, Y, S, S, FL_WHITE);
            sign(b, X + (b == CONTROL ? 5 : 6), Y + 5, 9, FL_WHITE);
            return;
        }
        case MAC9:
            if (active_child != this) return;
            fl_color(look().title[0]);
            rectf(X - 2, Y - 1, S + 4, S + 2);
            bevel(X, Y, S, S, rgb(0x888888), FL_WHITE);
            gradient(X + 2, Y + 2, S - 4, S - 4, down ? rgb(0x666666) : rgb(0xAAAAAA), down ? rgb(0x999999) : rgb(0xF4F4F4), true);
            fl_color(rgb(0x222222));
            frame(X + 1, Y + 1, S - 2, S - 2);
            if (b == MAXIMIZE) frame(X + 1, Y + 1, 7, 7);
            if (b == MINIMIZE) { rectf(X + 1, Y + 5, S - 2, 1); rectf(X + 1, Y + 7, S - 2, 1); }
            return;
        case CDE:
            fl_color(active_child == this ? look().title[0] : look().idle[0]);
            rectf(X, Y, S, S);
            {
                Fl_Color l = fl_color_average(FL_WHITE, look().title[0], .6f), d = fl_color_average(FL_BLACK, look().title[0], .5f);
                if (active_child != this) { l = FL_WHITE; d = dark; }
                bevel(X, Y, S, S, down ? d : l, down ? l : d);
                if (b == CONTROL) bevel(X + 5, Y + 8, 10, 4, l, d);
                else if (b == MINIMIZE) bevel(X + 8, Y + 8, 4, 4, l, d);
                else bevel(X + 5, Y + 5, 10, 10, maximized ? d : l, maximized ? l : d);
            }
            return;
        default:                              // Windows 95, NeXTSTEP, KDE 2 and GNOME 1
            fl_color(grey);
            rectf(X, Y, S, S);
            bevel(X, Y, S, S, down ? dark : FL_WHITE, down ? FL_WHITE : look_id == KDE2 ? dark : FL_BLACK);
            if (look_id == NEXT && b == MINIMIZE) {
                fl_color(FL_BLACK);
                frame(X + 4, Y + 4, 7, 7);
                rectf(X + 4, Y + 4, 7, 2);
            } else sign(b, X + (S - 8) / 2 + down, Y + (S - 8) / 2 + down, 8, FL_BLACK);
        }
    }
    void draw_title() const {
        const Look &l = look();
        const bool active = active_child == this;
        const Fl_Color *c = active ? l.title : l.idle;
        const double W = w() / zoom, HH = h() / zoom, H = l.bar;
        // the window frame
        fl_color(FL_BLACK);
        if (look_id == WINXP) {
            fl_color(c[1]);
            for (int i = 0; i < 3; i++) frame(i, i, W - 2 * i, HH - 2 * i);
        } else if (look_id == MAC9) { frame(0, 0, W, HH); bevel(1, 1, W - 2, HH - 2, FL_WHITE, rgb(0x888888)); }
        else if (look_id == CDE) bevel(0, 0, W, HH, FL_WHITE, fl_color_average(FL_BLACK, FL_GRAY, .5f), 2);
        else if (look_id == KDE2) { frame(0, 0, W, HH); bevel(1, 1, W - 2, HH - 2, FL_WHITE, rgb(0x808080)); }
        else classic_edge(0, 0, W, HH, false);
        // the title bar
        double x = 4, y = 4, bw = W - 8, text_x = 26, text_w = W - 71;
        Fl_Align align = FL_ALIGN_CENTER;
        switch (look_id) {
            case WIN311: fl_color(FL_BLACK); rectf(3, 3, W - 6, 20); x = 23; bw = W - 65; break;
            case WINXP: gradient(0, 0, W, 28, c[0], c[1], true); text_x = 10; text_w = W - 85; align = FL_ALIGN_LEFT; break;
            case MAC9:
                fl_color(c[0]);
                rectf(2, 2, W - 4, 22);
                fl_color(active ? rgb(0x555555) : rgb(0xAAAAAA));
                rectf(1, 24, W - 2, 1);
                if (active)                  // ridges
                    for (int i = 0; i < 6; i++) {
                        fl_color(FL_WHITE);
                        rectf(26, 7 + 2 * i, W - 70, 1);
                        fl_color(rgb(0x777777));
                        rectf(27, 8 + 2 * i, W - 70, 1);
                    }
                break;
            case GNOME1: gradient(x, y, bw, H, c[0], c[1], true); break;
            default: gradient(x, y, bw, H, c[0], c[1], false);
        }
        if (look_id == WIN311) { fl_color(c[0]); rectf(x, y, bw, H); }
        if (look_id == NEXT) bevel(x, y, bw, H, rgb(0xAAAAAA), rgb(0x555555));
        if (look_id == CDE) bevel(x, y, bw, H, fl_color_average(FL_WHITE, c[0], .6f), fl_color_average(FL_BLACK, c[0], .5f));
        if (look_id == WIN95 || look_id == KDE2) { text_x = 9; text_w = W - 72; align = FL_ALIGN_LEFT; }
        fl_font(FL_HELVETICA_BOLD, FL_NORMAL_SIZE);
        const double tw = std::min(text_w, fl_width(caption.c_str()) / zoom);
        if (look_id == MAC9) { fl_color(c[0]); rectf((W - tw) / 2 - 8, 5, tw + 16, 17); text_x = 40; text_w = W - 80; }
        if (look_id == KDE2 && active) {      // dots between the title and the buttons
            fl_color(fl_color_average(FL_WHITE, c[1], .5f));
            for (int dx = int(text_x + tw) + 10; dx < W - 66; dx += 4)
                for (int dy = 0; dy < 4; dy++) rectf(dx + dy % 2 * 2, 8 + 4 * dy, 1, 1);
        }
        if (look_id == WINXP && active) { fl_color(rgb(0x0A1883)); write(caption.c_str(), text_x + 1, 3, text_w, H, align | FL_ALIGN_CLIP); }
        fl_color(active ? l.title_text : l.idle_text);
        write(caption.c_str(), text_x, look_id == WINXP ? 2 : 4, text_w, H, align | FL_ALIGN_CLIP);
        for (int b : {CONTROL, MINIMIZE, MAXIMIZE}) draw_button(b);
    }

    void draw() override {
        Fl_Double_Window::draw();
        draw_title();
        fl_color(fl_color_average(FL_BLACK, FL_GRAY, .35f));
        fl_line_style(FL_SOLID, px(1));
        for (int i = 4; i <= 12; i += 4) fl_line(w() - px(4 + i), h() - px(5), w() - px(5), h() - px(4 + i));
        fl_line_style(0);
    }
    int handle(int e) override {
        if (e == FL_PUSH) {
            bring_to_front(this);
            const double ex = Fl::event_x() / zoom, ey = Fl::event_y() / zoom;
            pressed = NONE;
            if (int b = button_at(ex, ey)) {
                pressed = b;
                inside = true;
                mode = 3;
                redraw();
                return 1;
            }
            if (ey < title_end()) {
                if (Fl::event_clicks()) {
                    Fl::event_clicks(0);
                    mode = 0;
                    if (look_id == MAC9) minimize(); else maximize();
                }
                else mode = 1;
            } else if (ex > w() / zoom - 16 && ey > h() / zoom - 16) mode = 2;
            else {
                // Keep the click even when no widget takes it (e.g. empty space
                // between fields): otherwise FLTK passes it on to the window behind.
                mode = 0;
                Fl_Double_Window::handle(e);
                return 1;
            }
            dx = Fl::event_x_root() - (mode == 2 ? w() : x());
            dy = Fl::event_y_root() - (mode == 2 ? h() : y());
            return 1;
        }
        if (e == FL_ENTER || e == FL_MOVE) {
            Fl_Double_Window::handle(e);
            if (Fl::event_y() / zoom >= title_end()) return 1;      // the window behind must not see the mouse
            if (Fl::belowmouse() != this) Fl::belowmouse(this);
            int b = button_at(Fl::event_x() / zoom, Fl::event_y() / zoom);
            const char *tip = b == CONTROL ? T("Close") : b == MINIMIZE ? T("Minimize")
                              : b == MAXIMIZE ? T(maximized ? "Restore" : "Maximize") : nullptr;
            Spot s = spot(b ? b : CONTROL);
            Fl_Tooltip::enter_area(this, px(s.x), px(s.y), px(s.size), px(s.size), tip);
            return 1;
        }
        if (e == FL_DRAG && mode == 3) {
            bool in = button_at(Fl::event_x() / zoom, Fl::event_y() / zoom) == pressed;
            if (in != inside) { inside = in; redraw(); }
            return 1;
        }
        if (e == FL_RELEASE && mode == 3) {
            int b = inside ? pressed : NONE;
            mode = pressed = 0;
            redraw();
            if (b == CONTROL) close();
            else if (b == MINIMIZE) minimize();
            else if (b == MAXIMIZE) maximize();
            return 1;
        }
        if (e == FL_DRAG && mode) {
            int X = Fl::event_x_root() - dx, Y = Fl::event_y_root() - dy;
            if (maximized) return 1;
            if (mode == 1)
                position(std::min(std::max(X, px(60) - w()), desk->w() - px(60)),
                         std::min(std::max(Y, 0), std::max(0, desk->h() - px(28))));
            else resize(x(), y(), std::max(w0, X), std::max(h0, Y));
            return 1;
        }
        if (e == FL_RELEASE && mode) { mode = 0; return 1; }
        return Fl_Double_Window::handle(e);
    }
};

// Puts a window of this program above its neighbours. FLTK has no function for it.
#ifdef __APPLE__
extern "C" void objc_msgSend(void);
extern "C" void *sel_registerName(const char *);
static void raise_window(Fl_Window *w) {
    void *win = (void *)fl_xid(w), *desk_win = (void *)fl_xid(w->window());
    // [desk_win removeChildWindow:win];  [desk_win addChildWindow:win ordered:NSWindowAbove];
    ((void (*)(void *, void *, void *))objc_msgSend)(desk_win, sel_registerName("removeChildWindow:"), win);
    ((void (*)(void *, void *, void *, long))objc_msgSend)(desk_win, sel_registerName("addChildWindow:ordered:"), win, 1L);
}
#else
static void raise_window(Fl_Window *w) { XRaiseWindow(fl_display, fl_xid(w)); }
#endif

static void bring_to_front(Child *c) {
    active_child = c;
    // FLTK gives mouse clicks to the last child of the desk, not to the window
    // that is on top, so keep the order of the children the same as on the screen.
    desk->insert(*c, desk->children());
    if (c->shown()) raise_window(c);
    for (auto w : wins) if (w) w->redraw();
}

static bool account_in_use(const string &n) {
    for (auto &t : led.txns) if (t.account == n) return true;
    for (auto &r : led.reminders) if (r.account == n) return true;
    return false;
}

// ----------------------------------------------------------------- register
struct Register : Child {
    Choice *pick, *cat, *month, *year;
    Fl_Input *find, *date, *num, *payee, *out, *in, *memo;
    Fl_Box *total, *shown;
    Fl_Button *update_button;
    Table *table;
    int editing = 0;
    string shown_acct;

    Register() : Child("Register", 860, 530) {
        pick = account_picker();
        find = input(300, 36, 150, "Find:");
        find->when(FL_WHEN_CHANGED);
        on(find, [this] { refresh(); });
        total = text(470, 36, 378, 24, "", GROW_X, FL_ALIGN_RIGHT, true);
        button(75, 68, 28, "@<", [this] { step(-1); });
        month = put(new Choice(107, 69, 130, 24));
        year = put(new Choice(241, 69, 110, 24));
        button(355, 68, 28, "@>", [this] { step(1); });
        text(4, 69, 68, 24, "Month:", 0, FL_ALIGN_RIGHT);
        vector<string> months = {T("(all months)")};
        for (auto m : MONTHS) months.push_back(T(m));
        month->set(months);
        for (auto c : {month, year})
            on(c, [this] {
                show_month = month->value();
                show_year = year->value() > 0 ? atoi(year->get().c_str()) : 0;
                show_period();
            });
        shown = text(470, 69, 378, 24, "", GROW_X, FL_ALIGN_RIGHT);
        table = put(new Table(12, 100, 836, 306,
            {{"Date", 90, FL_ALIGN_LEFT}, {"Num", 60, FL_ALIGN_LEFT}, {"Payee", 180, FL_ALIGN_LEFT},
             {"Category", 120, FL_ALIGN_LEFT}, {"Payment", 95, FL_ALIGN_RIGHT},
             {"Clr", 34, FL_ALIGN_CENTER}, {"Deposit", 95, FL_ALIGN_RIGHT},
             {"Balance", 105, FL_ALIGN_RIGHT}}, 2), GROW_X | GROW_Y);
        table->stripes = true;
        table->click = [this](int r) { edit(table->data[r].id); };
        const int A = FL_ALIGN_TOP_LEFT;
        date = input(12, 432, 100, "Date", MOVE_Y, A);
        num = input(120, 432, 70, "Num", MOVE_Y, A);
        payee = input(198, 432, 390, "Payee", MOVE_Y | GROW_X, A);
        out = input(596, 432, 122, "Payment (out)", MOVE_Y | MOVE_X, A);
        in = input(726, 432, 122, "Deposit (in)", MOVE_Y | MOVE_X, A);
        cat = put(new Choice(12, 484, 178, 24, T("Category")), MOVE_Y);
        cat->align(A);
        memo = input(198, 484, 254, "Memo", MOVE_Y | GROW_X, A);
        button(462, 483, 92, "Record", [this] { record(false); }, MOVE_Y | MOVE_X);
        update_button = button(560, 483, 92, "Update", [this] { record(true); }, MOVE_Y | MOVE_X);
        button(658, 483, 92, "Clear", [this] { clear_form(); }, MOVE_Y | MOVE_X);
        button(756, 483, 92, "Delete", [this] { erase(); }, MOVE_Y | MOVE_X);
        for (auto i : {date, num, payee, out, in, memo}) {
            i->when(FL_WHEN_ENTER_KEY_ALWAYS);
            on(i, [this] { record(editing != 0); });
        }
        end();
        clear_form();
    }
    void refresh() override {
        sync(pick);
        cat->set(category_names());
        caption = string(T("Register")) + ": " + cur_acct;
        if (editing && !led.txn(editing)) clear_form();
        if (shown_acct != cur_acct) { shown_acct = cur_acct; clear_form(); }
        std::set<int, std::greater<int>> years = {this_year()};
        if (show_year) years.insert(show_year);
        for (auto &t : led.txns) if (t.account == cur_acct) years.insert(atoi(t.date.c_str()));
        vector<string> lines = {T("(all years)")};
        for (int y : years) lines.push_back(std::to_string(y));
        year->set(lines);
        year->value(show_year ? 1 + (int)std::distance(years.begin(), years.find(show_year)) : 0);
        month->value(show_month);
        int count = 0;
        vector<Table::Row> rows;
        Cents bal = led.account(cur_acct)->opening;
        string needle = lower(trim(find->value()));
        for (auto &t : led.txns) {
            if (t.account != cur_acct) continue;
            bal += t.amount;
            count++;
            if (!in_period(t.date)) continue;
            if (lower(t.payee + "\n" + t.category + "\n" + t.memo + "\n" + t.num).find(needle) == string::npos)
                continue;
            Table::Row r;
            r.id = t.id;
            r.cells = {t.date, t.num, t.payee, t.category, t.amount < 0 ? money(-t.amount) : "",
                       t.cleared ? "R" : "", t.amount >= 0 ? money(t.amount) : "", money(bal)};
            rows.push_back(r);
        }
        table->set(rows, true);
        total->copy_label((T("Ending balance: ") + money(bal)).c_str());
        shown->copy_label((T("Shown: ") + std::to_string(rows.size()) + T(" of ") + std::to_string(count)).c_str());
        redraw();
    }
    static bool in_period(const string &date) {      // YYYY-MM-DD
        return (!show_year || atoi(date.c_str()) == show_year) &&
               (!show_month || atoi(date.c_str() + 5) == show_month);
    }
    void show_period() {
        clear_form();
        refresh();
    }
    // One month back or forward, or one year if all months are shown.
    void step(int n) {
        if (!show_year) show_year = this_year();
        int y = show_year, m = show_month;
        if (!m) y += n;
        else if ((m += n) < 1) { m = 12; y--; }
        else if (m > 12) { m = 1; y++; }
        if (y < 1 || y > 9999) return;
        show_year = y;
        show_month = m;
        show_period();
    }
    void edit(int id) {
        Txn *t = led.txn(id);
        if (!t) return;
        editing = id;
        date->value(t->date.c_str());
        num->value(t->num.c_str());
        payee->value(t->payee.c_str());
        memo->value(t->memo.c_str());
        out->value(t->amount < 0 ? money(-t->amount, FOR_EDIT).c_str() : "");
        in->value(t->amount >= 0 ? money(t->amount, FOR_EDIT).c_str() : "");
        cat->pick(t->category);
        update_button->activate();
    }
    void clear_form() {
        editing = 0;
        for (auto i : {num, payee, out, in, memo}) i->value("");
        date->value(today().c_str());
        cat->pick("");
        update_button->deactivate();
        table->unselect();
    }
    // Adds a new transaction, or changes the selected one.
    void record(bool update) {
        Txn t;
        if (update) t = *led.txn(editing);
        t.date = parse_date(date->value());
        Cents o = parse_money(out->value()), i = parse_money(in->value());
        if (o < 0 || i < 0 || !o == !i)
            throw Error(T("Enter one positive amount: a payment or a deposit."));
        t.payee = trim(payee->value());
        if (t.payee.empty()) throw Error(T("Enter a payee."));
        t.account = cur_acct;
        t.num = trim(num->value());
        t.memo = trim(memo->value());
        t.category = cat->get();
        t.amount = i - o;
        bool ok = commit([&] {
            if (update) *led.txn(editing) = t;
            else { t.id = Ledger::next_id(); led.txns.push_back(t); }
        });
        if (!ok) return;
        if (!in_period(t.date)) {      // go where the transaction is, so it does not seem lost
            show_year = atoi(t.date.c_str());
            show_month = atoi(t.date.c_str() + 5);
        }
        show_period();
        payee->take_focus();
    }
    void erase() {
        Txn *t = editing ? led.txn(editing) : nullptr;
        if (!t) throw Error(T("Select a transaction first."));
        int id = editing;
        if (confirm(T("Delete ") + t->date + " " + t->payee + " (" + money(t->amount) + ")?"))
            commit([id] {
                led.txns.erase(std::remove_if(led.txns.begin(), led.txns.end(),
                                              [id](const Txn &x) { return x.id == id; }), led.txns.end());
            });
    }
};

// ----------------------------------------------------------------- accounts
struct Accounts : Child {
    Table *table;
    Fl_Input *name, *opening;
    Fl_Box *total;

    Accounts() : Child("Accounts", 560, 340) {
        table = put(new Table(12, 38, 536, 200, {{"Account", 200, FL_ALIGN_LEFT},
            {"Opening", 120, FL_ALIGN_RIGHT}, {"Balance", 120, FL_ALIGN_RIGHT}}, 0), GROW_X | GROW_Y);
        table->click = [this](int r) {
            name->value(led.accounts[r].name.c_str());
            opening->value(money(led.accounts[r].opening, FOR_EDIT).c_str());
        };
        table->twice = [this](int) { go(); };
        name = input(80, 252, 170, "Name", MOVE_Y);
        opening = input(360, 252, 120, "Opening", MOVE_Y);
        button(12, 296, 86, "Add", [this] { add(); }, MOVE_Y);
        button(102, 296, 86, "Update", [this] { update(); }, MOVE_Y);
        button(192, 296, 80, "Delete", [this] { erase(); }, MOVE_Y);
        button(276, 296, 84, "Open", [this] { go(); }, MOVE_Y);
        total = text(364, 296, 184, 26, "", MOVE_Y | GROW_X, FL_ALIGN_RIGHT, true);
        end();
    }
    void refresh() override {
        vector<Table::Row> rows;
        Cents s = 0;
        for (auto &a : led.accounts) {
            Cents b = led.balance(a.name);
            s += b;
            Table::Row r;
            r.cells = {a.name, money(a.opening), money(b)};
            rows.push_back(r);
        }
        table->set(rows);
        total->copy_label((T("Total: ") + money(s)).c_str());
        redraw();
    }
    Account &chosen() {
        if (table->selected < 0) throw Error(T("Select an account first."));
        return led.accounts[table->selected];
    }
    string checked_name(const string &old) {
        string n = trim(name->value());
        if (n.empty()) throw Error(T("Enter an account name."));
        if (n != old && led.account(n)) throw Error(T("That account already exists."));
        return n;
    }
    void add() {
        string n = checked_name("");
        Cents o = parse_money(opening->value());
        commit([&] { led.accounts.push_back({n, o}); });
    }
    void update() {
        string old = chosen().name, n = checked_name(old);
        Cents o = parse_money(opening->value());
        commit([&] {
            *led.account(old) = {n, o};
            for (auto &t : led.txns) if (t.account == old) t.account = n;
            for (auto &r : led.reminders) if (r.account == old) r.account = n;
            if (cur_acct == old) cur_acct = n;
        });
    }
    void erase() {
        string n = chosen().name;
        if (led.accounts.size() == 1) throw Error(T("You need at least one account."));
        if (account_in_use(n)) throw Error(T("This account is in use, so it cannot be deleted."));
        if (!confirm(T("Delete account ") + n + "?")) return;
        commit([&] {
            led.accounts.erase(std::find_if(led.accounts.begin(), led.accounts.end(),
                                            [&](const Account &a) { return a.name == n; }));
            if (cur_acct == n) cur_acct = led.accounts[0].name;
        });
    }
    void go() {
        cur_acct = chosen().name;
        refresh_all();
        open_window(REGISTER);
    }
};

// ---------------------------------------------------- categories and budget
struct Budget : Child {
    Table *table;
    Fl_Box *month;
    Fl_Input *name, *amount;
    Choice *kind;
    int y = this_year(), m = now().tm_mon;

    Budget() : Child("Categories and Budget", 660, 460) {
        button(12, 36, 30, "@<", [this] { step(-1); });
        month = text(46, 36, 150, 26, "", 0, FL_ALIGN_CENTER, true);
        button(200, 36, 30, "@>", [this] { step(1); });
        table = put(new Table(12, 72, 636, 316, {{"Category", 180, FL_ALIGN_LEFT},
            {"Type", 80, FL_ALIGN_LEFT}, {"Budget", 110, FL_ALIGN_RIGHT},
            {"Actual", 110, FL_ALIGN_RIGHT}, {"Difference", 110, FL_ALIGN_RIGHT}}, 0), GROW_X | GROW_Y);
        table->click = [this](int r) {
            auto &c = led.categories[r];
            name->value(c.name.c_str());
            kind->pick(T(c.kind.c_str()));
            amount->value(money(c.budget, FOR_EDIT).c_str());
        };
        const int A = FL_ALIGN_TOP_LEFT;
        name = input(12, 418, 200, "Name", MOVE_Y, A);
        kind = put(new Choice(220, 418, 110, 24, T("Type")), MOVE_Y);
        kind->align(A);
        kind->set({T("expense"), T("income"), T("transfer")});
        amount = input(338, 418, 110, "Monthly budget", MOVE_Y, A);
        button(460, 417, 92, "Save", [this] { save(); }, MOVE_Y);
        button(556, 417, 92, "Delete", [this] { erase(); }, MOVE_Y);
        end();
    }
    void step(int n) {
        int k = y * 12 + m + n;
        if (k < 12 || k >= 9999 * 12) return;
        y = k / 12;
        m = k % 12;
        refresh();
    }
    void refresh() override {
        month->copy_label((string(T(MONTHS[m])) + " " + std::to_string(y)).c_str());
        Totals income, expense;
        led.totals(ymd(y, m + 1, 1), ymd(y, m + 1, 31), income, expense);
        vector<Table::Row> rows;
        for (auto &c : led.categories) {
            Table::Row r;
            r.cells = {c.name, T(c.kind.c_str())};
            if (c.kind != "transfer") {
                bool inc = c.kind == "income";
                Cents a = inc ? income[c.name] : expense[c.name];
                Cents d = inc ? a - c.budget : c.budget - a;
                r.cells.push_back(c.budget ? money(c.budget) : "");
                r.cells.push_back(money(a));
                r.cells.push_back(c.budget ? money(d) : "");
                if (c.budget && d < 0) r.color = RED;
            }
            rows.push_back(r);
        }
        table->set(rows);
        redraw();
    }
    void save() {
        string n = trim(name->value());
        Cents b = parse_money(amount->value());
        if (n.empty() || b < 0) throw Error(T("Enter a name and a budget of zero or more."));
        static const char *kinds[] = {"expense", "income", "transfer"};
        string k = kinds[std::max(0, kind->value())];
        commit([&] {
            if (Category *c = led.category(n)) *c = {n, k, b};
            else led.categories.push_back({n, k, b});
        });
    }
    void erase() {
        string n = trim(name->value());
        if (!led.category(n)) throw Error(T("Select a category first."));
        for (auto &t : led.txns)
            if (t.category == n) throw Error(T("This category is in use, so it cannot be deleted."));
        for (auto &r : led.reminders)
            if (r.category == n) throw Error(T("This category is in use, so it cannot be deleted."));
        if (confirm(T("Delete category ") + n + "?"))
            commit([&] {
                led.categories.erase(std::find_if(led.categories.begin(), led.categories.end(),
                                                  [&](const Category &c) { return c.name == n; }));
            });
    }
};

// ------------------------------------------------------------------ reports
static string choose_file(const char *title, const char *pattern, const string &start) {
    typedef Fl_File_Chooser C;
    fl_ok = "OK";
    fl_cancel = T("Cancel");
    C::show_label = T("Show:");
    C::favorites_label = T("Favorites");
    C::add_favorites_label = T("Add to Favorites");
    C::manage_favorites_label = T("Manage Favorites");
    C::filename_label = T("Filename:");
    C::preview_label = T("Preview");
    C::hidden_label = T("Show hidden files");
    C::new_directory_label = T("New Directory?");
    C::new_directory_tooltip = T("Create a new directory.");
    C::filesystems_label = T("My Computer");
    C::all_files_label = T("All Files (*)");
    C::custom_filter_label = T("Custom Filter");
    C c(start.c_str(), pattern, C::CREATE, title);
    c.ok_label("OK");
    c.textsize(px(14));
    c.show();
    if (zoom > 1)
        for (Fl_Window *w = Fl::first_window(); w; w = Fl::next_window(w))
            if (w != root && w->label() && !strcmp(w->label(), title)) enlarge(*(Fl_Double_Window *)w);
    while (c.shown()) Fl::wait();
    return c.count() && c.value() ? c.value() : "";
}

static string ask_file(const char *title, const string &suggest) {
    string f = choose_file(title, "*", suggest);
    if (f.empty()) return "";
    string p = fs::weakly_canonical(fs::absolute(f)).string();
    if (p == led.path) throw Error(T("That is your ledger file. Choose another name."));
    if (fs::exists(p) && !confirm(T("Replace ") + p + "?")) return "";
    return p;
}

struct Report : Child {
    Fl_Input *a, *b;
    Fl_Text_Buffer *buf = new Fl_Text_Buffer;
    Fl_Text_Display *view;
    ~Report() { view->buffer(nullptr); delete buf; }
    string from, to;

    Report() : Child("Income and Expense Report", 600, 480) {
        a = input(60, 36, 95, "From");
        b = input(215, 36, 95, "to");
        from = ymd(this_year(), 1, 1);
        to = ymd(this_year(), 12, 31);
        a->value(from.c_str());
        b->value(to.c_str());
        button(322, 35, 90, "Show", [this] {
            string f = parse_date(a->value()), t = parse_date(b->value());
            from = f;
            to = t;
            refresh();
        });
        button(418, 35, 170, "Save as text...", [this] {
            string p = ask_file(T("Save report"), fs::path(led.path).parent_path() / "report.txt");
            if (p.empty()) return;
            std::ofstream o(p);
            char *t = buf->text();
            o << t;
            free(t);
            o.close();
            if (!o) throw Error(T("Could not write ") + p);
        });
        view = put(new Fl_Text_Display(12, 72, 576, 392), GROW_X | GROW_Y);
        view->buffer(buf);
        view->textfont(FL_COURIER);
        end();
    }
    void refresh() override {
        Totals t[2];
        led.totals(from, to, t[0], t[1]);
        std::ostringstream o;
        auto line = [&](string n, Cents v) {     // pad by characters, not bytes
            int len = fl_utf_nb_char((const unsigned char *)n.c_str(), (int)n.size());
            string s = money(v);
            o << "  " << n << string(std::max(1, 46 - len - fl_utf_nb_char((const unsigned char *)s.c_str(), (int)s.size())), ' ') << s << '\n';
        };
        o << T("INCOME AND EXPENSE, ALL ACCOUNTS") << "\n" << from << " - " << to << "\n\n";
        for (int i = 0; i < 2; i++) {
            o << T(i ? "EXPENSES" : "INCOME") << "\n";
            vector<std::pair<string, Cents>> v(t[i].begin(), t[i].end());
            std::stable_sort(v.begin(), v.end(), [](auto &x, auto &y) { return x.second > y.second; });
            for (auto &x : v) line(x.first, x.second);
            o << "  " << string(46, '-') << '\n';
            line(T("Total"), sum(t[i]));
            o << '\n';
        }
        line(T("NET"), sum(t[0]) - sum(t[1]));
        buf->text(o.str().c_str());
        redraw();
    }
};

struct Bars : Fl_Widget {
    int year = this_year();
    Bars(int x, int y, int w, int h) : Fl_Widget(x, y, w, h) {}
    void draw() override {
        fl_draw_box(FL_DOWN_BOX, x(), y(), w(), h(), FL_WHITE);
        Cents v[12][2], top = 0;
        for (int i = 0; i < 12; i++) {
            Totals t[2];
            led.totals(ymd(year, i + 1, 1), ymd(year, i + 1, 31), t[0], t[1]);
            for (int j = 0; j < 2; j++) top = std::max(top, v[i][j] = std::max(0LL, sum(t[j])));
        }
        if (!top) top = 10000;
        int left = x() + px(100), right = x() + w() - px(14), base = y() + h() - px(30), high = h() - px(80);
        fl_font(FL_HELVETICA, px(12));
        for (int i = 0; i <= 4; i++) {
            int ly = base - high * i / 4;
            fl_color(fl_rgb_color(200, 200, 200));
            fl_line(left, ly, right, ly);
            fl_color(FL_BLACK);
            fl_draw(money(top * i / 4).c_str(), x() + px(4), ly - px(10), px(90), px(20), FL_ALIGN_RIGHT);
        }
        double step = (right - left) / 12.0;
        const Fl_Color color[2] = {GREEN, RED};
        for (int i = 0; i < 12; i++) {
            for (int j = 0; j < 2; j++) {
                int bh = int(high * (double)v[i][j] / top), bw = int(step * 0.34);
                if (v[i][j])
                    fl_draw_box(FL_BORDER_BOX, int(left + step * (i + 0.14 + 0.36 * j)),
                                base - std::max(bh, 2), bw, std::max(bh, 2), color[j]);
            }
            fl_color(FL_BLACK);
            fl_draw(T(string(MONTHS[i], 3).c_str()), int(left + step * i), base + px(4), int(step), px(18), FL_ALIGN_CENTER);
        }
        for (int j = 0; j < 2; j++) {
            fl_draw_box(FL_BORDER_BOX, left + px(j * 100), y() + px(14), px(12), px(12), color[j]);
            fl_color(FL_BLACK);
            fl_draw(T(j ? "Expenses" : "Income"), left + px(j * 100 + 18), y() + px(25));
        }
    }
};

struct Graph : Child {
    Fl_Box *label_;
    Bars *bars;
    Graph() : Child("Graph", 700, 420) {
        button(12, 36, 30, "@<", [this] { step(-1); });
        label_ = text(46, 36, 70, 26, "", 0, FL_ALIGN_CENTER, true);
        button(120, 36, 30, "@>", [this] { step(1); });
        bars = put(new Bars(12, 72, 676, 332), GROW_X | GROW_Y);
        end();
    }
    void step(int n) { bars->year = std::min(9999, std::max(1, bars->year + n)); refresh(); }
    void refresh() override {
        label_->copy_label(std::to_string(bars->year).c_str());
        redraw();
    }
};

// ---------------------------------------------------------------- reconcile
struct Reconcile : Child {
    Choice *pick;
    Fl_Input *stmt;
    Fl_Box *info;
    Table *table;
    std::set<int> marked;
    string shown_acct;

    Reconcile() : Child("Reconcile", 680, 440) {
        pick = account_picker();
        stmt = input(440, 36, 120, "Bank statement balance:");
        stmt->when(FL_WHEN_CHANGED);
        on(stmt, [this] { show_info(); });
        text(12, 66, 500, 22, "Click each item that appears on your bank statement:");
        table = put(new Table(12, 90, 656, 296, {{"Clr", 40, FL_ALIGN_CENTER},
            {"Date", 95, FL_ALIGN_LEFT}, {"Num", 70, FL_ALIGN_LEFT}, {"Payee", 250, FL_ALIGN_LEFT},
            {"Amount", 120, FL_ALIGN_RIGHT}}, 3), GROW_X | GROW_Y);
        table->click = table->twice = [this](int r) {
            int id = table->data[r].id;
            if (!marked.erase(id)) marked.insert(id);
            refresh();
        };
        button(12, 398, 110, "Finish", [this] { finish(); }, MOVE_Y);
        info = text(130, 398, 526, 26, "", MOVE_Y | GROW_X, FL_ALIGN_RIGHT, true);
        end();
    }
    void refresh() override {
        sync(pick);
        if (shown_acct != cur_acct) { marked.clear(); stmt->value(""); shown_acct = cur_acct; }
        caption = string(T("Reconcile")) + ": " + cur_acct;
        std::set<int> valid;
        vector<Table::Row> rows;
        for (auto &t : led.txns) {
            if (t.account != cur_acct || t.cleared) continue;
            Table::Row r;
            r.id = t.id;
            if (marked.count(t.id)) valid.insert(t.id);
            r.cells = {marked.count(t.id) ? "X" : "", t.date, t.num, t.payee, money(t.amount)};
            rows.push_back(r);
        }
        marked = valid;
        table->selected = -1;
        table->set(rows);
        show_info();
    }
    Cents cleared() {
        Cents c = led.account(cur_acct)->opening;
        for (auto &t : led.txns)
            if (t.account == cur_acct && (t.cleared || marked.count(t.id))) c += t.amount;
        return c;
    }
    void show_info() {
        string d = "?";
        try {
            if (!trim(stmt->value()).empty()) d = money(parse_money(stmt->value()) - cleared());
        } catch (const Error &) {}
        info->copy_label((T("Cleared: ") + money(cleared()) + T("     Difference: ") + d).c_str());
        redraw();
    }
    void finish() {
        if (trim(stmt->value()).empty()) throw Error(T("Enter the balance from your bank statement."));
        Cents d = parse_money(stmt->value()) - cleared();
        if (d) throw Error(T("There is still a difference of ") + money(d) + ".");
        std::set<int> done = marked;
        if (commit([&] { for (auto &t : led.txns) if (done.count(t.id)) t.cleared = true; })) {
            stmt->value("");
            show_info();
            message(T("Account reconciled."), T("Close"));
        }
    }
};

// ---------------------------------------------------------------- reminders
struct Calendar : Fl_Widget {
    int year = this_year(), month = now().tm_mon + 1;
    std::function<void(const string &)> pick;
    std::function<string()> selected;      // the date in the form below
    Calendar(int x, int y, int w, int h) : Fl_Widget(x, y, w, h) {}
    int first() const {     // column of day 1; weeks start on Monday
        return int((day_number(ymd(year, month, 1)) + 3) % 7);
    }
    void draw() override {
        static const char *days[] = {"Mo", "Tu", "We", "Th", "Fr", "Sa", "Su"};
        bool out[32] = {}, in[32] = {};
        string start = ymd(year, month, 1), stop = ymd(year, month, month_days(year, month));
        for (auto &r : led.reminders)
            r.each(stop, [&](const string &d) {
                if (d >= start) (r.amount < 0 ? out : in)[atoi(d.c_str() + 8)] = true;
            });
        fl_draw_box(FL_DOWN_BOX, x(), y(), w(), h(), FL_WHITE);
        int cw = (w() - px(4)) / 7, ch = (h() - px(24)) / 6;
        fl_font(FL_HELVETICA_BOLD, px(12));
        fl_color(FL_BLACK);
        for (int i = 0; i < 7; i++) fl_draw(T(days[i]), x() + px(2) + i * cw, y() + px(2), cw, px(18), FL_ALIGN_CENTER);
        fl_font(FL_HELVETICA, px(12));
        string t = today(), chosen = selected();
        for (int d = 1; d <= month_days(year, month); d++) {
            int c = first() + d - 1, X = x() + px(2) + c % 7 * cw, Y = y() + px(20) + c / 7 * ch;
            bool is_today = ymd(year, month, d) == t, sel = ymd(year, month, d) == chosen;
            if (is_today || sel) {
                fl_color(is_today ? FL_YELLOW : look().accent);
                fl_rectf(X + px(1), Y + px(1), cw - px(2), ch - px(2));
                fl_color(sel ? look().accent : FL_BLACK);
                if (sel) fl_rectf(X + px(3), Y + px(3), cw - px(6), ch - px(6));
                else frame((X + px(1)) / zoom, (Y + px(1)) / zoom, (cw - px(2)) / zoom, (ch - px(2)) / zoom);
            }
            if (sel && (out[d] || in[d])) {      // light strip, so the marks stay readable
                fl_color(FL_WHITE);
                fl_rectf(X + px(5), Y + ch - px(13), cw - px(10), px(10));
            }
            fl_color(sel ? FL_WHITE : FL_BLACK);
            fl_draw(std::to_string(d).c_str(), X, Y + px(2), cw, px(16), FL_ALIGN_CENTER);
            if (out[d]) { fl_color(RED); fl_rectf(X + (in[d] ? cw / 2 - px(9) : cw / 2 - px(4)), Y + ch - px(11), px(8), px(6)); }
            if (in[d]) { fl_color(GREEN); fl_rectf(X + (out[d] ? cw / 2 + px(1) : cw / 2 - px(4)), Y + ch - px(11), px(8), px(6)); }
        }
    }
    int handle(int e) override {
        if (e != FL_PUSH) return Fl_Widget::handle(e);
        int cw = (w() - px(4)) / 7, ch = (h() - px(24)) / 6;
        int c = (Fl::event_x() - x() - px(2)) / cw, r = (Fl::event_y() - y() - px(20)) / ch;
        int d = r * 7 + c - first() + 1;
        if (Fl::event_y() >= y() + px(20) && c >= 0 && c < 7 && d >= 1 && d <= month_days(year, month) && pick)
            pick(ymd(year, month, d));
        return 1;
    }
};

// Asks for the real date and amount, because many bills change every month.
static bool ask_payment(const Reminder &r, string &date, Cents &amount) {
    Fl_Group::current(nullptr);
    Fl_Double_Window win(380, 176, "Buzunar");
    Fl_Box who(12, 10, 356, 24);
    who.copy_label(lbl(r.payee).c_str());
    who.labelfont(FL_HELVETICA_BOLD);
    who.align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
    Fl_Input d(150, 44, 130, 24, T("Date")), a(150, 78, 130, 24, T(r.amount < 0 ? "Payment (out)" : "Deposit (in)"));
    d.value(std::min(r.date, today()).c_str());
    a.value(money(std::abs(r.amount), FOR_EDIT).c_str());
    Fl_Return_Button ok(130, 130, 130, 28, T("Record now"));
    Fl_Button cancel(270, 130, 98, 28, T("Cancel"));
    win.end();
    bool done = false;
    on(&cancel, [&] { win.hide(); });
    on(&ok, [&] {
        date = parse_date(d.value());
        Cents v = parse_money(a.value());
        if (v <= 0) throw Error(T("The amount must be more than zero."));
        amount = r.amount < 0 ? -v : v;
        done = true;
        win.hide();
    });
    enlarge(win);
    win.set_modal();
    win.show();
    a.take_focus();
    while (win.shown()) Fl::wait();
    return done;
}

struct Reminders : Child {
    Table *table;
    Calendar *cal;
    Fl_Box *head, *month, *next, *pay, *get;
    Fl_Input *date, *payee, *out, *in, *memo, *notice;
    Choice *repeat, *account, *cat;
    Fl_Button *update_button;
    int editing = 0;

    Reminders() : Child("Bill Reminders", 900, 540) {
        head = text(12, 34, 330, 28, "", GROW_X, FL_ALIGN_LEFT, true);
        button(350, 35, 130, "Record now", [this] { pay_now(); }, MOVE_X);
        button(488, 35, 110, "Skip", [this] { skip(); }, MOVE_X);
        table = put(new Table(12, 70, 586, 296, {{"Date", 86, FL_ALIGN_LEFT},
            {"Status", 138, FL_ALIGN_LEFT}, {"Payee", 150, FL_ALIGN_LEFT},
            {"Repeat", 92, FL_ALIGN_LEFT}, {"Amount", 96, FL_ALIGN_RIGHT}}, 2), GROW_X | GROW_Y);
        table->click = [this](int r) { edit(table->data[r].id); };
        table->twice = [this](int r) { edit(table->data[r].id); pay_now(); };
        button(610, 35, 30, "@<", [this] { step(-1); }, MOVE_X);
        month = text(644, 35, 208, 26, "", MOVE_X, FL_ALIGN_CENTER, true);
        button(856, 35, 30, "@>", [this] { step(1); }, MOVE_X);
        cal = put(new Calendar(610, 70, 277, 222), MOVE_X);
        cal->selected = [this] { return trim(date->value()); };
        cal->pick = [this](const string &d) { date->value(d.c_str()); redraw(); };
        next = text(610, 298, 277, 22, "Next 30 days:", MOVE_X, FL_ALIGN_LEFT, true);
        pay = text(610, 320, 277, 22, "", MOVE_X);
        pay->labelcolor(RED);
        get = text(610, 342, 277, 22, "", MOVE_X);
        get->labelcolor(GREEN);

        const int A = FL_ALIGN_TOP_LEFT;
        date = input(12, 392, 96, "Date", MOVE_Y, A);
        date->when(FL_WHEN_CHANGED);
        on(date, [this] { redraw(); });
        repeat = put(new Choice(116, 392, 120, 24, T("Repeat")), MOVE_Y);
        repeat->align(A);
        vector<string> names;
        for (auto k : REPEATS) names.push_back(T(k));
        repeat->set(names);
        payee = input(244, 392, 380, "Payee", MOVE_Y | GROW_X, A);
        out = input(632, 392, 124, "Payment (out)", MOVE_Y | MOVE_X, A);
        in = input(764, 392, 124, "Deposit (in)", MOVE_Y | MOVE_X, A);
        account = put(new Choice(12, 446, 140, 24, T("Account")), MOVE_Y);
        account->align(A);
        cat = put(new Choice(160, 446, 140, 24, T("Category")), MOVE_Y);
        cat->align(A);
        memo = input(308, 446, 448, "Memo", MOVE_Y | GROW_X, A);
        notice = input(764, 446, 124, "Days before", MOVE_Y | MOVE_X, A);
        button(502, 488, 92, "Add", [this] { save(false); }, MOVE_Y | MOVE_X);
        update_button = button(600, 488, 92, "Update", [this] { save(true); }, MOVE_Y | MOVE_X);
        button(698, 488, 92, "Clear", [this] { clear_form(); }, MOVE_Y | MOVE_X);
        button(796, 488, 92, "Delete", [this] { erase(); }, MOVE_Y | MOVE_X);
        end();
        fill_choices();
        clear_form();
    }
    void step(int n) {
        int k = cal->year * 12 + cal->month - 1 + n;
        if (k < 12 || k >= 9999 * 12) return;
        cal->year = k / 12;
        cal->month = k % 12 + 1;
        refresh();
    }
    void fill_choices() {
        vector<string> n;
        for (auto &a : led.accounts) n.push_back(a.name);
        account->set(n);
        cat->set(category_names());
    }
    static string status_text(long days) {
        if (days < 0) return T("Overdue: ") + std::to_string(-days) + T(" d.");
        if (days == 0) return T("Today");
        return T("In ") + std::to_string(days) + T(" d.");
    }
    void refresh() override {
        fill_choices();
        if (editing && !led.reminder(editing)) clear_form();
        long t = day_number(today());
        string limit = date_from(t + 30);
        Cents paid = 0, got = 0;
        int due = 0;
        vector<Table::Row> rows;
        for (auto &r : led.reminders) {
            long days = day_number(r.date) - t;
            Table::Row row;
            row.id = r.id;
            row.cells = {r.date, status_text(days), r.payee, T(r.repeat.c_str()), money(r.amount)};
            row.color = days < 0 ? RED : days <= r.notice ? NAVY : FL_BLACK;
            row.bold = days <= r.notice;
            if (row.bold) due++;
            rows.push_back(row);
            r.each(limit, [&](const string &) { (r.amount < 0 ? paid : got) += r.amount; });
        }
        table->set(rows);
        head->copy_label((T("Due now or soon: ") + std::to_string(due)).c_str());
        month->copy_label((string(T(MONTHS[cal->month - 1])) + " " + std::to_string(cal->year)).c_str());
        pay->copy_label((T("Payments: ") + money(-paid)).c_str());
        get->copy_label((T("Income: ") + money(got)).c_str());
        redraw();
    }
    void clear_form() {
        editing = 0;
        for (auto i : {payee, out, in, memo}) i->value("");
        date->value(today().c_str());
        notice->value("3");
        repeat->pick(T("monthly"));
        account->pick(cur_acct);
        cat->pick("");
        update_button->deactivate();
        table->unselect();
        redraw();
    }
    void edit(int id) {
        Reminder *r = led.reminder(id);
        if (!r) return;
        editing = id;
        date->value(r->date.c_str());
        cal->year = atoi(r->date.c_str());
        cal->month = atoi(r->date.c_str() + 5);
        payee->value(r->payee.c_str());
        memo->value(r->memo.c_str());
        notice->value(std::to_string(r->notice).c_str());
        out->value(r->amount < 0 ? money(-r->amount, FOR_EDIT).c_str() : "");
        in->value(r->amount >= 0 ? money(r->amount, FOR_EDIT).c_str() : "");
        repeat->pick(T(r->repeat.c_str()));
        account->pick(r->account);
        cat->pick(r->category);
        update_button->activate();
        refresh();      // shows the month of this reminder
    }
    // Adds a new reminder, or changes the selected one.
    void save(bool update) {
        Reminder r;
        if (update) r = *led.reminder(editing);
        string d = parse_date(date->value()), k = REPEATS[std::max(0, repeat->value())];
        if (!update || d != r.date || k != r.repeat) r.day = atoi(d.c_str() + 8);
        r.date = d;
        r.repeat = k;
        Cents o = parse_money(out->value()), i = parse_money(in->value());
        if (o < 0 || i < 0 || !o == !i)
            throw Error(T("Enter one positive amount: a payment or a deposit."));
        r.amount = i - o;
        r.payee = trim(payee->value());
        if (r.payee.empty()) throw Error(T("Enter a payee."));
        r.account = account->get();
        r.category = cat->get();
        r.memo = trim(memo->value());
        r.notice = parse_notice(trim(notice->value()));
        bool ok = commit([&] {
            if (update) *led.reminder(editing) = r;
            else { r.id = Ledger::next_id(); led.reminders.push_back(r); }
        });
        if (ok) clear_form();
    }
    Reminder chosen() {
        Reminder *r = editing ? led.reminder(editing) : nullptr;
        if (!r) throw Error(T("Select a reminder first."));
        return *r;
    }
    // Move to the next date, or remove a reminder that happens once.
    static void advance(int id) {
        Reminder *r = led.reminder(id);
        string d = r->next(r->date);
        if (d.empty()) remove(id);
        else r->date = d;
    }
    static void remove(int id) {
        led.reminders.erase(std::find_if(led.reminders.begin(), led.reminders.end(),
                                         [id](const Reminder &r) { return r.id == id; }));
    }
    void pay_now() {
        Reminder r = chosen();
        Txn t;
        if (!ask_payment(r, t.date, t.amount)) return;
        t.id = Ledger::next_id();
        t.account = r.account;
        t.payee = r.payee;
        t.category = r.category;
        t.memo = r.memo;
        if (commit([&] { led.txns.push_back(t); advance(r.id); })) clear_form();
    }
    void skip() {
        Reminder r = chosen();
        if (confirm(T("Skip without recording: ") + r.date + " " + r.payee + "?"))
            if (commit([&] { advance(r.id); })) clear_form();
    }
    void erase() {
        Reminder r = chosen();
        if (confirm(T("Delete reminder: ") + r.payee + "?"))
            commit([&] { remove(r.id); });
    }
};

// Opens the Reminders window when something is due: at start, after opening
// another file, and when a new day begins while the program is running.
static void show_due() {
    long t = day_number(today());
    for (auto &r : led.reminders)
        if (day_number(r.date) - t <= r.notice) return open_window(REMINDERS);
}
static void day_timer(void *) {
    static string last = today();
    if (today() != last) {
        last = today();
        refresh_all();
        if (!Fl::modal()) show_due();
    }
    Fl::repeat_timeout(60, day_timer);
}

// -------------------------------------------------------------- main window
struct Desk : Fl_Window {
    Desk(int x, int y, int w, int h) : Fl_Window(x, y, w, h) {
        box(FL_FLAT_BOX);
        end();
        resizable(nullptr);
    }
    void draw() override {
        fl_color(look().desktop);
        fl_rectf(0, 0, w(), h());
        draw_children();
    }
    void resize(int x, int y, int w, int h) override {
        Fl_Window::resize(x, y, w, h);
        for (auto c : wins)
            if (c && c->maximized) c->resize(0, 0, std::max(c->w0, w), std::max(c->h0, h));
        layout_icons();
    }
};

// Puts a window on the desk, no larger than the desk, so nothing is cut off.
static void place(Child *c, int x, int y, int w, int h) {
    w = std::min(w, desk->w());
    h = std::min(h, desk->h());
    c->resize(std::max(0, std::min(x, desk->w() - w)), std::max(0, std::min(y, desk->h() - h)), w, h);
}
static void open_window(int which) {
    Child *&c = wins[which];
    if (!c) {
        Fl_Group::current(nullptr);
        switch (which) {
            case ACCOUNTS: c = new Accounts; break;
            case REGISTER: c = new Register; break;
            case REMINDERS: c = new Reminders; break;
            case RECONCILE: c = new Reconcile; break;
            case BUDGET: c = new Budget; break;
            case REPORT: c = new Report; break;
            default: c = new Graph;
        }
        c->which = which;
        c->to_pixels();
        desk->add(c);
        place(c, px(16 + 24 * which), px(12 + 22 * which), c->w(), c->h());
    }
    c->minimized = false;
    layout_icons();
    c->refresh();
    c->show();
    bring_to_front(c);
    c->take_focus();
}

static void refresh_all() {
    if (!led.account(cur_acct)) cur_acct = led.accounts[0].name;
    root->copy_label(("Buzunar - " + fs::path(led.path).filename().string()).c_str());
    status->copy_label(lbl(T("Data file: ") + led.path + T("     Transactions: ") + std::to_string(led.txns.size())).c_str());
    for (auto c : wins) if (c && c->shown()) c->refresh();
}

// Toolbar icons, 32 x 28 pixels: a few solid shapes with a black outline.
static void paint_icon(int icon, double X, double Y) {
    fl_line_style(FL_SOLID, px(1));
    auto shape = [&](std::initializer_list<int> p, Fl_Color c) {
        for (bool fill : {true, false}) {
            fl_color(fill ? c : FL_BLACK);
            if (fill) fl_begin_polygon(); else fl_begin_loop();
            for (auto q = p.begin(); q != p.end(); q += 2) fl_vertex((X + q[0]) * zoom, (Y + q[1]) * zoom);
            if (fill) fl_end_polygon(); else fl_end_loop();
        }
    };
    auto box = [&](int x, int y, int w, int h, Fl_Color c) {
        fl_color(c);
        rectf(X + x, Y + y, w, h);
        fl_color(FL_BLACK);
        frame(X + x, Y + y, w, h);
    };
    auto line = [&](std::initializer_list<int> p, Fl_Color c, int width) {
        fl_color(c);
        fl_line_style(FL_SOLID, px(width));
        for (auto q = p.begin(); q + 2 != p.end(); q += 2) fl_line(px(X + q[0]), px(Y + q[1]), px(X + q[2]), px(Y + q[3]));
        fl_line_style(FL_SOLID, px(1));
    };
    const Fl_Color gold = fl_rgb_color(255, 208, 64), blue = fl_rgb_color(64, 128, 208),
                   wood = fl_rgb_color(176, 112, 48);
    switch (icon) {
        case ACCOUNTS:    // wallet
            shape({4, 7, 24, 1, 27, 7}, fl_rgb_color(212, 160, 96));
            box(2, 7, 28, 19, wood);
            box(20, 13, 10, 7, gold);
            break;
        case REGISTER:    // book
            box(3, 1, 26, 26, blue);
            box(8, 1, 21, 26, FL_WHITE);
            for (int y : {7, 13, 19}) line({12, y, 25, y}, FL_BLACK, 2);
            break;
        case REMINDERS:   // calendar
            box(3, 3, 26, 24, FL_WHITE);
            box(3, 3, 26, 8, RED);
            for (int x : {9, 21}) box(x, 0, 3, 6, gold);
            for (int i = 0; i < 6; i++) box(7 + i % 3 * 7, 14 + i / 3 * 6, 4, 4, i == 4 ? RED : blue);
            break;
        case RECONCILE:   // checked sheet on a clipboard
            box(5, 2, 22, 26, wood);
            box(8, 6, 16, 19, FL_WHITE);
            box(11, 0, 10, 5, gold);
            line({11, 15, 15, 20, 21, 10}, GREEN, 3);
            break;
        case BUDGET:      // pie
            fl_color(blue);
            fl_pie(px(X + 2), px(Y + 1), px(27), px(27), 90, 360);
            fl_color(gold);
            fl_pie(px(X + 2), px(Y + 1), px(27), px(27), 0, 90);
            fl_color(FL_BLACK);
            fl_arc(px(X + 2), px(Y + 1), px(27), px(27), 0, 360);
            line({15, 2, 15, 14, 28, 14}, FL_BLACK, 1);
            break;
        case REPORT:      // page
            box(6, 0, 20, 28, FL_WHITE);
            for (int y : {7, 14, 21}) line({10, y, 22, y}, FL_BLACK, 2);
            break;
        case GRAPH:       // bars
            box(3, 14, 8, 13, GREEN);
            box(12, 2, 8, 25, RED);
            box(21, 8, 8, 19, gold);
            break;
    }
    fl_line_style(0);
}

// Changes the drawn icon into the style of the look: softer colours with a
// shadow, or four shades of grey.
static Fl_RGB_Image *made[3][NWIN];
static void forget_icons() {      // the size has changed
    for (auto &style : made)
        for (auto &image : style) { delete image; image = nullptr; }
}
static void draw_icon(int icon, int X, int Y) {
    const int style = look().icons, W = px(36), H = px(31);
    if (style == ICON_COLOR) return paint_icon(icon, X / zoom, Y / zoom);
    Fl_RGB_Image *&image = made[style][icon];
    if (!image) {
        vector<uchar> in(W * H * 3);
        auto *out = new uchar[W * H * 4]();           // belongs to the image
        const Fl_Color key = fl_rgb_color(255, 0, 255);
        Fl_Offscreen page = fl_create_offscreen(W, H);
        fl_begin_offscreen(page);
        fl_color(key);
        fl_rectf(0, 0, W, H);
        paint_icon(icon, 0, 0);
        fl_read_image(in.data(), 0, 0, W, H);
        fl_end_offscreen();
        fl_delete_offscreen(page);
        auto solid = [&](int x, int y) {
            const uchar *p = &in[(y * W + x) * 3];
            return x >= 0 && y >= 0 && !(p[0] == 255 && p[1] == 0 && p[2] == 255);
        };
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) {
                const uchar *p = &in[(y * W + x) * 3];
                uchar *q = out + (y * W + x) * 4;
                if (!solid(x, y)) {
                    if (style == ICON_SOFT && x >= px(2) && y >= px(2) && solid(x - px(2), y - px(2))) q[3] = 70;      // shadow
                    continue;
                }
                q[3] = 255;
                int light = (p[0] * 30 + p[1] * 59 + p[2] * 11) / 100;
                if (style == ICON_GREY) q[0] = q[1] = q[2] = uchar((light + 42) / 85 * 85);
                else for (int i = 0; i < 3; i++)      // light from above, and no hard black
                    q[i] = uchar(light < 8 ? 60 + 12 * i : p[i] + (255 - p[i]) * (H - y) / (H * 2));
            }
        image = new Fl_RGB_Image(out, W, H, 4);
        image->alloc_array = 1;
    }
    image->draw(X, Y);
}

// A minimized window: an icon at the bottom of the desktop. Double click opens it.
struct MinIcon : Fl_Widget {
    int which;
    MinIcon(int which) : Fl_Widget(0, 0, px(96), px(84)), which(which) {}
    void draw() override {
        bool sel = Fl::focus() == this;
        if (look_id == NEXT || look_id == CDE) fl_draw_box(FL_UP_BOX, x() + px(20), y() - px(4), px(56), px(38), FL_GRAY);
        draw_icon(which, x() + px(32), y() + px(2));
        fl_font(FL_HELVETICA, px(12));
        string t = wins[which] ? wins[which]->caption : "";
        int tw = px(90), th = 0;
        fl_measure(t.c_str(), tw, th, 0);
        th = std::min(th, px(46));
        fl_color(sel ? look().accent : FL_WHITE);
        fl_rectf(x() + (w() - tw) / 2 - px(3), y() + px(34), tw + px(6), th + px(2));
        fl_color(sel ? FL_WHITE : FL_BLACK);
        fl_draw(t.c_str(), x() + (w() - tw) / 2, y() + px(35), tw + 1, th,
                FL_ALIGN_CENTER | FL_ALIGN_WRAP | FL_ALIGN_CLIP, nullptr, 0);
    }
    int handle(int e) override {
        if (e == FL_FOCUS || e == FL_UNFOCUS) { desk->redraw(); return 1; }
        if (e == FL_PUSH) {
            Fl::focus(this);
            desk->redraw();
            if (Fl::event_clicks()) { Fl::event_clicks(0); open_window(which); }
            return 1;
        }
        if (e == FL_KEYBOARD && Fl::event_key() == FL_Enter) { open_window(which); return 1; }
        return Fl_Widget::handle(e);
    }
};

static void layout_icons() {
    static MinIcon *icons[NWIN];
    int X = px(6), Y = desk->h() - px(88);
    for (int i = 0; i < NWIN; i++) {
        bool on = wins[i] && wins[i]->minimized;
        if (!icons[i]) {
            if (!on) continue;
            Fl_Group::current(nullptr);
            icons[i] = new MinIcon(i);
            desk->add(icons[i]);
        }
        if (!on) { icons[i]->hide(); continue; }
        icons[i]->resize(X, Y, px(96), px(84));
        icons[i]->show();
        X += px(100);
        if (X + px(96) > desk->w()) { X = px(6); Y -= px(88); }
    }
    desk->redraw();
}

static void activate_next() {
    active_child = nullptr;
    for (auto c : wins)
        if (c && c->shown()) return bring_to_front(c);
}

struct ToolButton : Fl_Button {
    int icon;
    ToolButton(int x, int y, int icon, const char *t) : Fl_Button(x, y, 76, 54, t), icon(icon) {
        on(this, [icon] { open_window(icon); });
        clear_visible_focus();
    }
    void draw() override {
        if (value()) draw_box(FL_DOWN_BOX, FL_GRAY);
        else if (!look().flat_tools || Fl::belowmouse() == this) draw_box(FL_UP_BOX, FL_GRAY);
        else draw_box(FL_FLAT_BOX, FL_GRAY);
        int o = value() ? px(1) : 0, X = x() + px(22) + o, Y = y() + px(5) + o;
        draw_icon(icon, X, Y);
        fl_font(FL_HELVETICA, px(12));
        fl_color(FL_BLACK);
        fl_draw(label(), x() + o, y() + px(35) + o, w(), px(16), FL_ALIGN_CENTER);
    }
    int handle(int e) override {
        if (e == FL_ENTER || e == FL_LEAVE) redraw();      // flat buttons rise under the mouse
        return Fl_Button::handle(e);
    }
};

static void switch_to(const string &path) {
    led = Ledger::open(path);      // throws before anything is replaced
    refresh_all();
}

static void change_language(int l);
static void change_look(int l);
static void change_size(int id);
static void step_size(int n);

static void run_menu(Fl_Widget *, void *p) {
    long n = (long)p;
    if (n < NWIN) return open_window((int)n);
    try {
        if (n == 100) {
            string f = choose_file(T("Open a ledger, or type a new name"), "*.txt", led.path);
            if (!f.empty()) { switch_to(f); show_due(); }
        } else if (n == 101) {
            if (!fs::exists(led.path)) throw Error(T("The data file no longer exists."));
            switch_to(led.path);
        } else if (n == 102) {
            string p = ask_file(T("Save a backup copy"),
                                fs::path(led.path).parent_path() / ("buzunar-" + today() + ".txt"));
            if (!p.empty()) fs::copy_file(led.path, p, fs::copy_options::overwrite_existing);
        } else if (n == 103) {
            root->hide();
        } else if (n == 170 || n == 171) {
            step_size(n == 170 ? 1 : -1);
        } else if (n >= 160) {
            change_size((int)n - 160);
        } else if (n >= 140) {
            change_look((int)n - 140);
        } else if (n >= 130) {
            change_language((int)n - 130);
        } else if (n == 110) {
            int i = 0;
            for (auto c : wins)
                if (c && c->shown()) {
                    if (c->maximized) c->maximize();
                    c->position(px(16 + 28 * i), px(12 + 28 * i));
                    i++;
                    bring_to_front(c);
                }
        } else if (n == 111) {
            for (auto c : wins) if (c) { c->hide(); c->minimized = false; }
            active_child = nullptr;
            layout_icons();
        } else if (n == 120) {
            message(string("Buzunar\n") + T("Money manager") + "\n\n" + T("Author: ") + "Arvat Vladimir\n\n" + T("Data file: ") + "\n" + led.path, T("Close"));
        }
    } catch (const std::exception &e) { error(e.what()); }
}

#define CMD(n) run_menu, (void *)(long)(n)
// FL_COMMAND is Ctrl on Linux and Cmd on macOS.
static Fl_Menu_Item MENU[] = {
    {"&File", 0, 0, 0, FL_SUBMENU},
        {"&New or open...", FL_COMMAND + 'o', CMD(100)},
        {"&Reload from disk", 0, CMD(101)},
        {"&Backup copy...", 0, CMD(102), FL_MENU_DIVIDER},
        {"E&xit", FL_COMMAND + 'q', CMD(103)}, {0},
    {"&Activities", 0, 0, 0, FL_SUBMENU},
        {"&Register", FL_COMMAND + 'r', CMD(REGISTER)},
        {"Re&minders", FL_COMMAND + 'm', CMD(REMINDERS)},
        {"Re&concile", 0, CMD(RECONCILE)}, {0},
    {"&Lists", 0, 0, 0, FL_SUBMENU},
        {"&Accounts", 0, CMD(ACCOUNTS)},
        {"&Categories and budget", FL_COMMAND + 'b', CMD(BUDGET)}, {0},
    {"&Reports", 0, 0, 0, FL_SUBMENU},
        {"&Income and expense", 0, CMD(REPORT)},
        {"&Graph", FL_COMMAND + 'g', CMD(GRAPH)}, {0},
    {"&Window", 0, 0, 0, FL_SUBMENU},
        {"&Cascade", 0, CMD(110)},
        {"Close &all", 0, CMD(111)}, {0},
    {"Se&ttings", 0, 0, 0, FL_SUBMENU},
        {"Loo&k", 0, 0, 0, FL_SUBMENU},
            {"Windows 3.11", 0, CMD(140 + WIN311), FL_MENU_RADIO},
            {"Windows 95", 0, CMD(140 + WIN95), FL_MENU_RADIO},
            {"Windows XP", 0, CMD(140 + WINXP), FL_MENU_RADIO},
            {"Mac OS 9", 0, CMD(140 + MAC9), FL_MENU_RADIO},
            {"NeXTSTEP", 0, CMD(140 + NEXT), FL_MENU_RADIO},
            {"KDE 2", 0, CMD(140 + KDE2), FL_MENU_RADIO},
            {"GNOME 1", 0, CMD(140 + GNOME1), FL_MENU_RADIO},
            {"CDE / Motif", 0, CMD(140 + CDE), FL_MENU_RADIO},
            {0},
        {"Si&ze", 0, 0, 0, FL_SUBMENU},
            {"&Larger", FL_COMMAND + '+', CMD(170)},
            {"&Smaller", FL_COMMAND + '-', CMD(171), FL_MENU_DIVIDER},
            {"&Automatic", 0, CMD(160), FL_MENU_RADIO},
            {"100%", 0, CMD(161), FL_MENU_RADIO},
            {"125%", 0, CMD(162), FL_MENU_RADIO},
            {"150%", 0, CMD(163), FL_MENU_RADIO},
            {"175%", 0, CMD(164), FL_MENU_RADIO},
            {"200%", 0, CMD(165), FL_MENU_RADIO},
            {"250%", 0, CMD(166), FL_MENU_RADIO},
            {"300%", 0, CMD(167), FL_MENU_RADIO},
            {0},
        {"Lan&guage", 0, 0, 0, FL_SUBMENU},
            {"English", 0, CMD(130), FL_MENU_RADIO},
            {"Română", 0, CMD(131), FL_MENU_RADIO},
            {"Русский", 0, CMD(132), FL_MENU_RADIO}, {0},
        {0},
    {"&Help", 0, 0, 0, FL_SUBMENU},
        {"&About", 0, CMD(120)}, {0},
    {0}};

static const int SIZES[] = {0, 100, 125, 150, 175, 200, 250, 300};      // percent; 0 is automatic
enum { NSIZES = 8 };
static int size_id = 0;
static Fl_Group *tools;
static const char *TOOLS[] = {"Accounts", "Register", "Reminders", "Reconcile", "Budget", "Report", "Graph"};
static ToolButton *tool_buttons[NWIN];
static Fl_Menu_Bar *menu_bar;

static void apply_labels() {
    static vector<const char *> english;
    if (english.empty()) for (auto &m : MENU) english.push_back(m.text);
    for (size_t i = 0; i < english.size(); i++) {
        long id = (long)MENU[i].user_data();
        if (id >= 130 && id < 170) {
            if (id == 130 + lang || id == 140 + look_id || id == 160 + size_id) MENU[i].set(); else MENU[i].clear();
        }
        if (english[i]) MENU[i].text = T(english[i]);
    }
    for (int i = 0; i < NWIN; i++) tool_buttons[i]->label(T(TOOLS[i]));
}

// Takes all windows away and builds them again in the same places, after a
// change of the language or of the size.
static void rebuild_windows(const std::function<void()> &change, double ratio = 1) {
    struct Place { int which, x, y, w, h; bool max, min; };
    vector<Place> open;
    int front = -1;
    for (int i = 0; i < NWIN; i++) {
        Child *c = wins[i];
        if (!c) continue;
        if (c->shown() || c->minimized) {
            if (c == active_child) front = i;
            bool m = c->maximized;
            if (m) c->maximize();
            open.push_back({i, int(c->x() * ratio), int(c->y() * ratio), int(c->w() * ratio), int(c->h() * ratio),
                            m, c->minimized});
        }
        wins[i] = nullptr;
        c->hide();
        delete c;
    }
    active_child = nullptr;
    change();
    for (auto &p : open) {
        open_window(p.which);
        Child *c = wins[p.which];
        place(c, p.x, p.y, std::max(c->w0, p.w), std::max(c->h0, p.h));
        if (p.max) c->maximize();
        if (p.min) c->minimize();
    }
    if (front >= 0) open_window(front);
    refresh_all();
    root->redraw();
}

static void change_language(int l) {
    if (l == lang) return;
    lang = l;
    rebuild_windows(apply_labels);
    write_config("language", lang == RO ? "ro" : lang == RU ? "ru" : "en");
}

static void layout_root() {
    const int W = root->w(), H = root->h();
    root->size_range(px(700), px(480));
    menu_bar->textsize(FL_NORMAL_SIZE);
    menu_bar->resize(0, 0, W, px(26));
    tools->resize(0, px(26), W, px(88) - px(26));
    for (int i = 0; i < NWIN; i++) tool_buttons[i]->resize(px(4 + 78 * i), px(30), px(76), px(54));
    desk->resize(0, px(88), W, H - px(88) - px(24));
    status->labelsize(FL_NORMAL_SIZE);
    status->resize(0, H - px(24), W, px(24));
    root->init_sizes();
}

// What the desktop asks for, or else a guess from the number of pixels.
static double automatic_zoom() {
#ifdef __APPLE__
    return 1;      // macOS makes everything larger by itself
#else
    fl_open_display();
    const char *dpi = XGetDefault(fl_display, "Xft", "dpi");
    double z = dpi ? std::floor(atof(dpi) / 96 * 4 + .5) / 4 : 1;
    if (z > 1) return std::min(z, 3.0);
    int x, y, w, h;
    Fl::screen_xywh(x, y, w, h, 0);
    return h >= 1800 ? 2 : h >= 1600 ? 1.75 : h >= 1400 ? 1.5 : h >= 1080 ? 1.25 : 1;
#endif
}
static void use_zoom() {
    zoom = SIZES[size_id] ? SIZES[size_id] / 100.0 : automatic_zoom();
    FL_NORMAL_SIZE = px(13);
    Fl::scrollbar_size(px(16));
    Fl_Tooltip::size(px(13));
    apply_look();
}
static void change_size(int id) {
    const double old = zoom;
    size_id = id;
    rebuild_windows([&] {
        use_zoom();
        forget_icons();
        apply_labels();
        int x, y, w, h;
        Fl::screen_work_area(x, y, w, h, root->x() + root->w() / 2, root->y() + root->h() / 2);
        root->size(std::min(w, std::max(px(700), int(root->w() * zoom / old))),
                   std::min(h, std::max(px(480), int(root->h() * zoom / old))));
        layout_root();
    }, (SIZES[id] ? SIZES[id] / 100.0 : automatic_zoom()) / old);
    write_config("size", id ? std::to_string(SIZES[id]) : "automatic");
}
// Ctrl + and Ctrl -
static void step_size(int n) {
    int id = 0;
    for (int i = 1; i < NSIZES; i++)
        if (n > 0 ? (SIZES[i] > zoom * 100 + 1 && !id) : SIZES[i] < zoom * 100 - 1) id = i;
    if (id) change_size(id);
}
static void load_size() {
    string s = read_config("size");
    for (int i = 1; i < NSIZES; i++) if (s == std::to_string(SIZES[i])) size_id = i;
    use_zoom();
}

static void change_look(int l) {
    look_id = l;
    apply_look();
    apply_labels();
    menu_bar->color(look().menu);
    root->redraw();
    desk->redraw();
    for (auto c : wins) if (c) c->redraw();
    write_config("look", look().name);
}
static void load_look() {
    string s = read_config("look");
    if (s == "Mac System 7") s = "Mac OS 9";      // this look replaced it
    for (int i = 0; i < NLOOKS; i++) if (s == LOOKS[i].name) look_id = i;
}

// Text fields use some Ctrl keys themselves, so look for menu shortcuts first.
static int dispatch(int e, Fl_Window *w) {
    if (e == FL_KEYBOARD && Fl::event_state(FL_COMMAND) && !Fl::modal()) {
        int key = Fl::event_key();      // plus is on different keys, with or without Shift
        if (key == '=' || key == '+' || key == FL_KP + '+') { step_size(1); return 1; }
        if (key == '-' || key == FL_KP + '-') { step_size(-1); return 1; }
        if (const Fl_Menu_Item *m = MENU->test_shortcut()) {
            m->do_callback(root);
            return 1;
        }
    }
    return Fl::handle_(e, w);
}

int main(int argc, char **argv) {
    load_language();
    const char *home = getenv("HOME");
    string dir = home ? home : ".", path = argc > 1 ? argv[1] : dir + "/buzunar/buzunar.txt";
    string old = dir + "/pocketledger/ledger.txt";      // default path of the first version
    if (argc == 1 && !fs::exists(path) && fs::exists(old)) path = old;
    if (argc > 2 || path == "-h" || path == "--help") {
        printf("Usage: buzunar [path/to/buzunar.txt]\nDefault: ~/buzunar/buzunar.txt\n");
        return argc > 2;
    }
    try {
        led = Ledger::open(path);
    } catch (const std::exception &e) {
        fprintf(stderr, "Buzunar: %s\n", e.what());
        return 1;
    }
    cur_acct = led.accounts[0].name;
    wins.assign(NWIN, nullptr);

    Fl::scheme("none");
    Fl::background2(255, 255, 255);
    Fl::foreground(0, 0, 0);
    load_look();
    load_size();
    Fl_Window::default_xclass("Buzunar");

    {
        int x, y, w, h;
        Fl::screen_work_area(x, y, w, h);
        root = new Fl_Double_Window(std::min(w, px(1000)), std::min(h, px(700)));
    }
    menu_bar = new Fl_Menu_Bar(0, 0, 1000, 26);
    menu_bar->box(FL_THIN_UP_BOX);
    menu_bar->color(look().menu);
    menu_bar->menu(MENU);
    tools = new Fl_Group(0, 26, 1000, 62);
    tools->box(FL_THIN_UP_BOX);
    for (int i = 0; i < NWIN; i++) tool_buttons[i] = new ToolButton(4 + 78 * i, 30, i, TOOLS[i]);
    apply_labels();
    tools->resizable(nullptr);
    tools->end();
    desk = new Desk(0, 88, 1000, 588);
    status = new Fl_Box(FL_THIN_DOWN_BOX, 0, 676, 1000, 24, "");
    status->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
    root->end();
    root->resizable(desk);
    layout_root();
    root->callback([](Fl_Widget *w, void *) {     // Escape must not close the program
        if (!(Fl::event() == FL_SHORTCUT && Fl::event_key() == FL_Escape)) w->hide();
    });
    refresh_all();
    Fl::event_dispatch(dispatch);
    root->show();
    open_window(REGISTER);
    show_due();
    Fl::add_timeout(60, day_timer);
    return Fl::run();
}
