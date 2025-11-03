#include "ConverterJSON.h"
#include "InvertedIndex.h"
#include "SearchServer.h"
#include <iostream>

int main() {
    try {
        ConverterJSON conv;
        auto docs = conv.GetTextDocuments();
        InvertedIndex idx;
        idx.UpdateDocumentBase(docs);
        auto requests = conv.GetRequests();
        SearchServer srv(idx);
        auto answers_rel = srv.search(requests);
        std::vector<std::vector<std::pair<int,float>>> out;
        for (auto &vec : answers_rel) {
            std::vector<std::pair<int,float>> block;
            for (auto &r : vec) block.emplace_back(static_cast<int>(r.doc_id), r.rank);
            out.push_back(block);
        }
        conv.putAnswers(out);
        std::cout << "Done. answers.json written." << std::endl;
    } catch (std::exception &ex) {
        std::cerr << ex.what() << std::endl;
        return 1;
    }
    return 0;
}