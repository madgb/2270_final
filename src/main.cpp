#include "bloom_filter.h"
#include "url_normalize.h"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <random>
#include "cli.h"

struct Options {
    std::string blacklist;
    std::string queries;
    size_t m = 8'000'000;
    size_t k = 7;
    bool normalize = true;
    bool stats = false;
    bool simulate = false;
};

static void print_usage(const char* prog) {
    std::cerr <<
      "Usage:\n"
      "  " << prog << " --blacklist <file> [--queries <file>] [--m <bits>] [--k <hashes>]\n"
      "               [--normalize] [--no-normalize] [--stats] [--simulate]\n";
}

static bool parse_args(int argc, char** argv, Options& opt) {
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--blacklist" && i + 1 < argc) opt.blacklist = argv[++i];
        else if (a == "--queries" && i + 1 < argc) opt.queries = argv[++i];
        else if (a == "--m" && i + 1 < argc) opt.m = static_cast<size_t>(std::strtoull(argv[++i], nullptr, 10));
        else if (a == "--k" && i + 1 < argc) opt.k = static_cast<size_t>(std::strtoull(argv[++i], nullptr, 10));
        else if (a == "--normalize")         opt.normalize = true;
        else if (a == "--no-normalize")      opt.normalize = false;
        else if (a == "--stats")             opt.stats = true;
        else if (a == "--simulate")          opt.simulate = true;
        else { print_usage(argv[0]); return false; }
    }
    if (opt.blacklist.empty()) { print_usage(argv[0]); return false; }
    return true;
}

static std::string prep(const std::string& s, bool normalize) {
    return normalize ? normalize_url(s) : s;
}

std::string random_url(size_t len = 12) {
    static const std::string chars =
        "abcdefghijklmnopqrstuvwxyz"
        "0123456789";
    static thread_local std::mt19937 rng(std::random_device{}());
    static thread_local std::uniform_int_distribution<> dist(0, chars.size() - 1);

    std::string out = "http://";
    for (size_t i = 0; i < len; ++i) out += chars[dist(rng)];
    out += ".com";
    return out;
}

void run_simulation(BloomFilter& bf, bool normalize, size_t trials = 10000) {
    size_t fp = 0;
    for (size_t i = 0; i < trials; ++i) {
        std::string fake = random_url();
        std::string norm = normalize ? normalize_url(fake) : fake;
        if (bf.possibly_contains(norm)) ++fp;
    }
    double rate = 100.0 * static_cast<double>(fp) / trials;
    std::cout << "[SIMULATION] False Positives: " << fp << " / " << trials
              << " (" << rate << "%)\n";
}

int main(int argc, char** argv) {
    Options opt;
    if (!parse_args(argc, argv, opt)) return 1;

    BloomFilter bf(opt.m, opt.k);

    // load blacklist
    std::ifstream fin(opt.blacklist);
    if (!fin) {
        std::cerr << "Failed to open blacklist: " << opt.blacklist << "\n";
        return 1;
    }
    size_t count = 0;
    for (std::string line; std::getline(fin, line); ) {
        if (line.empty()) continue;
        bf.insert(prep(line, opt.normalize));
        ++count;
    }
    if (opt.stats) {
        std::cout << "Loaded: " << count << " entries\n";
        std::cout << "m=" << bf.size() << " bits, k=" << bf.hashCount() << "\n";
    }

    // simulate false positive rate
    if (opt.simulate) {
        std::cout << "Running false positive simulation...\n";
        run_simulation(bf, opt.normalize);
    }

    if (!opt.queries.empty()) {
        std::ifstream qin(opt.queries);
        if (!qin) {
            std::cerr << "Failed to open queries: " << opt.queries << "\n";
            return 1;
        }
        for (std::string q; std::getline(qin, q); ) {
            if (q.empty()) continue;
            bool maybe = bf.possibly_contains(prep(q, opt.normalize));
            std::cout << q << " -> " << (maybe ? "maybe (in blacklist)" : "not in blacklist") << "\n";
        }
        return 0;
    }

    // interactive mode
    std::cout << "bloom> type: check <url> | quit\n";
    std::string cmd;
    while (true) {
        std::cout << "bloom> ";
        if (!std::getline(std::cin, cmd)) break;
        if (cmd == "quit" || cmd == "exit") break;
        if (cmd.rfind("check ", 0) == 0) {
            std::string url = cmd.substr(6);
            bool maybe = bf.possibly_contains(prep(url, opt.normalize));
            std::cout << (maybe ? "maybe (in blacklist): recommend second check"
                                : "not in blacklist") << "\n";
        } else if (!cmd.empty()) {
            std::cout << "unknown command\n";
        }
    }
    return 0;
}
