// NppListify - Notepad++ plugin: turns the selected lines into a list for a SQL IN statement.
#include <windows.h>
#include <filesystem>
#include <iterator>
#include <new>
#include "PluginInterface.h"
#include "listify.h"

namespace {

NppData npp;
bool trim = true;
std::wstring settingsFile;

void say(const wchar_t* text) { MessageBoxW(npp._nppHandle, text, L"Listify", MB_OK | MB_ICONINFORMATION); }

// A non-breaking space in the encoding of the document. None in the ANSI encodings of Chinese, Japanese and Korean,
// where its byte can be half of a character.
const char* nonBreakingSpace(LRESULT codePage) {
	if (codePage == SC_CP_UTF8) return "\xC2\xA0";
	CPINFO info;
	return GetCPInfo(CP_ACP, &info) && info.MaxCharSize == 1 ? "\xA0" : "";
}

void convert(bool quotes) {
	int which = 0;
	SendMessageW(npp._nppHandle, NPPM_GETCURRENTSCINTILLA, 0, (LPARAM)&which);
	const HWND editor = which == 1 ? npp._scintillaSecondHandle : npp._scintillaMainHandle;
	auto sci = [editor](UINT msg, WPARAM w = 0, LPARAM l = 0) { return SendMessageW(editor, msg, w, l); };

	if (sci(SCI_GETREADONLY)) return say(L"This file is read-only.");
	if (sci(SCI_GETSELECTIONS) > 1) return say(L"Select one block of lines. Column and multiple selections are not supported.");
	const LRESULT start = sci(SCI_GETSELECTIONSTART), end = sci(SCI_GETSELECTIONEND);
	if (start == end) return say(L"Select the lines to turn into a list first.");

	// Whole lines, but not a last line that the selection only touches at its very start.
	const LRESULT first = sci(SCI_LINEFROMPOSITION, start);
	LRESULT last = sci(SCI_LINEFROMPOSITION, end);
	if (last > first && end == sci(SCI_POSITIONFROMLINE, last)) --last;
	const LRESULT from = sci(SCI_POSITIONFROMLINE, first), to = sci(SCI_GETLINEENDPOSITION, last);

	const LRESULT mode = sci(SCI_GETEOLMODE);
	const char* eol = mode == SC_EOL_CRLF ? "\r\n" : mode == SC_EOL_CR ? "\r" : "\n";
	const char* text = (const char*)sci(SCI_GETRANGEPOINTER, from, to - from);
	const std::string list = text ? listify({ text, (size_t)(to - from) }, quotes, trim, eol, nonBreakingSpace(sci(SCI_GETCODEPAGE))) : "";
	if (list.empty()) return say(L"The selected lines are blank.");

	sci(SCI_SETSTATUS, SC_STATUS_OK);
	sci(SCI_SETTARGETRANGE, from, to);
	sci(SCI_REPLACETARGET, list.size(), (LPARAM)list.data()); // one step for Undo
	if (sci(SCI_GETSTATUS) == SC_STATUS_BADALLOC) throw std::bad_alloc(); // the editor ran out of memory
	sci(SCI_SETSEL, from, from + (LRESULT)list.size());
}

void run(bool quotes) {
	try { convert(quotes); }
	catch (const std::bad_alloc&) { say(L"Not enough memory to make this list. If the text changed, use Undo."); }
}

void toggleTrim();

// Hotkeys are saved by position in this list, so add new commands at the end.
constexpr int kTrimItem = 3;
FuncItem items[] = {
	{ L"Listify with Quotes", [] { run(true); } },
	{ L"Listify without Quotes", [] { run(false); } },
	{ L"", nullptr },
	{ L"Trim Spaces", toggleTrim } };

void toggleTrim() {
	trim = !trim;
	SendMessageW(npp._nppHandle, NPPM_SETMENUITEMCHECK, items[kTrimItem]._cmdID, trim);
	if (settingsFile.empty()) return;
	std::error_code ignored;
	std::filesystem::create_directories(std::filesystem::path(settingsFile).parent_path(), ignored); // missing in a new Notepad++
	WritePrivateProfileStringW(L"Listify", L"TrimSpaces", trim ? L"1" : L"0", settingsFile.c_str());
}

void loadSettings() {
	const LRESULT length = SendMessageW(npp._nppHandle, NPPM_GETPLUGINSCONFIGDIR, 0, 0);
	if (length > 0) {
		std::wstring dir(length + 1, L'\0');
		if (SendMessageW(npp._nppHandle, NPPM_GETPLUGINSCONFIGDIR, dir.size(), (LPARAM)dir.data())) {
			settingsFile = std::wstring(dir.c_str()) + L"\\NppListify.ini";
			trim = GetPrivateProfileIntW(L"Listify", L"TrimSpaces", 1, settingsFile.c_str()) != 0;
		}
	}
	items[kTrimItem]._init2Check = trim;
}

}

extern "C" __declspec(dllexport) void setInfo(NppData d) { npp = d; loadSettings(); }
extern "C" __declspec(dllexport) const wchar_t* getName() { return L"Listify"; }
extern "C" __declspec(dllexport) FuncItem* getFuncsArray(int* n) { *n = (int)std::size(items); return items; }
extern "C" __declspec(dllexport) void beNotified(SCNotification*) {}
extern "C" __declspec(dllexport) LRESULT messageProc(UINT, WPARAM, LPARAM) { return TRUE; }
extern "C" __declspec(dllexport) BOOL isUnicode() { return TRUE; }
