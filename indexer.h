#ifndef INDEXER_H
#define INDEXER_H

#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

vector<string> tokenize(const string& text);
void add_to_index(unordered_map<string, vector<string>>& index,
                   const string& doc_id, const string& content);

#endif