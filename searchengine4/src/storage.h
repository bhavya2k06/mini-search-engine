#ifndef STORAGE_H
#define STORAGE_H

#include <bits/stdc++.h>
using namespace std;

bool save_index(
    const string& filename,
    const unordered_map<string, vector<pair<int,int>>>& inverted_index,
    const unordered_map<string, double>& idf,
    const vector<string>& doc_paths
);

bool load_index(
    const string& filename,
    unordered_map<string, vector<pair<int,int>>>& inverted_index,
    unordered_map<string, double>& idf,
    vector<string>& doc_paths
);

#endif
