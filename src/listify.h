#pragma once
#include <string>
#include <string_view>

// Drops spaces and tabs from both ends, and non-breaking spaces (U+00A0), which often come along from web pages.
inline std::string_view trimmed(std::string_view s, std::string_view nbsp) {
	auto isSpace = [](char c) { return c == ' ' || c == '\t'; };
	for (;;) {
		if (s.empty()) return s;
		if (isSpace(s.front())) s.remove_prefix(1);
		else if (isSpace(s.back())) s.remove_suffix(1);
		else if (!nbsp.empty() && s.starts_with(nbsp)) s.remove_prefix(nbsp.size());
		else if (!nbsp.empty() && s.ends_with(nbsp)) s.remove_suffix(nbsp.size());
		else return s;
	}
}

// Turns lines into a list for a SQL IN statement: ('a' / ,'b' / ,'c'), one item per line.
// Blank lines are skipped. With trim, spaces around an item are dropped. Returns "" if there are no items.
// nbsp is a non-breaking space in the encoding of the text; UTF-8 unless given, empty for none.
inline std::string listify(std::string_view text, bool quotes, bool trim, std::string_view eol, std::string_view nbsp = "\xC2\xA0") {
	std::string out;
	out.reserve(text.size() * 2 + 2);
	while (!text.empty()) {
		const size_t end = text.find_first_of("\r\n");
		std::string_view item = text.substr(0, end);
		text.remove_prefix(end == text.npos ? text.size() : end + 1); // the \n of a \r\n counts as one more blank line
		const std::string_view core = trimmed(item, nbsp);
		if (core.empty()) continue;
		if (trim) item = core;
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
