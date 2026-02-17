#ifndef INDEX_H
#define INDEX_H

#include <bits/stdc++.h>
using namespace std;

extern unordered_map<string, vector<pair<int,int>>> inverted_index;
extern unordered_map<string, int> document_frequency;
extern unordered_map<string, double> idf;

void index_document(
    int doc_id,
    unordered_map<string,int>& local_tf
);

void compute_idf(int total_documents);

#endif


