#include "query.h"
#include "index.h"
#include <cmath>

vector<pair<int,double>> search_query(
    const vector<string>& query_tokens,
    int k
) {
    unordered_map<int,double> score;
    unordered_map<int,int> matched;

    for (const string& word : query_tokens) {
        if (!idf.count(word)) continue;

        for (auto &p : inverted_index[word]) {
            int doc = p.first;
            int tf  = p.second;

            score[doc] += log(1 + tf) * idf[word];
            matched[doc]++;
        }
    }

    int q_terms = query_tokens.size();
    if (q_terms == 0) return {};

    priority_queue<
        pair<double,int>,
        vector<pair<double,int>>,
        greater<>
    > heap;

    for (const auto &p : score) {
        int doc = p.first;
        double tfidf = p.second;
        double coverage = (double) matched[doc] / q_terms;
        double final_score = tfidf * (1.0 + coverage);

        heap.push({final_score, doc});
        if ((int)heap.size() > k)
            heap.pop();
    }

    vector<pair<int,double>> result;
    while (!heap.empty()) {
        result.push_back({heap.top().second, heap.top().first});
        heap.pop();
    }

    reverse(result.begin(), result.end());
    return result;
}



