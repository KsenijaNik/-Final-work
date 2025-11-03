#include "SearchServer.h"
#include "InvertedIndex.h"
#include <sstream>
#include <algorithm>
#include <map>
#include <set>
#include <cctype>

static std::vector<std::string> SplitWords(const std::string& text) {
    std::vector<std::string> words;
    std::string cur;
    for (char ch : text) {
        if (std::islower((unsigned char)ch) || std::isupper((unsigned char)ch)) {
            cur.push_back(std::tolower((unsigned char)ch));
        } else {
            if (!cur.empty()) words.push_back(cur);
            cur.clear();
        }
    }
    if (!cur.empty()) words.push_back(cur);
    return words;
}

std::vector<std::vector<RelativeIndex>> SearchServer::search(const std::vector<std::string>& queries_input) {
    std::vector<std::vector<RelativeIndex>> result;
    for (const auto &query : queries_input) {
        auto words = SplitWords(query);
        if (words.empty()) {
            result.push_back({});
            continue;
        }
        std::set<std::string> uniq(words.begin(), words.end());
        std::vector<std::string> uniq_vec(uniq.begin(), uniq.end());
        std::sort(uniq_vec.begin(), uniq_vec.end(), [this](const std::string &a, const std::string &b){
            auto va = _index.GetWordCount(a);
            auto vb = _index.GetWordCount(b);
            size_t sa = 0, sb = 0;
            for (auto &e: va) sa += e.count;
            for (auto &e: vb) sb += e.count;
            return sa < sb;
        });
        std::vector<Entry> first_list = _index.GetWordCount(uniq_vec[0]);
        std::map<size_t, size_t> doc_abs;
        for (auto &e : first_list) doc_abs[e.doc_id] = e.count;
        for (size_t i = 1; i < uniq_vec.size(); ++i) {
            auto list = _index.GetWordCount(uniq_vec[i]);
            std::set<size_t> docs_with_word;
            for (auto &e : list) docs_with_word.insert(e.doc_id);
            for (auto it = doc_abs.begin(); it != doc_abs.end(); ) {
                if (docs_with_word.find(it->first) == docs_with_word.end()) it = doc_abs.erase(it);
                else ++it;
            }
            for (auto &e : list) {
                if (doc_abs.find(e.doc_id) != doc_abs.end()) doc_abs[e.doc_id] += e.count;
            }
        }
        if (doc_abs.empty()) {
            result.push_back({});
            continue;
        }
        size_t max_abs = 0;
        for (auto &p : doc_abs) if (p.second > max_abs) max_abs = p.second;
        std::vector<RelativeIndex> rels;
        for (auto &p : doc_abs) {
            RelativeIndex r;
            r.doc_id = p.first;
            r.rank = max_abs ? static_cast<float>(p.second) / static_cast<float>(max_abs) : 0.0f;
            rels.push_back(r);
        }
        std::sort(rels.begin(), rels.end(), [](const RelativeIndex &a, const RelativeIndex &b){
            if (fabs(a.rank - b.rank) > 1e-6) return a.rank > b.rank;
            return a.doc_id < b.doc_id;
        });
        result.push_back(rels);
    }
    return result;
}