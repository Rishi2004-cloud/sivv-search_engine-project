#include "indexer.h"
#include <sstream>
#include <algorithm>
#include <set>
using namespace std;

set<string> stopwords = {"a", "an", "the", "is", "in", "on", "and", "or", "of", "to", "for"};

vector<string> tokenize(const string& text) {
    vector<string> tokens;
    stringstream ss(text);
    string word;

    while (ss >> word) {
        string clean_word;
        for (char c : word) {
            if (isalnum(c)) {
                clean_word += tolower(c);
            }
        }

        if (!clean_word.empty() && stopwords.find(clean_word) == stopwords.end()) {
            tokens.push_back(clean_word);
        }
    }

    return tokens;
}

void add_to_index(unordered_map<string, vector<string>>& index,
                   const string& doc_id, const string& content) {
    vector<string> words = tokenize(content);

    for (const string& word : words) {
        vector<string>& doc_list = index[word];
        if (find(doc_list.begin(), doc_list.end(), doc_id) == doc_list.end()) {
            doc_list.push_back(doc_id);
        }
    }
}