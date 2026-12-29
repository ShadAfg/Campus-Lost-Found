# PAF-IAST Lost and Found: engineering flow

This document explains the running C++17 implementation, not just the proposed design. The browser interface and console menu call the same `Catalog` and data structure code. The browser is local to `127.0.0.1`; the HTML/CSS is compiled into `WebAssets.h`, while `web/layout.html` and `web/styles.css` remain the editable sources.

For a file-by-file map of the ZIP, start with [`FILE_FLOW.md`](../FILE_FLOW.md).

## 1. End-to-end architecture

```mermaid
flowchart LR
    U[Student or desk operator] --> UI{Interface}
    UI -->|HTML form| W[Local C++ web server]
    UI -->|Menu input| C[C++ console]
    W --> CAT[Catalog controller]
    C --> CAT
    CAT --> Q[Pointer-based FIFO queue]
    Q --> LL[Lost and found doubly linked lists]
    LL <-->|direct ItemNode pointer| H[Chained hash table by report ID]
    CAT --> M[Rule-based matcher]
    M --> S[Stable merge sort]
    CAT <-->|save and load| F[Two local text files]
```

The main data structure definitions are in [`Models.h`](../Models.h) and [`Core.h`](../Core.h); their implementations are in [`Core.cpp`](../Core.cpp). [`web_server.cpp`](../web_server.cpp) handles HTTP forms and page rendering. [`main.cpp`](../main.cpp) handles the console menu. The application uses no external database.

## 2. What happens when a report is created

1. **Capture:** The operator chooses Lost (`L`) or Found (`F`) and enters the item, category, color, description, location, date, name, and contact. The browser offers STC floors 1–2 and A1, A2, B1, B2, C1, C2 floors 1–5, plus Other area and an optional room or landmark. It converts the date to the core `Date` type. The console accepts a text location and `DD-MM-YYYY` date.
2. **Validate:** The browser checks its location choice and date. `validateReport` then requires a valid type, name, category, location, reporter, contact, date, and status. Invalid reports are rejected without entering storage.
3. **Queue:** `Catalog::enqueue` places a copy of the report at the rear of `ReportQueue`. `Catalog::processQueue` removes from the front. A batch therefore commits in arrival order, regardless of type. Each queue operation changes only a few pointers.
4. **Assign ID:** A valid lost report receives the next `L` ID; a found report receives the next `F` ID. Both sequences start at 101. The hash table rejects duplicate IDs.
5. **Store:** `DoublyLinkedList::append` creates one `ItemNode` on the heap and links it to the tail of either `lost_` or `found_`. `IDHashTable::insert` adds a hash node that holds the ID and a *pointer to that same item node*. It does not copy the report into the index.
6. **Persist and show:** The browser saves both lists after creation and opens the new report page with ranked possible matches. The console shows the new ID and matches, then saves when asked or on exit.

The important invariant is: **every live report is in exactly one list and has exactly one hash entry pointing to its node**. `ItemNode::prev` and `ItemNode::next` allow an already located node to be unlinked without shifting any other report.

```text
lost_:   L101 <-> L102 <-> L103
found_:  F101 <-> F102
index:   "L102" --> pointer to the L102 node in lost_
```

## 3. Finding and changing reports

| User action | Data structure path | Why this method |
| --- | --- | --- |
| Open an exact ID | Polynomial hash of ID, then traverse that bucket's collision chain | Average constant-time lookup; no full catalog scan |
| Search item/category/location text | Traverse both linked lists and compare normalized text | Substring searches have no single sorted key |
| Show catalog or statistics | Traverse list nodes from head to tail | Every report must be counted or displayed |
| Change status | Hash lookup, then edit the report inside the found node | The list and index continue to reference the same object |
| Delete by ID | Hash lookup, remove hash entry, unlink and free list node | No dangling index pointer remains |

The hash function uses a polynomial rolling update, `hash = (hash * 31 + byte) % 101`. Separate chaining means two IDs can share a bucket without replacing each other. `IDHashTable::find`, `insert`, and `erase` traverse only the selected chain. A very crowded bucket can still take linear time.

Statuses are `ACTIVE`, `MATCHED_PENDING`, and `RETURNED`. A returned report remains visible in the catalog but is omitted from future match scans. The application presents leads; a human must verify ownership before marking an item returned. It does not automatically pair two reports or change their statuses.

## 4. How matching works

1. Find the target report through the hash table. If missing or returned, there are no candidates.
2. Traverse only the *opposite* list: lost targets inspect found reports; found targets inspect lost reports. Skip returned candidates.
3. For each candidate, `Matcher::score` creates a `MatchResult` with a total and six separate criterion points. Text normalization lowercases and replaces punctuation with spaces. Name and description comparisons remove common stop words and use token overlap; a four-character prefix can catch minor word variants.
4. Keep only results with at least **45/100** points in a dynamic `std::vector<MatchResult>`.
5. `mergeSortMatches` splits the vector recursively and merges it in descending score order. On equal scores it chooses the left result first (`>=`), preserving the original list arrival order.
6. Show the rank, score, confidence tier, and all six criterion scores so a person can inspect the reasoning.

| Criterion | Maximum | Main rule |
| --- | ---: | --- |
| Category | 25 | Exact category 25; selected related categories 10 |
| Item name | 30 | Exact 30; substring 22; otherwise proportional token overlap |
| Color | 15 | Exact 15; partial overlap 8; missing value 5; conflict 0 |
| Description | 15 | Proportional token overlap; if either is empty, neutral 7 |
| Location | 10 | Exact 10; same known campus block at a different floor/room 6; different known blocks 0; legacy free-text locations use meaningful token overlap |
| Date | 5 | Found 0–3 days after lost: 5; 4–14 days: 3; later: 1; found before lost: 0 |

For location comparison, generic words such as “floor” and “room” are ignored. For example, `A1 - 2nd floor` versus `A1 - 4th floor` earns 6, while `A1 - 2nd floor - Room 204` versus `B2 - 2nd floor - Room 204` earns 0. This prevents a shared floor or room number from pretending to be a shared building.

Scores **75–100** are a high-confidence lead, **55–74** moderate, and **45–54** possible. These are rules for ranking, not proof that two reports describe the same physical item. A fully identical pair with both descriptions empty receives 92 points: 25 + 30 + 15 + 7 + 10 + 5.

## 5. Save, reload, and memory lifetime

`Catalog::save` traverses the lists and writes `lost_data.txt` and `found_data.txt` in the current working directory. Each line has pipe-delimited fields; pipes, backslashes, and line breaks inside fields are escaped. `Catalog::load` validates rows, rejects duplicate IDs, reconstructs both lists and the hash table, and sets each next-ID counter above the highest loaded ID. Files are storage only; the active data structures remain in memory.

On deletion, the hash node and item node are both freed. When the process ends, the queue, hash table, and lists release their remaining nodes through their destructors. The browser server holds a mutex while accessing `Catalog`, so concurrent HTTP requests cannot mutate or read it mid-update. It also uses a form token for POST requests and escapes report text before displaying it as HTML.

**Current limit:** counters are reconstructed from existing rows. If the highest ID is deleted, that number can be reused after a restart. Keep exported records and references in mind if changing this behavior. The two text files are saved separately, so they are not an atomic transaction. The server listens locally; running the console and browser processes against the same files at once is unsupported.

## 6. Cost model

Let `n` be all stored reports, `o` the number in the opposite list, `m` qualifying matches, `q` queued reports, `c` the length of a hash collision chain, and `S` the cost of comparing the relevant strings. String copies and normalization also cost time proportional to their input length.

| Operation | Typical time | Worst time | Extra memory |
| --- | --- | --- | --- |
| Queue enqueue/dequeue | O(1) pointer work | O(1) pointer work | O(1) per queued node; O(q) total |
| List append | O(1) pointer work | O(1) pointer work | O(1) node |
| Exact ID lookup | O(1) average for short IDs | O(c), up to O(n) | O(n) index overall |
| Delete once node is found | O(1) list unlink | O(1) list unlink | Frees one item node |
| Keyword search | O(n × string work) | O(n × string work) | O(number of hits) |
| Match one target | O(o × S) scan | O(o × S) scan | O(m) results |
| Stable merge sort | O(m log m) | O(m log m) | O(m) scratch array |
| Save or load | O(n × record length) average | Hash collisions can make load slower | O(n) stored nodes |

## 7. A short demonstration sequence

1. Start the browser server and open `http://127.0.0.1:8080`.
2. Create lost report `L101` for a calculator at `A1 - 2nd floor`.
3. Create found report `F101` for a matching calculator at the same area, with a compatible later date.
4. Open either report. Point to the category/name/color/description/location/date breakdown and explain the 45-point filter and stable ranking.
5. Search for “calculator” to show a linked-list traversal. Open `L101` to demonstrate indexed ID lookup.
6. Mark the lead `MATCHED_PENDING`; after physical verification, mark it `RETURNED` and show that it no longer appears in matches.
7. Restart the program and show that the records and statuses were reconstructed from text files.

[`tests.cpp`](../tests.cpp) checks dates, queue order, IDs, scoring, location behavior, tie stability, deletion, persistence, and a 1,000-report dataset. [`web_tests.py`](../web_tests.py) launches the real C++ server and checks the browser flow, validation, reload, and form-token protection. CMake runs both test suites through CTest.
