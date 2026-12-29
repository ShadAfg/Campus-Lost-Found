#include "Core.h"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <chrono>
#include <filesystem>
#include <iostream>

static Report sample(char type, const std::string& name, Date date = {10, 12, 2026}) {
    Report r;
    r.type = type;
    r.itemName = name;
    r.category = "Electronics";
    r.color = "Black";
    r.location = "Library";
    r.studentName = "Student";
    r.contact = "student@example.edu";
    r.date = date;
    return r;
}

int main() {
    Date date;
    assert(parseDate("29-02-2024", date));
    assert(!parseDate("29-02-2025", date));
    assert(!parseDate("31-04-2026", date));
    assert(!parseDate("10-12-2026 extra", date));
    assert(normalize(" Black,  CASIO--Calculator! ") == "black casio calculator");

    Report locationTarget = sample('L', "Calculator");
    ItemNode locationCandidate;
    locationCandidate.report = sample('F', "Calculator");
    locationTarget.location = "A1 - 2nd floor";
    locationCandidate.report.location = "A1 - 4th floor";
    assert(Matcher::score(locationTarget, &locationCandidate).breakdown[4] == 6);
    locationCandidate.report.location = "B2 - 2nd floor";
    assert(Matcher::score(locationTarget, &locationCandidate).breakdown[4] == 0);
    locationTarget.location = "A1 - 2nd floor - Room 204";
    locationCandidate.report.location = "B2 - 2nd floor - Room 204";
    assert(Matcher::score(locationTarget, &locationCandidate).breakdown[4] == 0);
    locationCandidate.report.location = locationTarget.location;
    assert(Matcher::score(locationTarget, &locationCandidate).breakdown[4] == 10);

    Catalog c;
    c.enqueue(sample('L', "Casio Scientific Calculator"));
    c.enqueue(sample('L', "Second item"));
    std::vector<std::string> errors;
    auto ids = c.processQueue(errors);
    assert(errors.empty() && ids.size() == 2 && ids[0] == "L101" && ids[1] == "L102");
    assert(c.find("L101") && c.find("L102") && !c.find("L999"));

    Report identical = sample('F', "Casio Scientific Calculator", {11, 12, 2026});
    c.enqueue(identical);
    c.enqueue(sample('F', "Casio Scientific Calculator", {11, 12, 2026}));
    c.enqueue(sample('F', "Red Leather Wallet", {11, 12, 2026}));
    ids = c.processQueue(errors);
    assert(ids.size() == 3 && ids[0] == "F101" && ids[1] == "F102" && ids[2] == "F103");
    auto matches = c.matches("L101");
    assert(matches.size() >= 2);
    assert(matches[0].candidate->report.id == "F101");
    assert(matches[1].candidate->report.id == "F102");
    assert(matches[0].score == 92); // 25 + 30 + 15 + 7 + 10 + 5
    assert(matches[0].breakdown[0] == 25 && matches[0].breakdown[5] == 5);
    assert(c.search("library").size() == 5);

    assert(c.setStatus("F101", "RETURNED"));
    assert(c.matches("L101")[0].candidate->report.id == "F102");
    assert(c.erase("F103") && !c.find("F103") && c.foundCount() == 2);
    assert(!c.erase("F103"));

    // A file round trip also tests escaped pipes and backslashes.
    std::filesystem::path dir = std::filesystem::temp_directory_path() / "campus_lost_found_cpp_test";
    std::filesystem::create_directories(dir);
    Report special = sample('L', "USB | Flash\\Drive");
    c.enqueue(special);
    ids = c.processQueue(errors);
    assert(ids.size() == 1 && ids[0] == "L103");
    std::string error;
    assert(c.save(dir.string(), error));
    Catalog loaded;
    assert(loaded.load(dir.string(), error));
    assert(loaded.find("L103") && loaded.find("L103")->report.itemName == special.itemName);
    assert(loaded.find("F101") && loaded.find("F101")->report.status == "RETURNED");
    loaded.enqueue(sample('F', "Another"));
    ids = loaded.processQueue(errors);
    assert(ids.size() == 1 && ids[0] == "F103");
    std::filesystem::remove(dir / "lost_data.txt");
    std::filesystem::remove(dir / "found_data.txt");
    std::filesystem::remove(dir);

    // Stress ordinary chained hash lookups and match sorting with 1000 reports.
    Catalog big;
    for (int i = 0; i < 500; ++i) {
        big.enqueue(sample('L', "Calculator " + std::to_string(i)));
        big.enqueue(sample('F', "Calculator " + std::to_string(i), {11, 12, 2026}));
    }
    ids = big.processQueue(errors);
    assert(ids.size() == 1000 && errors.empty());
    assert(big.find("L600") && big.find("F600"));
    auto start = std::chrono::steady_clock::now();
    auto ranked = big.matches("L101");
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - start).count();
    assert(!ranked.empty() && ranked[0].candidate->report.id == "F101");
    for (std::size_t i = 1; i < ranked.size(); ++i) assert(ranked[i-1].score >= ranked[i].score);
    std::cout << "All core tests passed. 500 candidate scan: " << elapsed << " ms\n";
}
