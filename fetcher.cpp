#include <curl/curl.h>   
#include "fetcher.h"
#include <iostream>
using namespace std;

static size_t write_callback(void* contents, size_t size, size_t nmemb, string* output) {
    size_t total_size = size * nmemb;
    output->append(static_cast<char*>(contents), total_size);
    return total_size;
}

string fetch_url(const string& url) {
    CURL* curl = curl_easy_init();
    string response_data;

    if (!curl) {
        cerr << "Error: curl init fail ho gaya\n";
        return "";
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_data);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "SivvBot/0.1");

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        cerr << "Fetch failed: " << curl_easy_strerror(res) << "\n";
        response_data.clear();
    }

    curl_easy_cleanup(curl);
    return response_data;
}