#include "Core.h"
#include "WebAssets.h"
#include "third_party/httplib.h"

#include <fstream>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <random>
#include <sstream>

namespace {

std::string escape(const std::string& value) {
    std::string out;
    for (char c : value) {
        switch (c) {
            case '&': out += "&amp;"; break;
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            case '"': out += "&quot;"; break;
            case '\'': out += "&#39;"; break;
            default: out += c;
        }
    }
    return out;
}

std::string urlEncode(const std::string& value) {
    std::ostringstream out;
    out << std::uppercase << std::hex;
    for (unsigned char c : value) {
        if (std::isalnum(c) || c == '-' || c == '_' || c == '.') out << c;
        else out << '%' << std::setw(2) << std::setfill('0') << static_cast<int>(c);
    }
    return out.str();
}

std::string field(const httplib::Request& req, const char* key) {
    return req.has_param(key) ? req.get_param_value(key) : "";
}

std::string query(const httplib::Request& req, const char* key) {
    return req.has_param(key) ? req.get_param_value(key) : "";
}

bool readIsoDate(const std::string& text, Date& date) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') return false;
    for (std::size_t i = 0; i < text.size(); ++i)
        if (i != 4 && i != 7 && !std::isdigit(static_cast<unsigned char>(text[i]))) return false;
    date.year = std::stoi(text.substr(0, 4));
    date.month = std::stoi(text.substr(5, 2));
    date.day = std::stoi(text.substr(8, 2));
    return validDate(date);
}

std::string token() {
    std::random_device source;
    std::ostringstream out;
    out << std::hex << std::setfill('0');
    for (int i = 0; i < 8; ++i) out << std::setw(8) << source();
    return out.str();
}

std::string statusLabel(const std::string& status) {
    if (status == "MATCHED_PENDING") return "Pending verification";
    if (status == "RETURNED") return "Returned";
    return "Active";
}

std::string badge(const std::string& status) {
    std::string kind = status == "RETURNED" ? "returned" : status == "MATCHED_PENDING" ? "pending" : "active";
    return "<span class='badge badge-" + kind + "'><span class='badge-dot'></span>" + statusLabel(status) + "</span>";
}

std::string shell(const std::string& title, const std::string& active, const std::string& body) {
    std::string html = LAYOUT_HTML;
    auto replace = [&](const std::string& key, const std::string& value) {
        std::size_t pos = 0;
        while ((pos = html.find(key, pos)) != std::string::npos) {
            html.replace(pos, key.size(), value);
            pos += value.size();
        }
    };
    replace("{{TITLE}}", escape(title));
    replace("{{DASHBOARD_CLASS}}", active == "dashboard" ? "nav-link current" : "nav-link");
    replace("{{NEW_CLASS}}", active == "new" ? "nav-link current" : "nav-link");
    replace("{{BODY}}", body);
    return html;
}

void page(httplib::Response& res, const std::string& html, int status = 200) {
    res.status = status;
    res.set_header("Cache-Control", "no-store");
    res.set_header("Content-Security-Policy", "default-src 'none'; style-src 'self'; img-src 'self'; form-action 'self'; base-uri 'none'");
    res.set_header("X-Content-Type-Options", "nosniff");
    res.set_content(html, "text/html; charset=utf-8");
}

void redirect(httplib::Response& res, const std::string& path) {
    res.set_redirect(path, 303);
    res.set_header("Cache-Control", "no-store");
}

std::string messageBox(const std::string& text, bool error = false) {
    return "<div class='message " + std::string(error ? "message-error" : "message-ok") + "' role='status'>" + escape(text) + "</div>";
}

std::string counts(const Catalog& catalog) {
    int pending = 0, returned = 0;
    catalog.each([&](const Report& r) {
        if (r.status == "MATCHED_PENDING") ++pending;
        else if (r.status == "RETURNED") ++returned;
    });
    std::ostringstream out;
    out << "<section class='metrics' aria-label='Report statistics'>"
        << "<div class='metric'><span class='metric-label'>Lost reports</span><strong>" << catalog.lostCount() << "</strong><span class='metric-detail'>Looking for an item</span></div>"
        << "<div class='metric'><span class='metric-label'>Found reports</span><strong>" << catalog.foundCount() << "</strong><span class='metric-detail'>Waiting for an owner</span></div>"
        << "<div class='metric'><span class='metric-label'>Pending checks</span><strong>" << pending << "</strong><span class='metric-detail'>Needs human review</span></div>"
        << "<div class='metric'><span class='metric-label'>Returned</span><strong>" << returned << "</strong><span class='metric-detail'>Back where they belong</span></div>"
        << "</section>";
    return out.str();
}

std::string dashboard(const Catalog& catalog, const std::string& search,
                      const std::string& type, const std::string& status,
                      const std::string& notice) {
    std::ostringstream out;
    out << "<section class='hero'><div><p class='eyebrow'>THE CAMPUS HANDOFF BOARD <span></span> ALWAYS HERE</p>"
        << "<h1>Better odds of<br><em>finding it again.</em></h1>"
        << "<p class='hero-copy'>Record what went missing or turned up. Compare details, follow the strongest leads, and bring belongings back to their people.</p>"
        << "<div class='hero-actions'><a class='button button-light' href='/new?type=L'>Report a lost item <span aria-hidden='true'>↗</span></a>"
        << "<a class='button button-outline' href='/new?type=F'>Report a found item</a></div></div>"
        << "<div class='hero-art' aria-hidden='true'><span class='art-orbit orbit-one'></span><span class='art-orbit orbit-two'></span>"
        << "<div class='art-card art-card-lost'><small>01 / MISPLACED</small><strong>Lost something?</strong><span>Leave a clear trail.</span></div>"
        << "<div class='art-card art-card-found'><small>02 / DISCOVERED</small><strong>Found something?</strong><span>Help it find home.</span></div>"
        << "<div class='art-center'>✳</div></div></section>";
    if (!notice.empty()) out << messageBox(notice);
    out << counts(catalog);
    out << "<section class='ledger' id='reports'><div class='section-heading'><div><p class='eyebrow eyebrow-dark'>LIVE REPORTS</p>"
        << "<h2>The campus ledger</h2><p>Search the details or open a report to review possible matches.</p></div>"
        << "<a class='button button-dark' href='/new'>＋ Add report</a></div>"
        << "<form class='filters' action='/' method='get' role='search'>"
        << "<label class='search-field'><span class='sr-only'>Search reports</span><span aria-hidden='true'>⌕</span>"
        << "<input type='search' name='q' placeholder='Search item, category, or location' value='" << escape(search) << "'></label>"
        << "<label class='select-wrap'><span class='sr-only'>Report type</span><select name='type'>"
        << "<option value=''>All reports</option><option value='L'" << (type == "L" ? " selected" : "") << ">Lost</option>"
        << "<option value='F'" << (type == "F" ? " selected" : "") << ">Found</option></select></label>"
        << "<label class='select-wrap'><span class='sr-only'>Report status</span><select name='status'>"
        << "<option value=''>All statuses</option>"
        << "<option value='ACTIVE'" << (status == "ACTIVE" ? " selected" : "") << ">Active</option>"
        << "<option value='MATCHED_PENDING'" << (status == "MATCHED_PENDING" ? " selected" : "") << ">Pending</option>"
        << "<option value='RETURNED'" << (status == "RETURNED" ? " selected" : "") << ">Returned</option>"
        << "</select></label><button class='button button-dark filter-button' type='submit'>Apply filters</button></form>";
    std::vector<const ItemNode*> records;
    if (!search.empty()) records = catalog.search(search);
    else catalog.each([&](const Report& r) { records.push_back(catalog.find(r.id)); });
    std::size_t shown = 0;
    std::ostringstream rows;
    for (const ItemNode* node : records) {
        const Report& r = node->report;
        if ((!type.empty() && type != std::string(1, r.type)) || (!status.empty() && status != r.status)) continue;
        ++shown;
        rows << "<tr><td><a class='id-link' href='/report/" << r.id << "'>" << r.id << "</a></td>"
             << "<td><span class='type-chip " << (r.type == 'L' ? "type-lost" : "type-found") << "'>" << (r.type == 'L' ? "Lost" : "Found") << "</span></td>"
             << "<td><strong class='item-title'>" << escape(r.itemName) << "</strong><small class='cell-sub'>" << escape(r.category) << "</small></td>"
             << "<td>" << escape(r.location) << "</td><td>" << formatDate(r.date) << "</td><td>" << badge(r.status) << "</td>"
             << "<td><a class='view-link' href='/report/" << r.id << "' aria-label='View " << r.id << "'>↗</a></td></tr>";
    }
    out << "<div class='table-meta'><span>" << shown << " " << (shown == 1 ? "report" : "reports") << " shown</span>"
        << "<span>Records stay on this computer</span></div>";
    if (shown) out << "<div class='table-scroll'><table><thead><tr><th>ID</th><th>Type</th><th>Item</th><th>Location</th><th>Date</th><th>Status</th><th><span class='sr-only'>View</span></th></tr></thead>"
                   << "<tbody>" << rows.str() << "</tbody></table></div>";
    else out << "<div class='empty-state'><div class='empty-icon'>⌕</div><h3>No reports found</h3>"
             << "<p>Try a different search or add the first report.</p><a href='/new' class='button button-dark'>Add a report</a></div>";
    out << "</section>";
    return shell("Overview", "dashboard", out.str());
}

std::string input(const std::string& label, const std::string& name, const std::string& value,
                  bool required = false, const std::string& type = "text", const std::string& hint = "") {
    std::string html = "<label class='form-field'><span>" + escape(label) + (required ? " <b>*</b>" : "") + "</span>"
                       "<input type='" + type + "' name='" + name + "' value='" + escape(value) + "'";
    if (required) html += " required";
    html += " maxlength='160'>";
    if (!hint.empty()) html += "<small>" + escape(hint) + "</small>";
    return html + "</label>";
}

std::string floorName(int floor) {
    const char* names[] = {"", "1st", "2nd", "3rd", "4th", "5th"};
    return names[floor];
}

std::string trimSpace(const std::string& value) {
    const std::size_t first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
}

bool allowedLocation(const std::string& choice) {
    for (const char* area : {"STC", "A1", "A2", "B1", "B2", "C1", "C2"}) {
        const int floors = std::string(area) == "STC" ? 2 : 5;
        for (int floor = 1; floor <= floors; ++floor)
            if (choice == std::string(area) + " - " + floorName(floor) + " floor") return true;
    }
    return false;
}

std::string locationSelect(const std::string& choice) {
    std::ostringstream out;
    out << "<label class='form-field location-field'><span>Campus area and floor <b>*</b></span>"
        << "<select name='location' required><option value=''" << (choice.empty() ? " selected" : "")
        << ">Choose an area and floor</option>";
    for (const char* area : {"STC", "A1", "A2", "B1", "B2", "C1", "C2"}) {
        out << "<optgroup label='" << area << "'>";
        const int floors = std::string(area) == "STC" ? 2 : 5;
        for (int floor = 1; floor <= floors; ++floor) {
            const std::string value = std::string(area) + " - " + floorName(floor) + " floor";
            out << "<option value='" << value << "'" << (choice == value ? " selected" : "")
                << ">" << value << "</option>";
        }
        out << "</optgroup>";
    }
    out << "<option value='OTHER'" << (choice == "OTHER" ? " selected" : "")
        << ">Other campus area</option></select>"
        << "<small>STC has floors 1–2; A1, A2, B1, B2, C1, and C2 have floors 1–5.</small></label>";
    return out.str();
}

std::string newReport(const Report& r, const std::string& dateValue,
                      const std::string& error, const std::string& csrf,
                      const std::string& locationChoice = "", const std::string& otherLocation = "",
                      const std::string& locationDetail = "") {
    std::ostringstream out;
    out << "<div class='page-head'><a class='back-link' href='/'>← Back to overview</a><p class='eyebrow eyebrow-dark'>A NEW TRAIL STARTS HERE</p>"
        << "<h1>File a report<span class='period'>.</span></h1><p>Specific details make a good match easier to spot. Fields marked * are required.</p></div>";
    if (!error.empty()) out << messageBox(error, true);
    out << "<form class='report-form' method='post' action='/reports'>"
        << "<input type='hidden' name='csrf' value='" << csrf << "'>"
        << "<section class='form-panel'><div class='panel-heading'><span class='step'>01</span><div><h2>What happened?</h2>"
        << "<p>Choose the report type and describe the item.</p></div></div>"
        << "<fieldset class='type-choice'><legend class='sr-only'>Report type</legend>"
        << "<label><input type='radio' name='type' value='L'" << (r.type != 'F' ? " checked" : "") << "><span><strong>I lost an item</strong><small>Help me find it</small></span></label>"
        << "<label><input type='radio' name='type' value='F'" << (r.type == 'F' ? " checked" : "") << "><span><strong>I found an item</strong><small>Help it get home</small></span></label></fieldset>"
        << "<div class='form-grid'>" << input("Item name", "itemName", r.itemName, true, "text", "For example: black scientific calculator")
        << input("Category", "category", r.category, true, "text", "For example: electronics, stationery, keys")
        << input("Color", "color", r.color)
        << input("Date", "date", dateValue, true, "date") << "</div>"
        << "<label class='form-field wide'><span>Description</span><textarea name='description' rows='4' maxlength='600' placeholder='Brand, markings, contents, or other identifying details'>"
        << escape(r.description) << "</textarea><small>Avoid sharing passwords or other secrets.</small></label></section>"
        << "<section class='form-panel'><div class='panel-heading'><span class='step'>02</span><div><h2>Where and who?</h2>"
        << "<p>Give a location and a way to follow up.</p></div></div><div class='form-grid'>"
        << locationSelect(locationChoice)
        << input("Other campus area", "otherLocation", otherLocation, false, "text", "Fill this only when you choose Other campus area")
        << input("Room or landmark", "locationDetail", locationDetail, false, "text", "Optional detail, for example Room 204")
        << input("Your name", "studentName", r.studentName, true)
        << input("Contact", "contact", r.contact, true, "text", "Email or phone for the campus desk")
        << "</div></section><div class='form-actions'><a class='text-link' href='/'>Cancel</a>"
        << "<button class='button button-dark' type='submit'>Create report <span aria-hidden='true'>↗</span></button></div>"
        << "</form>";
    return shell("New report", "new", out.str());
}

std::string infoTile(const std::string& label, const std::string& value) {
    return "<div class='info-tile'><span>" + label + "</span><strong>" + escape(value.empty() ? "Not specified" : value) + "</strong></div>";
}

std::string reportPage(const Catalog& catalog, const Report& r,
                       const std::string& csrf, const std::string& notice) {
    std::ostringstream out;
    out << "<div class='page-head detail-head'><a class='back-link' href='/'>← Back to overview</a>"
        << "<div class='report-heading'><div><p class='eyebrow eyebrow-dark'>REPORT " << r.id << " · " << (r.type == 'L' ? "LOST ITEM" : "FOUND ITEM") << "</p>"
        << "<h1>" << escape(r.itemName) << "<span class='period'>.</span></h1><p>Filed for " << escape(r.location) << " on " << formatDate(r.date) << ".</p></div>"
        << badge(r.status) << "</div></div>";
    if (!notice.empty()) out << messageBox(notice);
    out << "<div class='detail-layout'><div class='detail-main'><section class='detail-panel'><div class='section-heading compact'>"
        << "<div><p class='eyebrow eyebrow-dark'>REPORT DETAILS</p><h2>What we know</h2></div></div>"
        << "<div class='info-grid'>" << infoTile("Category", r.category) << infoTile("Color", r.color)
        << infoTile("Location", r.location) << infoTile("Date", formatDate(r.date)) << "</div>"
        << "<div class='description-block'><span>DESCRIPTION</span><p>" << escape(r.description.empty() ? "No additional description was provided." : r.description) << "</p></div>"
        << "</section><section class='detail-panel matches-panel'><div class='section-heading compact'><div>"
        << "<p class='eyebrow eyebrow-dark'>SUGGESTED LEADS</p><h2>Possible matches</h2>"
        << "<p>Each score compares category, name, color, description, location, and date.</p></div></div>";
    if (r.status == "RETURNED") out << "<div class='empty-mini'>Returned reports are excluded from matching.</div>";
    else {
        auto matches = catalog.matches(r.id);
        if (matches.empty()) out << "<div class='empty-mini'>No candidates reached the 45-point threshold yet.</div>";
        else {
            static const char* labels[] = {"Category", "Name", "Color", "Description", "Location", "Date"};
            static const int max[] = {25, 30, 15, 15, 10, 5};
            for (const auto& match : matches) {
                const Report& c = match.candidate->report;
                const std::string tier = match.score >= 75 ? "Strong lead" : match.score >= 55 ? "Worth checking" : "Possible";
                out << "<div class='match-card'><div class='match-top'><div><span class='match-id'>" << c.id << " · " << (c.type == 'L' ? "LOST" : "FOUND") << "</span>"
                    << "<h3><a href='/report/" << c.id << "'>" << escape(c.itemName) << " ↗</a></h3><p>" << escape(c.location) << " · " << formatDate(c.date) << "</p></div>"
                    << "<div class='score'><strong>" << match.score << "</strong><small>/ 100</small><span>" << tier << "</span></div></div>"
                    << "<div class='score-breakdown'>";
                for (int i = 0; i < 6; ++i)
                    out << "<span><small>" << labels[i] << "</small><b>" << match.breakdown[i] << "<em>/" << max[i] << "</em></b></span>";
                out << "</div></div>";
            }
        }
    }
    out << "</section></div><aside class='detail-side'><section class='side-panel'>"
        << "<p class='eyebrow eyebrow-dark'>NEXT STEP</p><h2>Review status</h2>"
        << "<p>Only mark an item returned after checking ownership in person.</p>"
        << "<form method='post' action='/report/" << r.id << "/status'><input type='hidden' name='csrf' value='" << csrf << "'>"
        << "<label class='form-field'><span>Status</span><select name='status'>"
        << "<option value='ACTIVE'" << (r.status == "ACTIVE" ? " selected" : "") << ">Active</option>"
        << "<option value='MATCHED_PENDING'" << (r.status == "MATCHED_PENDING" ? " selected" : "") << ">Pending verification</option>"
        << "<option value='RETURNED'" << (r.status == "RETURNED" ? " selected" : "") << ">Returned</option>"
        << "</select></label><button class='button button-dark full' type='submit'>Save status</button></form></section>"
        << "<section class='side-panel contact-panel'><p class='eyebrow eyebrow-dark'>REPORTER</p><h2>Contact details</h2>"
        << "<div class='contact-person'><span class='avatar' aria-hidden='true'>" << escape(r.studentName.substr(0, 1)) << "</span>"
        << "<div><strong>" << escape(r.studentName) << "</strong><small>" << escape(r.contact) << "</small></div></div></section>"
        << "<div class='delete-form'><p>Need to remove this record?</p>"
        << "<a href='/report/" << r.id << "/delete'>Delete report</a></div>"
        << "</aside></div>";
    return shell("Report " + r.id, "", out.str());
}

void errorPage(httplib::Response& res, int status, const std::string& title, const std::string& text) {
    std::string body = "<div class='error-page'><span class='error-code'>" + std::to_string(status) + "</span><h1>" + escape(title) + "</h1>"
                       "<p>" + escape(text) + "</p><a class='button button-dark' href='/'>Back to overview</a></div>";
    page(res, shell(title, "", body), status);
}

} // namespace

int main(int argc, char** argv) {
    int port = 8080;
    if (argc == 3 && std::string(argv[1]) == "--port") {
        try { port = std::stoi(argv[2]); } catch (...) { port = 0; }
        if (port < 1 || port > 65535) { std::cerr << "Port must be 1-65535.\n"; return 1; }
    } else if (argc != 1) { std::cerr << "Usage: campus_lost_found_web [--port NUMBER]\n"; return 1; }

    Catalog catalog;
    std::string error;
    if (!catalog.load(".", error)) { std::cerr << "Data load error: " << error << '\n'; return 1; }
    const std::string csrf = token();
    std::mutex catalogMutex;
    httplib::Server server;
    server.set_payload_max_length(16 * 1024);
    server.Get("/styles.css", [](const httplib::Request&, httplib::Response& res) {
        res.set_header("X-Content-Type-Options", "nosniff");
        res.set_content(STYLES_CSS, "text/css; charset=utf-8");
    });
    server.Get("/", [&](const httplib::Request& req, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(catalogMutex);
        const std::string flash = query(req, "created").empty() ?
            (query(req, "deleted").empty() ? "" : "Report " + query(req, "deleted") + " deleted.") :
            "Report " + query(req, "created") + " created. Open it to review possible matches.";
        page(res, dashboard(catalog, query(req, "q"), query(req, "type"), query(req, "status"), flash));
    });
    server.Get("/new", [&](const httplib::Request& req, httplib::Response& res) {
        Report r;
        if (query(req, "type") == "F") r.type = 'F';
        page(res, newReport(r, "", "", csrf));
    });
    server.Post("/reports", [&](const httplib::Request& req, httplib::Response& res) {
        if (field(req, "csrf") != csrf) { errorPage(res, 403, "Request blocked", "Reload the form and try again."); return; }
        Report r;
        const std::string type = field(req, "type");
        r.type = type.size() == 1 ? type[0] : '?';
        r.itemName = field(req, "itemName"); r.category = field(req, "category");
        r.color = field(req, "color"); r.description = field(req, "description");
        const std::string locationChoice = field(req, "location");
        const std::string otherLocation = field(req, "otherLocation");
        const std::string locationDetail = field(req, "locationDetail");
        r.studentName = field(req, "studentName");
        r.contact = field(req, "contact");
        const std::string date = field(req, "date");
        std::string validation;
        if (allowedLocation(locationChoice)) r.location = locationChoice;
        else if (locationChoice == "OTHER" && !trimSpace(otherLocation).empty())
            r.location = trimSpace(otherLocation);
        else validation = "Choose a campus area and floor, or enter another campus area.";
        if (!r.location.empty() && !trimSpace(locationDetail).empty())
            r.location += " - " + trimSpace(locationDetail);
        if (validation.empty() && !readIsoDate(date, r.date)) validation = "Enter a valid calendar date.";
        else if (validation.empty()) validateReport(r, validation);
        if (!validation.empty()) {
            page(res, newReport(r, date, validation, csrf, locationChoice, otherLocation, locationDetail), 400);
            return;
        }
        std::lock_guard<std::mutex> lock(catalogMutex);
        catalog.enqueue(r);
        std::vector<std::string> errors;
        auto ids = catalog.processQueue(errors);
        if (ids.empty()) { errorPage(res, 400, "Could not create report", errors.empty() ? "Please try again." : errors.front()); return; }
        std::string saveError;
        if (!catalog.save(".", saveError)) { errorPage(res, 500, "Report created, save failed", saveError); return; }
        redirect(res, "/report/" + ids.front() + "?created=1");
    });
    server.Get(R"(/report/([LF][0-9]+))", [&](const httplib::Request& req, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(catalogMutex);
        const std::string id = req.matches[1];
        const ItemNode* node = catalog.find(id);
        if (!node) { errorPage(res, 404, "Report not found", "That report may have been deleted."); return; }
        const std::string notice = query(req, "created") == "1" ? "Report created. Review the matches below." :
                                   query(req, "updated") == "1" ? "Status saved." : "";
        page(res, reportPage(catalog, node->report, csrf, notice));
    });
    server.Get(R"(/report/([LF][0-9]+)/delete)", [&](const httplib::Request& req, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(catalogMutex);
        const std::string id = req.matches[1];
        const ItemNode* node = catalog.find(id);
        if (!node) { errorPage(res, 404, "Report not found", "That report may have been deleted."); return; }
        const std::string body = "<div class='error-page'><span class='error-code'>" + id + "</span>"
            "<h1>Delete this report?</h1><p>" + escape(node->report.itemName) +
            " will be removed from the ledger and cannot be recovered from this app.</p>"
            "<div class='confirm-actions'><a class='button button-light' href='/report/" + id + "'>Keep report</a>"
            "<form method='post' action='/report/" + id + "/delete'>"
            "<input type='hidden' name='csrf' value='" + csrf + "'>"
            "<button class='button button-danger' type='submit'>Delete report</button></form></div></div>";
        page(res, shell("Delete report", "", body));
    });
    server.Post(R"(/report/([LF][0-9]+)/status)", [&](const httplib::Request& req, httplib::Response& res) {
        if (field(req, "csrf") != csrf) { errorPage(res, 403, "Request blocked", "Reload the report and try again."); return; }
        std::lock_guard<std::mutex> lock(catalogMutex);
        const std::string id = req.matches[1];
        if (!catalog.find(id)) { errorPage(res, 404, "Report not found", "That report may have been deleted."); return; }
        if (!catalog.setStatus(id, field(req, "status"))) { errorPage(res, 400, "Invalid status", "Choose a status from the list."); return; }
        std::string saveError;
        if (!catalog.save(".", saveError)) { errorPage(res, 500, "Status changed, save failed", saveError); return; }
        redirect(res, "/report/" + id + "?updated=1");
    });
    server.Post(R"(/report/([LF][0-9]+)/delete)", [&](const httplib::Request& req, httplib::Response& res) {
        if (field(req, "csrf") != csrf) { errorPage(res, 403, "Request blocked", "Reload the report and try again."); return; }
        std::lock_guard<std::mutex> lock(catalogMutex);
        const std::string id = req.matches[1];
        if (!catalog.erase(id)) { errorPage(res, 404, "Report not found", "That report may have been deleted."); return; }
        std::string saveError;
        if (!catalog.save(".", saveError)) { errorPage(res, 500, "Report deleted, save failed", saveError); return; }
        redirect(res, "/?deleted=" + urlEncode(id));
    });
    server.set_error_handler([](const httplib::Request&, httplib::Response& res) {
        if (res.status == 404) errorPage(res, 404, "Page not found", "There is nothing at this address.");
    });

    std::cout << "PAF-IAST Lost and Found is running at http://127.0.0.1:" << port << "\n"
              << "Run it from the project directory so data files can be found.\n"
              << "Press Ctrl+C to stop.\n";
    if (!server.listen("127.0.0.1", port)) {
        std::cerr << "Could not start server on port " << port << ".\n";
        return 1;
    }
}
