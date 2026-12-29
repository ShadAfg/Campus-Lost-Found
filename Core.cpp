#include "Core.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <limits>
#include <set>
#include <sstream>
#include <stdexcept>

ItemNode* DoublyLinkedList::append(const Report& report) {
    ItemNode* node = new ItemNode{report, tail_, nullptr};
    if (tail_) tail_->next = node;
    else head_ = node;
    tail_ = node;
    ++size_;
    return node;
}

void DoublyLinkedList::erase(ItemNode* node) {
    if (!node) return;
    if (node->prev) node->prev->next = node->next;
    else head_ = node->next;
    if (node->next) node->next->prev = node->prev;
    else tail_ = node->prev;
    delete node;
    --size_;
}

void DoublyLinkedList::clear() {
    while (head_) erase(head_);
}

DoublyLinkedList::~DoublyLinkedList() { clear(); }

std::size_t IDHashTable::bucket(const std::string& key) {
    std::size_t hash = 0;
    for (unsigned char c : key) hash = (hash * 31 + c) % TABLE_SIZE;
    return hash;
}

bool IDHashTable::insert(const std::string& key, ItemNode* item) {
    if (find(key)) return false;
    const std::size_t pos = bucket(key);
    buckets_[pos] = new HashNode{key, item, buckets_[pos]};
    return true;
}

ItemNode* IDHashTable::find(const std::string& key) const {
    for (HashNode* node = buckets_[bucket(key)]; node; node = node->next)
        if (node->key == key) return node->item;
    return nullptr;
}

bool IDHashTable::erase(const std::string& key) {
    HashNode** link = &buckets_[bucket(key)];
    while (*link) {
        if ((*link)->key == key) {
            HashNode* old = *link;
            *link = old->next;
            delete old;
            return true;
        }
        link = &(*link)->next;
    }
    return false;
}

void IDHashTable::clear() {
    for (HashNode*& bucketHead : buckets_) {
        while (bucketHead) {
            HashNode* old = bucketHead;
            bucketHead = old->next;
            delete old;
        }
    }
}

IDHashTable::~IDHashTable() { clear(); }

void ReportQueue::enqueue(const Report& report) {
    QueueNode* node = new QueueNode{report, nullptr};
    if (rear_) rear_->next = node;
    else front_ = node;
    rear_ = node;
    ++size_;
}

bool ReportQueue::dequeue(Report& report) {
    if (!front_) return false;
    QueueNode* old = front_;
    report = old->report;
    front_ = old->next;
    if (!front_) rear_ = nullptr;
    delete old;
    --size_;
    return true;
}

ReportQueue::~ReportQueue() {
    Report unused;
    while (dequeue(unused)) {}
}

static std::string trim(const std::string& text) {
    const std::size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    const std::size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

bool validDate(const Date& d) {
    if (d.year < 1900 || d.year > 9999 || d.month < 1 || d.month > 12 || d.day < 1) return false;
    const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    const bool leap = d.year % 4 == 0 && (d.year % 100 != 0 || d.year % 400 == 0);
    return d.day <= days[d.month - 1] + (d.month == 2 && leap ? 1 : 0);
}

bool parseDate(const std::string& text, Date& date) {
    std::istringstream in(text);
    Date parsed;
    char sep1 = 0, sep2 = 0;
    if (!(in >> parsed.day >> sep1 >> parsed.month >> sep2 >> parsed.year)) return false;
    in >> std::ws;
    if (!in.eof() || sep1 != '-' || sep2 != '-' || !validDate(parsed)) return false;
    date = parsed;
    return true;
}

std::string formatDate(const Date& d) {
    std::ostringstream out;
    out << std::setfill('0') << std::setw(2) << d.day << '-' << std::setw(2) << d.month
        << '-' << std::setw(4) << d.year;
    return out.str();
}

bool validateReport(const Report& r, std::string& error) {
    if (r.type != 'L' && r.type != 'F') error = "Type must be L or F.";
    else if (trim(r.itemName).empty()) error = "Item name is required.";
    else if (trim(r.category).empty()) error = "Category is required.";
    else if (trim(r.location).empty()) error = "Location is required.";
    else if (trim(r.studentName).empty()) error = "Reporter name is required.";
    else if (trim(r.contact).empty()) error = "Contact is required.";
    else if (!validDate(r.date)) error = "Date must be a valid DD-MM-YYYY date.";
    else if (r.status != "ACTIVE" && r.status != "MATCHED_PENDING" && r.status != "RETURNED")
        error = "Invalid status.";
    else { error.clear(); return true; }
    return false;
}

std::string normalize(const std::string& text) {
    std::string result;
    bool space = true;
    for (unsigned char ch : text) {
        if (std::isalnum(ch)) {
            result += static_cast<char>(std::tolower(ch));
            space = false;
        } else if (!space) {
            result += ' ';
            space = true;
        }
    }
    if (!result.empty() && result.back() == ' ') result.pop_back();
    return result;
}

static std::set<std::string> tokens(const std::string& text) {
    static const std::set<std::string> stop = {"a", "an", "the", "in", "on", "near", "with", "color"};
    std::set<std::string> result;
    std::istringstream in(normalize(text));
    std::string word;
    while (in >> word) if (!stop.count(word)) result.insert(word);
    return result;
}

static std::set<std::string> locationTokens(const std::string& text) {
    std::set<std::string> result = tokens(text);
    for (const char* generic : {"floor", "level", "block", "room", "area",
                                "1st", "2nd", "3rd", "4th", "5th"})
        result.erase(generic);
    return result;
}

static std::string campusArea(const std::string& text) {
    std::istringstream in(normalize(text));
    std::string first;
    in >> first;
    for (const char* area : {"stc", "a1", "a2", "b1", "b2", "c1", "c2"})
        if (first == area) return first;
    return "";
}

static bool tokenSimilar(const std::string& a, const std::string& b) {
    return a == b || (a.size() >= 4 && b.size() >= 4 && a.compare(0, 4, b, 0, 4) == 0);
}

static double overlap(const std::set<std::string>& a, const std::set<std::string>& b) {
    if (a.empty() || b.empty()) return 0;
    int shared = 0;
    std::set<std::string> used;
    for (const auto& left : a)
        for (const auto& right : b)
            if (!used.count(right) && tokenSimilar(left, right)) { ++shared; used.insert(right); break; }
    return static_cast<double>(shared) / (a.size() + b.size() - shared);
}

static int rounded(double value) { return static_cast<int>(value + 0.5); }

// Number of days since a fixed civil epoch. Validated Gregorian dates only.
static int dayNumber(const Date& d) {
    int y = d.year - (d.month <= 2);
    const int era = y / 400;
    const unsigned yoe = static_cast<unsigned>(y - era * 400);
    const unsigned m = static_cast<unsigned>(d.month);
    const unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + static_cast<unsigned>(d.day - 1);
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + static_cast<int>(doe);
}

MatchResult Matcher::score(const Report& target, const ItemNode* candidate) {
    MatchResult result;
    result.candidate = candidate;
    const Report& other = candidate->report;
    if (target.type == other.type) return result;
    const std::string catA = normalize(target.category), catB = normalize(other.category);
    if (catA == catB) result.breakdown[0] = 25;
    else if ((catA == "electronics" && catB == "stationery") ||
             (catA == "stationery" && catB == "electronics") ||
             (catA == "accessories" && catB == "electronics") ||
             (catA == "electronics" && catB == "accessories")) result.breakdown[0] = 10;

    const std::string nameA = normalize(target.itemName), nameB = normalize(other.itemName);
    if (nameA == nameB) result.breakdown[1] = 30;
    else if (!nameA.empty() && !nameB.empty() &&
             (nameA.find(nameB) != std::string::npos || nameB.find(nameA) != std::string::npos))
        result.breakdown[1] = 22;
    else result.breakdown[1] = rounded(30 * overlap(tokens(nameA), tokens(nameB)));

    const std::string colorA = normalize(target.color), colorB = normalize(other.color);
    if (colorA.empty() || colorB.empty()) result.breakdown[2] = 5;
    else if (colorA == colorB) result.breakdown[2] = 15;
    else if (overlap(tokens(colorA), tokens(colorB)) > 0) result.breakdown[2] = 8;

    if (trim(target.description).empty() || trim(other.description).empty()) result.breakdown[3] = 7;
    else result.breakdown[3] = rounded(15 * overlap(tokens(target.description), tokens(other.description)));

    const std::string locA = normalize(target.location), locB = normalize(other.location);
    if (locA == locB) result.breakdown[4] = 10;
    else {
        const std::string areaA = campusArea(target.location);
        const std::string areaB = campusArea(other.location);
        if (!areaA.empty() && !areaB.empty()) result.breakdown[4] = areaA == areaB ? 6 : 0;
        else if (overlap(locationTokens(locA), locationTokens(locB)) > 0) result.breakdown[4] = 6;
    }

    const Date& lostDate = target.type == 'L' ? target.date : other.date;
    const Date& foundDate = target.type == 'F' ? target.date : other.date;
    const int delta = dayNumber(foundDate) - dayNumber(lostDate);
    result.breakdown[5] = delta < 0 ? 0 : delta <= 3 ? 5 : delta <= 14 ? 3 : 1;
    for (int points : result.breakdown) result.score += points;
    return result;
}

static void mergeRange(std::vector<MatchResult>& data, std::vector<MatchResult>& scratch,
                       std::size_t left, std::size_t right) {
    if (right - left < 2) return;
    const std::size_t mid = left + (right - left) / 2;
    mergeRange(data, scratch, left, mid);
    mergeRange(data, scratch, mid, right);
    std::size_t a = left, b = mid;
    for (std::size_t i = left; i < right; ++i)
        scratch[i] = b == right || (a < mid && data[a].score >= data[b].score)
            ? data[a++] : data[b++];
    for (std::size_t i = left; i < right; ++i) data[i] = scratch[i];
}

std::vector<MatchResult> mergeSortMatches(std::vector<MatchResult> matches) {
    std::vector<MatchResult> scratch(matches.size());
    mergeRange(matches, scratch, 0, matches.size());
    return matches;
}

bool Catalog::insertExisting(const Report& report, std::string& error) {
    if (!validateReport(report, error)) return false;
    if (report.id.size() < 2 || report.id[0] != report.type || report.id[1] == '0') {
        error = "Invalid report ID."; return false;
    }
    for (std::size_t i = 1; i < report.id.size(); ++i)
        if (!std::isdigit(static_cast<unsigned char>(report.id[i]))) { error = "Invalid report ID."; return false; }
    if (index_.find(report.id)) { error = "Duplicate report ID: " + report.id; return false; }
    int number = 0;
    try { number = std::stoi(report.id.substr(1)); }
    catch (...) { error = "Invalid report ID."; return false; }
    if (number < 101 || number == std::numeric_limits<int>::max()) { error = "Invalid report ID."; return false; }
    DoublyLinkedList& list = report.type == 'L' ? lost_ : found_;
    ItemNode* node = list.append(report);
    if (!index_.insert(report.id, node)) { list.erase(node); error = "Duplicate report ID."; return false; }
    int& counter = report.type == 'L' ? nextLost_ : nextFound_;
    counter = std::max(counter, number + 1);
    error.clear();
    return true;
}

std::vector<std::string> Catalog::processQueue(std::vector<std::string>& errors) {
    std::vector<std::string> ids;
    Report report;
    while (intake_.dequeue(report)) {
        std::string error;
        if (!validateReport(report, error)) { errors.push_back(error); continue; }
        int& counter = report.type == 'L' ? nextLost_ : nextFound_;
        if (counter == std::numeric_limits<int>::max()) { errors.push_back("ID limit reached."); continue; }
        report.id = std::string(1, report.type) + std::to_string(counter);
        if (insertExisting(report, error)) ids.push_back(report.id);
        else errors.push_back(error);
    }
    return ids;
}

bool Catalog::setStatus(const std::string& id, const std::string& status) {
    if (status != "ACTIVE" && status != "MATCHED_PENDING" && status != "RETURNED") return false;
    ItemNode* node = index_.find(id);
    if (!node) return false;
    node->report.status = status;
    return true;
}

bool Catalog::erase(const std::string& id) {
    ItemNode* node = index_.find(id);
    if (!node) return false;
    DoublyLinkedList& list = node->report.type == 'L' ? lost_ : found_;
    index_.erase(id);
    list.erase(node);
    return true;
}

std::vector<const ItemNode*> Catalog::search(const std::string& query) const {
    std::vector<const ItemNode*> results;
    const std::string needle = normalize(query);
    if (needle.empty()) return results;
    for (ItemNode* node = lost_.head(); node; node = node->next) {
        const Report& r = node->report;
        if (normalize(r.itemName).find(needle) != std::string::npos ||
            normalize(r.category).find(needle) != std::string::npos ||
            normalize(r.location).find(needle) != std::string::npos) results.push_back(node);
    }
    for (ItemNode* node = found_.head(); node; node = node->next) {
        const Report& r = node->report;
        if (normalize(r.itemName).find(needle) != std::string::npos ||
            normalize(r.category).find(needle) != std::string::npos ||
            normalize(r.location).find(needle) != std::string::npos) results.push_back(node);
    }
    return results;
}

std::vector<MatchResult> Catalog::matches(const std::string& id) const {
    std::vector<MatchResult> results;
    const ItemNode* target = index_.find(id);
    if (!target || target->report.status == "RETURNED") return results;
    const DoublyLinkedList& opposite = target->report.type == 'L' ? found_ : lost_;
    for (ItemNode* node = opposite.head(); node; node = node->next) {
        if (node->report.status == "RETURNED") continue;
        MatchResult result = Matcher::score(target->report, node);
        if (result.score >= 45) results.push_back(result);
    }
    return mergeSortMatches(results);
}

void Catalog::each(const std::function<void(const Report&)>& action) const {
    for (ItemNode* node = lost_.head(); node; node = node->next) action(node->report);
    for (ItemNode* node = found_.head(); node; node = node->next) action(node->report);
}

static std::string encode(const std::string& value) {
    std::string result;
    for (char c : value) {
        if (c == '\\') result += "\\\\";
        else if (c == '|') result += "\\|";
        else if (c == '\n') result += "\\n";
        else if (c == '\r') result += "\\r";
        else result += c;
    }
    return result;
}

static bool decodeFields(const std::string& line, std::vector<std::string>& fields) {
    fields.clear();
    std::string current;
    bool escaped = false;
    for (char c : line) {
        if (escaped) {
            if (c == 'n') current += '\n';
            else if (c == 'r') current += '\r';
            else if (c == '|' || c == '\\') current += c;
            else return false;
            escaped = false;
        } else if (c == '\\') escaped = true;
        else if (c == '|') { fields.push_back(current); current.clear(); }
        else current += c;
    }
    if (escaped) return false;
    fields.push_back(current);
    return true;
}

static std::string filePath(const std::string& dir, char type) {
    const std::string separator = dir.empty() || dir.back() == '/' || dir.back() == '\\' ? "" : "/";
    return dir + separator + (type == 'L' ? "lost_data.txt" : "found_data.txt");
}

static bool validStoredID(const Report& r) {
    if (r.id.size() < 4 || r.id[0] != r.type) return false;
    for (std::size_t i = 1; i < r.id.size(); ++i)
        if (!std::isdigit(static_cast<unsigned char>(r.id[i]))) return false;
    try {
        const long long number = std::stoll(r.id.substr(1));
        return number >= 101 && number < std::numeric_limits<int>::max();
    } catch (...) { return false; }
}

bool Catalog::save(const std::string& directory, std::string& error) const {
    for (char type : {'L', 'F'}) {
        std::ofstream out(filePath(directory, type), std::ios::binary | std::ios::trunc);
        if (!out) { error = "Cannot write " + filePath(directory, type); return false; }
        const DoublyLinkedList& list = type == 'L' ? lost_ : found_;
        for (ItemNode* node = list.head(); node; node = node->next) {
            const Report& r = node->report;
            out << encode(r.id) << '|' << r.type << '|' << encode(r.itemName) << '|'
                << encode(r.category) << '|' << encode(r.color) << '|' << encode(r.description) << '|'
                << encode(r.location) << '|' << encode(r.studentName) << '|' << encode(r.contact) << '|'
                << encode(r.status) << '|' << formatDate(r.date) << '\n';
        }
        if (!out) { error = "Failed while writing " + filePath(directory, type); return false; }
    }
    error.clear();
    return true;
}

bool Catalog::load(const std::string& directory, std::string& error) {
    std::vector<Report> imported;
    std::set<std::string> ids;
    for (char type : {'L', 'F'}) {
        std::ifstream in(filePath(directory, type), std::ios::binary);
        if (!in) continue;
        std::string line;
        int lineNo = 0;
        while (std::getline(in, line)) {
            ++lineNo;
            if (line.empty()) continue;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            std::vector<std::string> f;
            Report r;
            if (!decodeFields(line, f) || f.size() != 11 || f[1].size() != 1) {
                error = "Malformed record in " + filePath(directory, type) + ":" + std::to_string(lineNo);
                return false;
            }
            r.id = f[0]; r.type = f[1][0]; r.itemName = f[2]; r.category = f[3];
            r.color = f[4]; r.description = f[5]; r.location = f[6];
            r.studentName = f[7]; r.contact = f[8]; r.status = f[9];
            if (r.type != type || !validStoredID(r) || !parseDate(f[10], r.date) || !validateReport(r, error) ||
                ids.count(r.id) || index_.find(r.id)) {
                if (error.empty()) error = "Duplicate ID or invalid date/type.";
                error = filePath(directory, type) + ":" + std::to_string(lineNo) + ": " + error;
                return false;
            }
            ids.insert(r.id);
            imported.push_back(r);
        }
        if (!in.eof()) { error = "Read failed: " + filePath(directory, type); return false; }
    }
    for (const Report& r : imported)
        if (!insertExisting(r, error)) return false;
    error.clear();
    return true;
}
