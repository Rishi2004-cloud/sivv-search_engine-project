#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>
using namespace std;

vector<string> extract_links(const string& html);
string extract_text(const string& html);

#endif