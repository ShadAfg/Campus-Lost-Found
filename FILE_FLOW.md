# PAF-IAST Lost and Found: file engineering flow

This guide follows the files in the ZIP. Start with `start_web_windows.cmd` to run the browser version, or `main.cpp` to study the console version. Both interfaces share the same C++ data model and algorithms.

## 1. File map

```text
start_web_windows.cmd      Windows launcher for the browser version
web/layout.html            Editable HTML page shell and main logo
web/styles.css             Editable browser styles
tools/embed_assets.py      Copies the HTML/CSS into WebAssets.h
WebAssets.h                Generated C++ strings for the HTML/CSS
web_server.cpp             C++ HTTP routes, forms, validation, page output
main.cpp                   C++ console menu and input/output
Models.h                   Date, Report, linked-list node, match result types
Core.h                     Public declarations for data structures and Catalog
Core.cpp                   Data structures, matching, searching, save/load
third_party/httplib.h      HTTP library used by web_server.cpp
third_party/httplib.LICENSE License for that HTTP library
campus_lost_found_web.exe  Prebuilt Windows browser server (ZIP only)
campus_lost_found.exe      Prebuilt Windows console program (ZIP only)
campus_lost_found_tests.exe Prebuilt core tests (ZIP only)
lost_data.txt              Active lost reports in the extracted ZIP
found_data.txt             Active found reports in the extracted ZIP
CMakeLists.txt             Builds three C++ programs and registers tests
tests.cpp                  Core and DSA behavior tests
web_tests.py               Browser-server integration tests
sample_data/               Example text records; not active until copied
README.md                  Build and launch instructions
QUICK_START.txt            Short ZIP launch instructions (ZIP only)
docs/ENGINEERING_FLOW.md   Detailed DSA, matching, and complexity guide
docs/Group12_Report.pdf    Group report (ZIP only)
docs/Group12_Slides.pptx   Group presentation (ZIP only)
```

The public GitHub repository contains source files. The downloaded project ZIP also includes the Windows `.exe` files, active example records, and group documents. `lost_data.txt` and `found_data.txt` are **read and updated in the folder from which the program runs**; they are deliberately absent from the public source repository. The two files in `sample_data/` are examples, not the active database. The group PDF and slides stay in the private ZIP and out of the public repository.

## 2. Which file calls which?

```mermaid
flowchart TD
    START[start_web_windows.cmd] --> EXE[campus_lost_found_web.exe]
    EXE -. compiled from .-> WS[web_server.cpp]
    WS --> HTTP[third_party/httplib.h]
    WS --> ASSET[WebAssets.h]
    HTML[web/layout.html] --> GEN[tools/embed_assets.py]
    CSS[web/styles.css] --> GEN
    GEN --> ASSET
    WS --> API[Core.h]
    CON[main.cpp] --> API
    API --> MODEL[Models.h]
    WS -. linked with .-> IMPL[Core.cpp]
    CON -. linked with .-> IMPL
    IMPL --> MODEL
    IMPL <--> DATA[lost_data.txt and found_data.txt]
```

`#include` brings declarations or embedded assets into a source file. The compiler then compiles `web_server.cpp` or `main.cpp` together with `Core.cpp` and links them into separate executables. The browser does not run the C++ files directly; its requests are handled by the compiled `campus_lost_found_web.exe`.

## 3. Browser path: from click to saved report

1. **Launch:** `start_web_windows.cmd` changes to the ZIP's extracted folder, starts `campus_lost_found_web.exe` (or builds it if missing and `g++` is available), and opens `http://127.0.0.1:8080`.
2. **Serve the page:** `web_server.cpp` receives `GET /` or `GET /new` through `third_party/httplib.h`. It fills placeholders in the HTML string from `WebAssets.h` and serves CSS from that same header. The editable originals are `web/layout.html` and `web/styles.css`.
3. **Submit:** The browser sends the form to `POST /reports`. `web_server.cpp` checks the form token, campus location choice, and date, then fills a `Report` defined in `Models.h`.
4. **Enter the core:** `web_server.cpp` calls `Catalog::enqueue` and `Catalog::processQueue`, declared in `Core.h` and implemented in `Core.cpp`. The FIFO queue accepts the report; validation runs; the next `L` or `F` ID is assigned.
5. **Index and save:** `Core.cpp` appends the report node to the lost or found doubly linked list and inserts an ID-to-node pointer in the hash table. `Catalog::save` writes the active `lost_data.txt` and `found_data.txt` in the current working folder.
6. **Show matches:** The server redirects to `/report/L101` or `/report/F101`. `Catalog::matches` scans the opposite list, scores candidates, filters below 45 points, and merge-sorts the remaining results. `web_server.cpp` renders the ranked list.

For search, the path is `browser GET /?q=...` → `web_server.cpp` → `Catalog::search` in `Core.cpp` → both linked lists → HTML results. For an exact report ID, it is `GET /report/ID` → `Catalog::find` → hash table → report page. Status and delete forms call `Catalog::setStatus` or `Catalog::erase`, then save the text files.

## 4. Console path

```text
campus_lost_found.exe
  -> main.cpp menu and keyboard input
  -> Report in Models.h
  -> Catalog methods declared in Core.h
  -> algorithms and structures in Core.cpp
  -> lost_data.txt / found_data.txt
  -> printed matches and report details
```

The console and web programs are two separate processes with the same core code. Run one at a time in the same folder because each keeps its own in-memory catalog and writes the same data files. The web program saves after each create, status change, or delete. The console saves on menu option 9 or exit.

## 5. Where each DSA concept lives

| Concept | Declaration | Implementation | Used when |
| --- | --- | --- | --- |
| Doubly linked lists | `Models.h` (`ItemNode`), `Core.h` (`DoublyLinkedList`) | `Core.cpp` | Store lost and found reports; traverse, append, unlink |
| Chained hash table | `Core.h` (`IDHashTable`) | `Core.cpp` | Find, update, and delete by report ID |
| FIFO queue | `Core.h` (`ReportQueue`) | `Core.cpp` | Process newly submitted reports in arrival order |
| Matching score | `Models.h` (`MatchResult`), `Core.h` (`Matcher`) | `Core.cpp` | Compare a lost report with found reports |
| Stable merge sort | `Core.h` (`mergeSortMatches`) | `Core.cpp` | Rank qualifying candidates by descending score |
| Persistent text files | `Core.h` (`Catalog::save/load`) | `Core.cpp` | Rebuild the lists and hash table after restart |

The full rules, invariants, examples, and time costs are in [`docs/ENGINEERING_FLOW.md`](docs/ENGINEERING_FLOW.md).

## 6. Build, edit, and test path

| If you change... | Do this next | Why |
| --- | --- | --- |
| `web/layout.html` or `web/styles.css` | Run `python tools/embed_assets.py`, then rebuild the web executable | `WebAssets.h` embeds those files at compile time |
| `Models.h`, `Core.h`, or `Core.cpp` | Rebuild both programs and run core and web tests | Both interfaces use the shared core |
| `web_server.cpp` | Rebuild the web executable and run `web_tests.py` | HTTP behavior is in that file |
| `main.cpp` | Rebuild the console executable and try its menu | Console behavior is in that file |
| `tests.cpp` or `web_tests.py` | Rebuild/run the relevant tests | Test files are not part of normal app execution |

`CMakeLists.txt` defines the builds for `campus_lost_found`, `campus_lost_found_web`, and `campus_lost_found_tests`. CTest runs `tests.cpp`, `web_tests.py`, and the embedded-assets sync check when Python is available. The `.exe` files are build outputs; edit their `.cpp`, `.h`, HTML, or CSS sources instead.
