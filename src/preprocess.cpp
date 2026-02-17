#include "preprocess.h"
#include <fstream>
#include <cctype>

void preprocess_and_count(
    const string& filepath,
    unordered_map<string,int>& local_tf,
    const unordered_set<string>& stopwords
) {
    ifstream file(filepath);
    if (!file.is_open()) return;

    string line, word;

    while (getline(file, line)) {
        for (char c : line) {
            if (isalnum(c)) {
                word.push_back(tolower(c));
            } else {
                if (!word.empty()) {
                    if (!stopwords.count(word))
                        local_tf[word]++;
                    word.clear();
                }
            }
        }
        if (!word.empty()) {
            if (!stopwords.count(word))
                local_tf[word]++;
            word.clear();
        }
    }
}

void preprocess_query(
    const string& query,
    vector<string>& tokens,
    const unordered_set<string>& stopwords
) {
    string word;

    for (char c : query) {
        if (isalnum(c)) {
            word.push_back(tolower(c));
        } else {
            if (!word.empty()) {
                if (!stopwords.count(word))
                    tokens.push_back(word);
                word.clear();
            }
        }
    }

    if (!word.empty() && !stopwords.count(word))
        tokens.push_back(word);
}

