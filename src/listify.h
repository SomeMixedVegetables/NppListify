#pragma once
#include <string>
#include <string_view>

// Turns lines into a list for a SQL IN statement: ('a' / ,'b' / ,'c'), one item per line.
// Spaces around an item are dropped and blank lines skipped. Returns "" if there are no items.
inline std::string listify(std::string_view text, bool quotes, std::string_view eol) {
	std::string out;
	out.reserve(text.size() * 2 + 2);
	while (!text.empty()) {
		const size_t end = text.find_first_of("\r\n");
		std::string_view item = text.substr(0, end);
		text.remove_prefix(end == text.npos ? text.size() : end + 1); // the \n of a \r\n counts as one more blank line
		const size_t first = item.find_first_not_of(" \t");
		if (first == item.npos) continue;
		item = item.substr(first, item.find_last_not_of(" \t") - first + 1);
		if (out.empty()) out += '(';
		else { out += eol; out += ','; }
		if (!quotes) { out += item; continue; }
		out += '\'';
		for (char c : item) { if (c == '\'') out += c; out += c; } // SQL writes a quote inside text as two
		out += '\'';
	}
	if (!out.empty()) out += ')';
	return out;
}
