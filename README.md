# PAF-IAST Lost and Found Matcher

A C++17 lost and found application for Group 12. It has both a console interface and an HTML/CSS browser interface served by a local C++ backend. The shared core uses two manually managed doubly linked lists, a 101-bucket polynomial hash table with separate chaining, a pointer-based FIFO intake queue, deterministic 100-point matching, and stable merge sort. No external database is needed.

Start with the [file engineering flow](FILE_FLOW.md) to see how every file in the ZIP connects. The [DSA engineering flow](docs/ENGINEERING_FLOW.md) explains the data path, scoring rules, time costs, and a viva demonstration sequence.

## Build and run

With GCC or MinGW from this folder:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp Core.cpp -o campus_lost_found.exe
.\campus_lost_found.exe
```

Or with CMake:

```powershell
cmake -S . -B build
cmake --build build
```

### Browser interface

The web server handles report forms entirely in C++. Its HTML and CSS are embedded in `WebAssets.h`, so the executable runs without separate web files. The editable sources remain in `web/layout.html` and `web/styles.css`; after changing them, run `python tools/embed_assets.py` before rebuilding. The CI test checks that the embedded copy matches. The server uses a pinned copy of [cpp-httplib](https://github.com/yhirose/cpp-httplib) v0.18.7 under `third_party/` (MIT license). There is no JavaScript framework or separate service.

**Windows ZIP download:** extract the complete ZIP, then double-click `start_web_windows.cmd`. It uses the included executable when present and opens your browser at [http://127.0.0.1:8080](http://127.0.0.1:8080). A source-only GitHub download builds the executable first if MinGW `g++` is installed. Keep the server window open while using the site.

On Windows with MinGW, build and start from the project folder:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic web_server.cpp Core.cpp -lws2_32 -o campus_lost_found_web.exe
.\campus_lost_found_web.exe
```

On Linux or macOS, omit `-lws2_32` and name the output `campus_lost_found_web`.

With CMake, run `./build/campus_lost_found_web` (or `.\build\campus_lost_found_web.exe` on Windows) after building. Open [http://127.0.0.1:8080](http://127.0.0.1:8080). Use `--port 8081` if port 8080 is taken. Run from the folder where you want data saved. The server listens only on this computer; GitHub does not host a public copy of this C++ server. Every create, status update, and deletion saves the same `lost_data.txt` and `found_data.txt` files used by the console app. Do not run both interfaces at the same time against the same files. Opening `web/layout.html` directly in a browser will not run the application.

The `sample_data/` folder has fictional demo reports. To load them, copy its two `.txt` files into the folder where you start the server, then restart the server. Keep your own data files backed up before replacing them.

The web report form offers STC floors 1–2 and floors 1–5 in A1, A2, B1, B2, C1, and C2. Choose **Other campus area** for libraries, cafeterias, or places outside those blocks. An optional room or landmark is stored with the selected location. Existing reports with free-text locations still load and display.

Run the program from the folder where you want its data files. It loads `lost_data.txt` and `found_data.txt` from the current working directory when present and saves both on exit or menu option 9. The files are pipe delimited and escape pipes, backslashes, and line breaks in fields. IDs start at `L101` and `F101`, continue after reload, and are never reused in the same session.

## Menu

1. Add a lost or found report. Input goes through the FIFO queue, then validation and ID assignment. The app immediately shows suggested matches.
2. Show the catalog.
3. Find a report by ID via the hash table.
4. Search names, categories, or locations.
5. Rank matching opposite-type reports. The table shows each of the six scoring criteria.
6. Set `ACTIVE`, `MATCHED_PENDING`, or `RETURNED`. Staff should verify ownership before setting `RETURNED`.
7. Delete a report from its linked list and the hash index.
8. Show statistics.
9. Save without exiting.
10. Enter multiple reports into the FIFO intake queue, then process them in arrival order.
0. Save and exit.

Only `RETURNED` reports are omitted from matching. Matches at 45 points or higher are shown. Equal scores keep the original intake order. The score uses category (25), name (30), color (15), description (15), location (10), and date (5). Missing descriptions get 7 neutral points; missing color gets 5. The app presents candidates for human review and never claims proof of ownership.

## Run tests

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests.cpp Core.cpp -o campus_lost_found_tests.exe
.\campus_lost_found_tests.exe
```

Tests cover valid and invalid dates, normalization, FIFO IDs, hash lookup and deletion, score breakdown, stable tie order, status filtering, persistence including escaped text, counter restoration, and a 1,000-report dataset.

For the browser flow, run `python web_tests.py .\campus_lost_found_web.exe` after building. The test launches its own local server without separate assets and checks report creation, ranked matches, search, status changes, deletion, reload, invalid dates, and CSRF protection. CMake/CTest also runs it automatically when Python is available.
