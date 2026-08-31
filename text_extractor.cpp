#include <iostream>
#include <string>
#include <regex>
using namespace std;

// HTML se saara visible text nikalta hai (tags hata ke)
string extract_text(const string& html) {
    string text = html;

    // Step 1: <script>...</script> aur <style>...</style> poora hatao (content sahit)
    text = regex_replace(text, regex(R"(<script[^>]*>[\s\S]*?</script>)", regex::icase), " ");
    text = regex_replace(text, regex(R"(<style[^>]*>[\s\S]*?</style>)", regex::icase), " ");

    // Step 2: Baaki saare HTML tags hatao (jo bache hain)
    text = regex_replace(text, regex(R"(<[^>]*>)"), " ");

    // Step 3: Common HTML entities ko readable banao
    text = regex_replace(text, regex("&nbsp;"), " ");
    text = regex_replace(text, regex("&amp;"), "&");
    text = regex_replace(text, regex("&lt;"), "<");
    text = regex_replace(text, regex("&gt;"), ">");
    text = regex_replace(text, regex("&quot;"), "\"");

    // Step 4: Extra whitespace clean karo (multiple spaces ek space mein)
    text = regex_replace(text, regex(R"(\s+)"), " ");

    return text;
}

int main() {
    string sample_html = R"(
        <html>
        <head><style>body { color: red; }</style></head>
        <body>
            <h1>Cricket News</h1>
            <p>India <b>won</b> the cricket world cup in 2011.</p>
            <script>console.log("tracking");</script>
        </body>
        </html>
    )";

    string clean_text = extract_text(sample_html);
    cout << "Extracted text:\n" << clean_text << "\n";

    return 0;
}