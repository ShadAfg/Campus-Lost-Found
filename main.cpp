#include "Core.h"
#include <iomanip>
#include <iostream>
#include <sstream>

static std::string ask(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

static std::string upper(std::string value) {
    for (char& c : value) if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    return value;
}

static std::string shortText(const std::string& value, std::size_t limit) {
    return value.size() <= limit ? value : value.substr(0, limit - 3) + "...";
}

static void row(const Report& r) {
    std::cout << std::left << std::setw(8) << r.id << std::setw(8) << (r.type == 'L' ? "LOST" : "FOUND")
              << std::setw(26) << shortText(r.itemName, 25)
              << std::setw(18) << shortText(r.category, 17)
              << std::setw(23) << shortText(r.location, 22)
              << std::setw(18) << r.status << formatDate(r.date) << '\n';
}

static void tableHeader() {
    std::cout << std::left << std::setw(8) << "ID" << std::setw(8) << "TYPE"
              << std::setw(26) << "ITEM" << std::setw(18) << "CATEGORY"
              << std::setw(23) << "LOCATION" << std::setw(18) << "STATUS" << "DATE\n"
              << std::string(112, '-') << '\n';
}

static void details(const Report& r) {
    std::cout << "\nReport ID:    " << r.id << " (" << (r.type == 'L' ? "Lost" : "Found") << ")\n"
              << "Item:         " << r.itemName << "\nCategory:     " << r.category
              << "\nColor:        " << (r.color.empty() ? "Unspecified" : r.color)
              << "\nDescription:  " << (r.description.empty() ? "None" : r.description)
              << "\nLocation:     " << r.location << "\nDate:         " << formatDate(r.date)
              << "\nReporter:     " << r.studentName << "\nContact:      " << r.contact
              << "\nStatus:       " << r.status << "\n";
}

static void showMatches(const Catalog& catalog, const std::string& id) {
    const ItemNode* target = catalog.find(id);
    if (!target) { std::cout << "No record found with ID " << id << ".\n"; return; }
    if (target->report.status == "RETURNED") {
        std::cout << "This report is returned and excluded from matching.\n"; return;
    }
    auto results = catalog.matches(id);
    if (results.empty()) { std::cout << "No candidates reached the 45-point threshold.\n"; return; }
    std::cout << "\nRanked matches for " << id << " (Cat/Name/Color/Desc/Loc/Date):\n";
    std::cout << std::left << std::setw(6) << "RANK" << std::setw(8) << "ID"
              << std::setw(27) << "ITEM" << std::setw(9) << "SCORE"
              << std::setw(22) << "CONFIDENCE" << "BREAKDOWN\n" << std::string(97, '-') << '\n';
    for (std::size_t i = 0; i < results.size(); ++i) {
        const MatchResult& match = results[i];
        const char* tier = match.score >= 75 ? "High" : match.score >= 55 ? "Moderate" : "Possible";
        std::cout << std::left << std::setw(6) << i + 1 << std::setw(8) << match.candidate->report.id
                  << std::setw(27) << shortText(match.candidate->report.itemName, 26)
                  << std::setw(9) << match.score << std::setw(22) << tier;
        for (std::size_t j = 0; j < match.breakdown.size(); ++j)
            std::cout << (j ? "/" : "") << match.breakdown[j];
        std::cout << '\n';
    }
    std::cout << "Verify ownership in person before marking an item RETURNED.\n";
}

static bool captureReport(Report& r) {
    const std::string type = upper(ask("Type (L=Lost, F=Found): "));
    if (type != "L" && type != "F") { std::cout << "Enter L or F.\n"; return false; }
    r.type = type[0];
    r.itemName = ask("Item name: ");
    r.category = ask("Category: ");
    r.color = ask("Color (optional): ");
    r.description = ask("Description (optional): ");
    r.location = ask("Campus location: ");
    const std::string date = ask("Date (DD-MM-YYYY): ");
    if (!parseDate(date, r.date)) { std::cout << "Invalid calendar date.\n"; return false; }
    r.studentName = ask("Reporter name: ");
    r.contact = ask("Contact: ");
    std::string error;
    if (!validateReport(r, error)) { std::cout << error << '\n'; return false; }
    return static_cast<bool>(std::cin);
}

static void statistics(const Catalog& catalog) {
    int active = 0, pending = 0, returned = 0;
    catalog.each([&](const Report& r) {
        if (r.status == "ACTIVE") ++active;
        else if (r.status == "MATCHED_PENDING") ++pending;
        else ++returned;
    });
    std::cout << "Lost: " << catalog.lostCount() << " | Found: " << catalog.foundCount()
              << " | Active: " << active << " | Pending: " << pending
              << " | Returned: " << returned << " | Queued: " << catalog.queuedCount() << '\n';
}

static void processIntake(Catalog& catalog) {
    std::vector<std::string> errors;
    auto ids = catalog.processQueue(errors);
    for (const auto& message : errors) std::cout << "Rejected: " << message << '\n';
    for (const auto& id : ids) {
        std::cout << "Created " << id << ".\n";
        showMatches(catalog, id);
    }
}

int main() {
    Catalog catalog;
    std::string error;
    if (!catalog.load(".", error)) std::cout << "Data load error: " << error << '\n';
    std::cout << "Campus Lost and Found Matcher | Group 12\n";
    for (;;) {
        std::cout << "\n1 Add report  2 Catalog  3 Find ID  4 Search  5 Matches\n"
                  << "6 Update status  7 Delete  8 Statistics  9 Save\n"
                  << "10 Batch add  0 Save and exit\n";
        const std::string choice = ask("Choice: ");
        if (!std::cin) { std::cout << "\nInput closed.\n"; break; }
        if (choice == "1") {
            Report r;
            if (!captureReport(r)) continue;
            catalog.enqueue(r);
            processIntake(catalog);
        } else if (choice == "10") {
            const std::string countText = ask("How many reports (1-1000)? ");
            std::istringstream in(countText);
            int count = 0;
            if (!(in >> count) || count < 1 || count > 1000 || !(in >> std::ws).eof()) {
                std::cout << "Enter a whole number from 1 to 1000.\n";
                continue;
            }
            for (int i = 0; i < count && std::cin; ++i) {
                std::cout << "\nReport " << i + 1 << " of " << count << ":\n";
                Report r;
                if (captureReport(r)) catalog.enqueue(r);
                else std::cout << "Report skipped.\n";
            }
            processIntake(catalog);
        } else if (choice == "2") {
            if (!catalog.lostCount() && !catalog.foundCount()) std::cout << "No reports.\n";
            else { tableHeader(); catalog.each([](const Report& r) { row(r); }); }
        } else if (choice == "3") {
            std::string id = upper(ask("Report ID: "));
            const ItemNode* node = catalog.find(id);
            if (node) details(node->report);
            else std::cout << "No record found with ID " << id << ".\n";
        } else if (choice == "4") {
            auto results = catalog.search(ask("Name, category, or location keyword: "));
            if (results.empty()) std::cout << "No matching reports.\n";
            else { tableHeader(); for (const ItemNode* node : results) row(node->report); }
        } else if (choice == "5") {
            showMatches(catalog, upper(ask("Report ID: ")));
        } else if (choice == "6") {
            const std::string id = upper(ask("Report ID: "));
            const std::string status = upper(ask("New status (ACTIVE, MATCHED_PENDING, RETURNED): "));
            if (catalog.setStatus(id, status)) std::cout << "Status updated.\n";
            else std::cout << "Unknown ID or status.\n";
        } else if (choice == "7") {
            const std::string id = upper(ask("Report ID: "));
            if (!catalog.find(id)) std::cout << "No record found with ID " << id << ".\n";
            else if (upper(ask("Type DELETE to confirm: ")) == "DELETE") {
                catalog.erase(id); std::cout << "Deleted " << id << ".\n";
            } else std::cout << "Cancelled.\n";
        } else if (choice == "8") statistics(catalog);
        else if (choice == "9") {
            if (catalog.save(".", error)) std::cout << "Saved lost_data.txt and found_data.txt.\n";
            else std::cout << "Save error: " << error << '\n';
        } else if (choice == "0") break;
        else std::cout << "Invalid menu choice. Enter 0-10.\n";
    }
    if (!catalog.save(".", error)) { std::cerr << "Save error: " << error << '\n'; return 1; }
    std::cout << "Saved. Goodbye.\n";
    return 0;
}
