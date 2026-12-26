#pragma once

#include <array>
#include <string>

struct Date {
    int day = 1;
    int month = 1;
    int year = 2000;
};

struct Report {
    std::string id;
    char type = 'L';
    std::string itemName;
    std::string category;
    std::string color;
    std::string description;
    std::string location;
    std::string studentName;
    std::string contact;
    std::string status = "ACTIVE";
    Date date;
};

struct ItemNode {
    Report report;
    ItemNode* prev = nullptr;
    ItemNode* next = nullptr;
};

struct MatchResult {
    const ItemNode* candidate = nullptr;
    int score = 0;
    std::array<int, 6> breakdown{};
};
