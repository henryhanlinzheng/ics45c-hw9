#include <algorithm>
#include <fstream>
#include <iterator>
#include <ranges>

#include "map_array.hpp"
#include "set_list.hpp"

using namespace std;

string to_lowercase(const string& str);
SetList<string> load_stopwords(istream& stopwords);
MapArray<string, int> count_words(istream& document, SetList<string>& stopwords);
void output_word_counts(MapArray<string, int>& word_counts, ostream& output);

int main() {
    ifstream stopwords_file{"stopwords.txt"};
    ifstream document{"sample_doc.txt"};
    ofstream output{"frequency.txt"};

    auto stopwords = load_stopwords(stopwords_file);
    auto word_counts = count_words(document, stopwords);
    output_word_counts(word_counts, output);
}

string to_lowercase(const string& str) {
    string lower;
    ranges::transform(str, back_inserter(lower), [](unsigned char c) { return tolower(c); });
    return lower;
}

SetList<string> load_stopwords(istream& stopwords) {
    ranges::subrange words{istream_iterator<string>{stopwords}, istream_iterator<string>{}};
    return SetList<string>{words | views::transform(to_lowercase)};
}

MapArray<string, int> count_words(istream& document, SetList<string>& stopwords) {
    MapArray<string, int> word_counts;
    ranges::subrange words{istream_iterator<string>{document}, istream_iterator<string>{}};
    ranges::for_each(words | views::transform(to_lowercase), [&](const string& word) {
        if (!stopwords.contains(word)) {
            ++word_counts[word];
        }
    });
    return word_counts;
}

void output_word_counts(MapArray<string, int>& word_counts, ostream& output) {
    for (const auto& [word, count] : word_counts) {
        output << word << ' ' << count << '\n';
    }
}