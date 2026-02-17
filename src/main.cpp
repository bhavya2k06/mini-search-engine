#include <bits/stdc++.h>
#include <filesystem>
#include "preprocess.h"
#include "index.h"
#include "query.h"
#include "storage.h"

using namespace std;
namespace fs = filesystem;

int main() {

    string dataset_root = "dataset/20_newsgroups/";
    string index_file   = "index_store/index.bin";
   unordered_set<string> stopwords = {
    "a","about","above","after","again","against","all","am","an","and",
    "any","are","as","at","be","because","been","before","being","below",
    "between","both","but","by","could","did","do","does","doing","down",
    "during","each","few","for","from","further","had","has","have","having",
    "he","her","here","hers","herself","him","himself","his","how","i",
    "if","in","into","is","it","its","itself","just","me","more","most",
    "my","myself","no","nor","not","now","of","off","on","once","only",
    "or","other","our","ours","ourselves","out","over","own","same","she",
    "should","so","some","such","than","that","the","their","theirs",
    "them","themselves","then","there","these","they","this","those",
    "through","to","too","under","until","up","very","was","we","were",
    "what","when","where","which","while","who","whom","why","with","you",
    "your","yours","yourself","yourselves"
};

    vector<string> doc_paths;

    if (!load_index(index_file, inverted_index, idf, doc_paths)) {

        fs::create_directories("index_store");

        inverted_index.reserve(200000);
        document_frequency.reserve(200000);
        idf.reserve(200000);

        int doc_id = 0;

        auto t1 = chrono::high_resolution_clock::now();

        for (auto &group : fs::directory_iterator(dataset_root)) {
            for (auto &file : fs::directory_iterator(group.path())) {

                unordered_map<string,int> local_tf;
                preprocess_and_count(file.path().string(), local_tf, stopwords);

                string rel_path =
                    group.path().filename().string() + "/" +
                    file.path().filename().string();

                doc_paths.push_back(rel_path);

                index_document(doc_id, local_tf);
                doc_id++;
            }
        }

        auto t2 = chrono::high_resolution_clock::now();
        compute_idf(doc_id);
        auto t3 = chrono::high_resolution_clock::now();

        save_index(index_file, inverted_index, idf, doc_paths);

        cout << "Documents indexed: " << doc_id << endl;
        cout << "Indexing time: "
             << chrono::duration_cast<chrono::seconds>(t2 - t1).count()
             << " sec\n";
        cout << "IDF time: "
             << chrono::duration_cast<chrono::milliseconds>(t3 - t2).count()
             << " ms\n";
    } else {
        cout << "Index loaded from disk\n";
    }

    while (true) {
        string q;
        cout <<  "Enter Your Query (type exit for ending process) : ";
        getline(cin, q);
        if (q == "exit") break;

        vector<string> query_tokens;
        preprocess_query(q, query_tokens, stopwords);

        auto res = search_query(query_tokens,10);
        if(res.size()==0){
            cout<<"No results found "<<endl;
        }
        for (auto &p : res) {
            cout << doc_paths[p.first] << endl;
        }
    }

    return 0;
}


