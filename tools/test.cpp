// Checks listify() without Notepad++. tools/build.ps1 builds and runs it.
#include <cstdio>
#include "../src/listify.h"

int count = 0, failed = 0;
void check(const char* name, const std::string& got, const std::string& want) {
	++count;
	if (got == want) return;
	++failed;
	printf("FAILED %s\n got: %s\nwant: %s\n", name, got.c_str(), want.c_str());
}

int main() {
	check("example", listify("a\r\nb\r\nc\r\nd\r\ne", true, true, "\r\n"), "('a'\r\n,'b'\r\n,'c'\r\n,'d'\r\n,'e')");
	check("no quotes", listify("1\r\n2\r\n3", false, true, "\r\n"), "(1\r\n,2\r\n,3)");
	check("one line", listify("a", true, true, "\n"), "('a')");
	check("quote inside", listify("O'Brien\n'x'", true, true, "\n"), "('O''Brien'\n,'''x''')");
	check("quote kept as is without quotes", listify("O'Brien", false, true, "\n"), "(O'Brien)");
	check("blank lines and spaces", listify("\n  a b \t\n \t \n\nc\n", true, true, "\n"), "('a b'\n,'c')");
	check("old Mac line ends", listify("a\rb", true, true, "\r"), "('a'\r,'b')");
	check("UTF-8", listify("\xC3\xA9\n\xE2\x82\xAC", true, true, "\n"), "('\xC3\xA9'\n,'\xE2\x82\xAC')");
	check("only blank", listify(" \r\n\r\n", true, true, "\r\n"), "");
	check("trim off keeps spaces", listify("  a \n\tb", true, false, "\n"), "('  a '\n,'\tb')");
	check("trim off, no quotes", listify(" 1\n2 ", false, false, "\n"), "( 1\n,2 )");
	check("trim off still skips blank lines", listify("a\n  \n\n\t\nb", true, false, "\n"), "('a'\n,'b')");
	check("nothing", listify("", true, true, "\r\n"), "");
	printf("%d of %d tests passed\n", count - failed, count);
	return failed != 0;
}
