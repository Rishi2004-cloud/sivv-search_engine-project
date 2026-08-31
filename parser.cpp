#include "parser.h"
#include <regex>
using namespace std;

vector<string> extract_links(const string& html) {
    vector<string> links;
    regex link_pattern(R"(<a\s+[^>]*href\s*=\s*["']([^"']+)["'])", regex::icase);

    auto begin = sregex_iterator(html.begin(), html.end(), link_pattern);
    auto end = sregex_iterator();

    for (auto it = begin; it != end; ++it) {
        smatch match = *it;
        links.push_back(match[1].str());
    }

    return links;
}

string extract_text(const string& html) {
    string text = html;

    text = regex_replace(text, regex(R"(<script[^>]*>[\s\S]*?</script>)", regex::icase), " ");
    text = regex_replace(text, regex(R"(<style[^>]*>[\s\S]*?</style>)", regex::icase), " ");
    text = regex_replace(text, regex(R"(<[^>]*>)"), " ");

    text = regex_replace(text, regex("&nbsp;"), " ");
    text = regex_replace(text, regex("&amp;"), "&");
    text = regex_replace(text, regex("&lt;"), "<");
    text = regex_replace(text, regex("&gt;"), ">");
    text = regex_replace(text, regex("&quot;"), "\"");

    text = regex_replace(text, regex(R"(\s+)"), " ");

    return text;
}