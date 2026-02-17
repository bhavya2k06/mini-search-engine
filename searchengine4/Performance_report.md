## Performance Report

This section analyzes the complete execution pipeline, from preprocessing and indexing to query answering.

---

### Case 1: Indexing Not Done (First Run)

During the first execution, the system performs full preprocessing and index construction.

**Steps involved:**
1. All documents are read from disk and preprocessed.
2. Tokens are cleaned, stopwords are removed, and term frequencies are computed.
3. An inverted index is built by inserting each token occurrence.
4. IDF values are computed for all unique terms.
5. The complete index is stored on disk.
6. Queries are processed only after indexing finishes.

Let:
- \( T \) = total number of tokens in the dataset  
- \( V \) = vocabulary size  
- \( P \) = postings accessed for a query  
- \( K \) = number of results returned  

**Time Analysis:**
- Preprocessing + indexing: \( O(T) \)
- IDF computation: \( O(V) \)
- Query answering: \( O(P \log K) \)

Since \( O(T) \) dominates, the first run takes significantly more time. This cost is paid only once.

---

### Case 2: Indexing Done (Subsequent Runs)

On later executions, the system skips preprocessing and indexing.

**Steps involved:**
1. The inverted index and IDF values are loaded from disk.
2. The query is preprocessed.
3. Only posting lists of query terms are traversed.
4. Top-\( K \) documents are selected using a heap.

**Time Analysis:**
- Index loading: linear in index size (much faster than preprocessing)
- Query preprocessing: \( O(Q) \)
- Scoring + ranking: \( O(P \log K) \)

Query performance depends on matched documents, not total dataset size, resulting in near-instant response times.

---

### Memory Usage Observations

- The inverted index stores one entry per token occurrence, leading to \( O(T) \) space usage.
- IDF and document frequency maps require \( O(V) \) space.
- Temporary maps used during query processing require \( O(P) \) space and are freed after each query.

Peak memory usage occurs during indexing. After indexing is complete, memory usage remains stable across queries.

---

### Overall Observation

The system intentionally trades higher memory usage for faster query execution. By performing preprocessing and indexing only once, it achieves efficient and scalable search performance on repeated runs.
