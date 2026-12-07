#include "Validation.h"

#include <cctype>

using namespace std;

namespace {

const string WHITESPACE_CHARACTERS = " \t\r\n";
constexpr char CARRIAGE_RETURN = '\r';
constexpr char THOUSANDS_SEPARATOR = '.';
constexpr size_t THOUSANDS_GROUP_SIZE = 3;

}  // namespace

string Validation::trim(const string& text) {
    const size_t first = text.find_first_not_of(WHITESPACE_CHARACTERS);
    if (first == string::npos) {
        return "";
    }
    const size_t last = text.find_last_not_of(WHITESPACE_CHARACTERS);
    return text.substr(first, last - first + 1);
}

bool Validation::isBlank(const string& text) {
    return trim(text).empty();
}

bool Validation::containsDelimiter(const string& text) {
    return text.find(FIELD_DELIMITER) != string::npos;
}

bool Validation::isValidTextField(const string& text) {
    return !isBlank(text) && !containsDelimiter(text);
}

string Validation::toLower(const string& text) {
    string result = text;
    for (char& character : result) {
        character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
    }
    return result;
}

bool Validation::containsIgnoreCase(const string& text, const string& keyword) {
    return toLower(text).find(toLower(trim(keyword))) != string::npos;
}

vector<string> Validation::splitLine(const string& line, char delimiter) {
    vector<string> fields;
    string current;
    for (const char character : line) {
        if (character == delimiter) {
            fields.push_back(current);
            current.clear();
        } else {
            current += character;
        }
    }
    fields.push_back(current);
    return fields;
}

string Validation::removeCarriageReturn(const string& line) {
    if (!line.empty() && line[line.size() - 1] == CARRIAGE_RETURN) {
        return line.substr(0, line.size() - 1);
    }
    return line;
}

string Validation::formatThousands(long long value) {
    const bool isNegative = value < 0;
    string digits = to_string(isNegative ? -value : value);
    string result;
    size_t counter = 0;
    for (size_t index = digits.size(); index > 0; --index) {
        result.insert(result.begin(), digits[index - 1]);
        ++counter;
        if (counter % THOUSANDS_GROUP_SIZE == 0 && index > 1) {
            result.insert(result.begin(), THOUSANDS_SEPARATOR);
        }
    }
    return isNegative ? "-" + result : result;
}
