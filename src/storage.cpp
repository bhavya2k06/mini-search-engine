#include "storage.h"
#include <fstream>

bool save_index(
    const string& filename,
    const unordered_map<string, vector<pair<int,int>>>& inverted_index,
    const unordered_map<string, double>& idf,
    const vector<string>& doc_paths
) {
    ofstream out(filename, ios::binary);
    if (!out.is_open()) return false;

    int word_count = inverted_index.size();
    out.write((char*)&word_count, sizeof(word_count));

    for (auto &p : inverted_index) {
        int len = p.first.size();
        out.write((char*)&len, sizeof(len));
        out.write(p.first.c_str(), len);

        int postings = p.second.size();
        out.write((char*)&postings, sizeof(postings));
        for (auto &x : p.second) {
            out.write((char*)&x.first, sizeof(int));
            out.write((char*)&x.second, sizeof(int));
        }
    }

    int idf_count = idf.size();
    out.write((char*)&idf_count, sizeof(idf_count));
    for (auto &p : idf) {
        int len = p.first.size();
        out.write((char*)&len, sizeof(len));
        out.write(p.first.c_str(), len);
        out.write((char*)&p.second, sizeof(double));
    }

    int docs = doc_paths.size();
    out.write((char*)&docs, sizeof(docs));
    for (auto &s : doc_paths) {
        int len = s.size();
        out.write((char*)&len, sizeof(len));
        out.write(s.c_str(), len);
    }

    return true;
}

bool load_index(
    const string& filename,
    unordered_map<string, vector<pair<int,int>>>& inverted_index,
    unordered_map<string, double>& idf,
    vector<string>& doc_paths
) {
    ifstream in(filename, ios::binary);
    if (!in.is_open()) return false;

    inverted_index.clear();
    idf.clear();
    doc_paths.clear();

    int word_count;
    in.read((char*)&word_count, sizeof(word_count));

    for (int i = 0; i < word_count; i++) {
        int len;
        in.read((char*)&len, sizeof(len));
        string word(len, ' ');
        in.read(&word[0], len);

        int postings;
        in.read((char*)&postings, sizeof(postings));
        vector<pair<int,int>> vec(postings);
        for (int j = 0; j < postings; j++) {
            in.read((char*)&vec[j].first, sizeof(int));
            in.read((char*)&vec[j].second, sizeof(int));
        }
        inverted_index[word] = vec;
    }

    int idf_count;
    in.read((char*)&idf_count, sizeof(idf_count));
    for (int i = 0; i < idf_count; i++) {
        int len;
        in.read((char*)&len, sizeof(len));
        string word(len, ' ');
        in.read(&word[0], len);

        double val;
        in.read((char*)&val, sizeof(val));
        idf[word] = val;
    }

    int docs;
    in.read((char*)&docs, sizeof(docs));
    doc_paths.resize(docs);
    for (int i = 0; i < docs; i++) {
        int len;
        in.read((char*)&len, sizeof(len));
        doc_paths[i].resize(len);
        in.read(&doc_paths[i][0], len);
    }

    return true;
}
