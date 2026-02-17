# Mini Search Engine (DSA Project)

## Overview
This project is a **Mini Search Engine** built using core **Data Structures and Algorithms** in C++.  
No Machine Learning, NLP libraries, databases, or search frameworks are used.

The objective is to understand how a real search engine works internally — from **document preprocessing** to **indexing** and **ranking search results** efficiently.

---

## Dataset
- **20 Newsgroups Dataset**
- Around 20,000 text documents
- Each document belongs to one of 20 newsgroups

Expected structure:
dataset/20_newsgroups/<newsgroup>/<file>

---

## Key Features
- Text preprocessing (lowercasing, tokenization, stopword removal)
- Inverted index built from scratch
- Manual TF-IDF scoring
- Query term coverage boosting
- Top-K ranking using heap
- One-time indexing with index persistence
- Fast query execution on repeated runs

---
## Project Structure

```
searchengine/
├── dataset/
│   └── 20_newsgroups/
├── index_store/
│   └── index.bin
├── src/
│   ├── main.cpp
│   ├── preprocess.cpp / .h
│   ├── index.cpp / .h
│   ├── query.cpp / .h
│   ├── storage.cpp / .h
├── searchengine.exe
├── README.md
└── Performance_Report/
    ├── Search_Time_Analysis
    └── Memory_Usage_Observations
```


---

## How Indexing Works (One-Time)
- Each document is read and preprocessed
- Tokens are cleaned and stopwords are removed
- Term frequencies are counted per document
- An **inverted index** is created:
word → (document_id, term_frequency)
- IDF values are computed for all terms
- The complete index is saved to disk

On subsequent runs, the index is loaded directly and documents are **not reprocessed**.

---

## Query Processing (Detailed Explanation)

When a user enters a query, the following steps occur:

### 1. Query Preprocessing
The query is processed using the same rules as documents:
- Converted to lowercase
- Non-alphanumeric characters removed
- Stopwords filtered

This ensures consistency between documents and queries.

---

### 2. TF-IDF Scoring
For each query term:
- The inverted index is accessed
- For every document containing the term:
- **Term Frequency (TF)** is computed as:
  ```
  TF = log(1 + term_frequency)
  ```
- **Inverse Document Frequency (IDF)** is:
  ```
  IDF = log(total_documents / document_frequency)
  ```
- Each document accumulates TF-IDF scores across all query terms

This favors documents where query terms appear more frequently and are more informative.

---

### 3. Query Term Coverage
To prioritize documents that match **more query words**, a coverage factor is used:

coverage = matched_query_terms / total_query_terms

Final score is computed as:
final_score = tf-idf_score × (1 + coverage)

This ensures:
- Documents matching more query terms rank higher
- Partial matches are still included but ranked lower

---

### 4. Top-K Ranking
- A **min-heap** of size `K` is used
- Each document’s final score is pushed into the heap
- If heap size exceeds `K`, the lowest-scoring document is removed

This avoids sorting all results and keeps ranking efficient.

---

## Time Complexity

### Index Construction
- Preprocessing + indexing: **O(T)**  
  (T = total number of tokens)
- IDF computation: **O(V)**  
  (V = vocabulary size)

### Query Processing
- Scoring: **O(P)**
- Ranking: **O(P log K)**  
  (P = total postings scanned, K = number of results)

---

## Performance Notes
- First run on Windows may take a few minutes due to filesystem overhead
- Indexing is performed **only once**
- Subsequent runs load the index and answer queries in milliseconds

---

## Compile & Run

### Compile
```bash
g++ -std=gnu++17 -O2 src/*.cpp -o searchengine.exe
```

### Run
```bash
./searchengine.exe
```

Type `exit` to quit the program.
