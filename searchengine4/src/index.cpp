#include "index.h"
#include <cmath>

unordered_map<string, vector<pair<int,int>>> inverted_index;
unordered_map<string, int> document_frequency;
unordered_map<string, double> idf;

void index_document(
    int doc_id,
    unordered_map<string,int>& local_tf
) {
    for (auto &p : local_tf) {
        inverted_index[p.first].push_back({doc_id, p.second});
        document_frequency[p.first]++;
    }
}

void compute_idf(int total_documents) {
    for (auto &p : document_frequency) {
        idf[p.first] = log((double)total_documents / p.second);
    }
}

