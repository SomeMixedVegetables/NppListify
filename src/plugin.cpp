// Listify - Notepad++ plugin: turns the selected lines into a list for a SQL IN statement.
#include <windows.h>
#include <iterator>
#include <new>
#include "PluginInterface.h"
#include "listify.h"

namespace {

NppData npp;

void say(const wchar_t* text) { MessageBoxW(npp._nppHandle, text, L"Listify", MB_OK | MB_ICONINFORMATION); }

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
	const std::string list = text ? listify({ text, (size_t)(to - from) }, quotes, eol) : "";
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

FuncItem items[] = {
	{ L"Listify with Quotes", [] { run(true); } },
	{ L"Listify without Quotes", [] { run(false); } } };

}

extern "C" __declspec(dllexport) void setInfo(NppData d) { npp = d; }
extern "C" __declspec(dllexport) const wchar_t* getName() { return L"Listify"; }
extern "C" __declspec(dllexport) FuncItem* getFuncsArray(int* n) { *n = (int)std::size(items); return items; }
extern "C" __declspec(dllexport) void beNotified(SCNotification*) {}
extern "C" __declspec(dllexport) LRESULT messageProc(UINT, WPARAM, LPARAM) { return TRUE; }
extern "C" __declspec(dllexport) BOOL isUnicode() { return TRUE; }
