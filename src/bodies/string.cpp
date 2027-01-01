// The bodies of std::string and std::to_string, which libc++ keeps in its compiled library (libcxx/src/string.cpp).
//
// <string> declares `basic_string<char>' as instantiated elsewhere, so a program that has the headers alone compiles and does
// not link. This is the elsewhere. What reads a number (std::stoi and its siblings) is left out: it reports through `errno',
// which is the C library's, and <charconv> reads one without it.
//
// Every definition has its qualified name, as in verbose_abort.cpp.
#include <charconv>
#include <limits>
#include <string>

template class std::basic_string<char>;
template std::string std::operator+ <char, std::char_traits<char>, std::allocator<char>>(const char*, const std::string&);

namespace {

template <class Number> std::string text_of(Number value) {
    char digits[std::numeric_limits<Number>::digits10 + 2];
    return {digits, std::to_chars(digits, digits + sizeof digits, value).ptr};
}

}  // namespace

std::string std::to_string(int value) { return text_of(value); }
std::string std::to_string(long value) { return text_of(value); }
std::string std::to_string(long long value) { return text_of(value); }
std::string std::to_string(unsigned value) { return text_of(value); }
std::string std::to_string(unsigned long value) { return text_of(value); }
std::string std::to_string(unsigned long long value) { return text_of(value); }
