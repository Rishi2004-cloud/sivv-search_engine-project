#include <iostream>
#include <curl/curl.h>
#include "fetcher.h"
#include "parser.h"
#include "indexer.h"
using namespace std;

int main() {
    curl_global_init(CURL_GLOBAL_DEFAULT);

    string url = "https://example.com";
    
    cout << "Fetching: " << url << "\n";

    string html = fetch_url(url);

    if (html.empty()) {
        cout << "Fetch failed.\n";
        curl_global_cleanup();
        return 1;
    }

    string text = extract_text(html);
    cout << "\nExtracted text:\n" << text << "\n\n";

    unordered_map<string, vector<string>> index;
    add_to_index(index, url, text);

    cout << "Indexed words from " << url << ":\n";
    for (const auto& [word, docs] : index) {
        cout << " - " << word << "\n";
    }

    curl_global_cleanup();
    return 0;
}