#include "url_normalize.h"
#include <algorithm>

static inline std::string trim(const std::string& s) {
    size_t b = 0, e = s.size();
    while (b < e && std::isspace(static_cast<unsigned char>(s[b]))) ++b;
    while (e > b && std::isspace(static_cast<unsigned char>(s[e-1]))) --e;
    return s.substr(b, e - b);
}

std::string normalize_url(const std::string& urlIn) {
    std::string url = trim(urlIn);

    // strip fragment
    if (auto pos = url.find('#'); pos != std::string::npos) {
        url.erase(pos);
    }

    // lowercase scheme + host best-effort
    // e.g., http://Host:80/path?q=1 -> http://host:80/path?q=1
    // find "://"
    auto scheme_pos = url.find("://");
    if (scheme_pos != std::string::npos) {
        // lowercase scheme
        for (size_t i = 0; i < scheme_pos; ++i) {
            url[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(url[i])));
        }
        // lowercase host until '/' or '?' or end
        size_t host_start = scheme_pos + 3;
        size_t host_end = url.find_first_of("/?", host_start);
        if (host_end == std::string::npos) host_end = url.size();
        for (size_t i = host_start; i < host_end; ++i) {
            url[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(url[i])));
        }
    }
    return url;
}
