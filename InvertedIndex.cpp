#include "InvertedIndex.h"
#include <sstream>
#include <algorithm>
#include <mutex>
#include <thread>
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

void InvertedIndex::UpdateDocumentBase(const std::vector<std::string>& input_docs) {
    docs = input_docs;
    freq_dictionary.clear();
    std::vector<std::thread> threads;
    std::mutex m;
    for (size_t doc_id = 0; doc_id < docs.size(); ++doc_id) {
        threads.emplace_back([this, &m, doc_id]() {
            std::map<std::string, size_t> local_count;
            auto words = SplitWords(docs[doc_id]);
            for (auto &w : words) {
                if (w.empty()) continue;
                local_count[w] += 1;
            }
            std::lock_guard<std::mutex> lg(m);
            for (auto &kv : local_count) {
                freq_dictionary[kv.first].push_back({doc_id, kv.second});
            }
        });
    }
    for (auto &t : threads) if (t.joinable()) t.join();
    for (auto &kv : freq_dictionary) {
        std::sort(kv.second.begin(), kv.second.end(), [](const Entry& a, const Entry& b){
            return a.doc_id < b.doc_id;
        });
    }
}

std::vector<Entry> InvertedIndex::GetWordCount(const std::string& word) {
    auto it = freq_dictionary.find(word);
    if (it == freq_dictionary.end()) return {};
    return it->second;
}