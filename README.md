# Campus Lost and Found Matcher

A C++17 lost and found application for Group 12. It has both a console interface and an HTML/CSS browser interface served by a local C++ backend. The shared core uses two manually managed doubly linked lists, a 101-bucket polynomial hash table with separate chaining, a pointer-based FIFO intake queue, deterministic 100-point matching, and stable merge sort. No external database is needed.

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

The web server renders `web/layout.html`, serves `web/styles.css`, and handles report forms entirely in C++. It uses a pinned copy of [cpp-httplib](https://github.com/yhirose/cpp-httplib) v0.18.7 under `third_party/` (MIT license). There is no JavaScript framework or separate service.

On Windows with MinGW, build and start from the project folder:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic web_server.cpp Core.cpp -lws2_32 -o campus_lost_found_web.exe
.\campus_lost_found_web.exe
```

On Linux or macOS, omit `-lws2_32` and name the output `campus_lost_found_web`.

With CMake, run `./build/campus_lost_found_web` (or `.\build\campus_lost_found_web.exe` on Windows) after building. Open [http://127.0.0.1:8080](http://127.0.0.1:8080). Use `--port 8081` if port 8080 is taken. Run from the project folder or CMake `build` folder so the `web/` assets are available. The server listens only on this computer. Every create, status update, and deletion saves the same `lost_data.txt` and `found_data.txt` files used by the console app. Do not run both interfaces at the same time against the same files.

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

For the browser flow, run `python web_tests.py .\campus_lost_found_web.exe web` after building. The test launches its own local server and checks report creation, ranked matches, search, status changes, deletion, reload, invalid dates, and CSRF protection. CMake/CTest also runs it automatically when Python is available.
