#include <iostream>
#include <string>
#include <vector>

struct Date {
    int day, month, year;
};

struct Entry {
    Date date;
    std::string line;
};

Date parseDate(const std::string& s) {
    Date d = {0, 0, 0};
    size_t i = 0;
    while (i < s.size() && s[i] != '.')
        d.day = d.day * 10 + (s[i++] - '0');
    i++;
    while (i < s.size() && s[i] != '.')
        d.month = d.month * 10 + (s[i++] - '0');
    i++;
    while (i < s.size() && s[i] >= '0' && s[i] <= '9')
        d.year = d.year * 10 + (s[i++] - '0');
    return d;
}

template<typename F>
void countingSort(std::vector<Entry>& arr, int maxVal, F getKey) {
    std::vector<int> cnt(maxVal + 1, 0);
    for (const auto& e : arr)
        cnt[getKey(e)]++;
    for (int i = 1; i <= maxVal; i++)
        cnt[i] += cnt[i - 1];
    std::vector<Entry> out(arr.size());
    for (int i = (int)arr.size() - 1; i >= 0; i--) {
        int k = getKey(arr[i]);
        out[--cnt[k]] = std::move(arr[i]);
    }
    arr = std::move(out);
}

int main() {
    std::vector<Entry> entries;
    std::string line;
    int maxYear = 0;

    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;
        Entry e;
        e.date = parseDate(line);
        e.line = std::move(line);
        if (e.date.year > maxYear)
            maxYear = e.date.year;
        entries.push_back(std::move(e));
    }

    if (entries.empty())
        return 0;

    countingSort(entries, 31, [](const Entry& e) { return e.date.day; });
    countingSort(entries, 12, [](const Entry& e) { return e.date.month; });
    countingSort(entries, maxYear, [](const Entry& e) { return e.date.year; });

    for (const auto& e : entries)
        std::cout << e.line << '\n';

    return 0;
}