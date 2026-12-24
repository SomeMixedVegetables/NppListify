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
	check("example", listify("a\r\nb\r\nc\r\nd\r\ne", true, "\r\n"), "('a'\r\n,'b'\r\n,'c'\r\n,'d'\r\n,'e')");
	check("no quotes", listify("1\r\n2\r\n3", false, "\r\n"), "(1\r\n,2\r\n,3)");
	check("one line", listify("a", true, "\n"), "('a')");
	check("quote inside", listify("O'Brien\n'x'", true, "\n"), "('O''Brien'\n,'''x''')");
	check("quote kept as is without quotes", listify("O'Brien", false, "\n"), "(O'Brien)");
	check("blank lines and spaces", listify("\n  a b \t\n \t \n\nc\n", true, "\n"), "('a b'\n,'c')");
	check("old Mac line ends", listify("a\rb", true, "\r"), "('a'\r,'b')");
	check("UTF-8", listify("\xC3\xA9\n\xE2\x82\xAC", true, "\n"), "('\xC3\xA9'\n,'\xE2\x82\xAC')");
	check("only blank", listify(" \r\n\r\n", true, "\r\n"), "");
	check("nothing", listify("", true, "\r\n"), "");
	printf("%d of %d tests passed\n", count - failed, count);
	return failed != 0;
}
