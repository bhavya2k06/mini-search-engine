#ifndef PREPROCESS_H
#define PREPROCESS_H

#include <bits/stdc++.h>
using namespace std;

void preprocess_and_count(
    const string& filepath,
    unordered_map<string,int>& local_tf,
    const unordered_set<string>& stopwords
);

void preprocess_query(
    const string& query,
    vector<string>& tokens,
    const unordered_set<string>& stopwords
);

#endif




