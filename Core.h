#pragma once

#include "Models.h"
#include <cstddef>
#include <functional>
#include <string>
#include <vector>

class DoublyLinkedList {
    ItemNode* head_ = nullptr;
    ItemNode* tail_ = nullptr;
    std::size_t size_ = 0;
public:
    DoublyLinkedList() = default;
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;
    ~DoublyLinkedList();
    ItemNode* append(const Report& report);
    void erase(ItemNode* node);
    void clear();
    ItemNode* head() const { return head_; }
    std::size_t size() const { return size_; }
};

class IDHashTable {
    struct HashNode {
        std::string key;
        ItemNode* item;
        HashNode* next;
    };
    static constexpr std::size_t TABLE_SIZE = 101;
    HashNode* buckets_[TABLE_SIZE]{};
    static std::size_t bucket(const std::string& key);
public:
    IDHashTable() = default;
    IDHashTable(const IDHashTable&) = delete;
    IDHashTable& operator=(const IDHashTable&) = delete;
    ~IDHashTable();
    bool insert(const std::string& key, ItemNode* item);
    ItemNode* find(const std::string& key) const;
    bool erase(const std::string& key);
    void clear();
};

class ReportQueue {
    struct QueueNode {
        Report report;
        QueueNode* next;
    };
    QueueNode* front_ = nullptr;
    QueueNode* rear_ = nullptr;
    std::size_t size_ = 0;
public:
    ReportQueue() = default;
    ReportQueue(const ReportQueue&) = delete;
    ReportQueue& operator=(const ReportQueue&) = delete;
    ~ReportQueue();
    void enqueue(const Report& report);
    bool dequeue(Report& report);
    std::size_t size() const { return size_; }
};

bool validDate(const Date& date);
bool parseDate(const std::string& text, Date& date);
std::string formatDate(const Date& date);
bool validateReport(const Report& report, std::string& error);
std::string normalize(const std::string& text);
std::vector<MatchResult> mergeSortMatches(std::vector<MatchResult> matches);

class Matcher {
public:
    static MatchResult score(const Report& target, const ItemNode* candidate);
};

class Catalog {
    DoublyLinkedList lost_;
    DoublyLinkedList found_;
    IDHashTable index_;
    ReportQueue intake_;
    int nextLost_ = 101;
    int nextFound_ = 101;
    bool insertExisting(const Report& report, std::string& error);
public:
    Catalog() = default;
    Catalog(const Catalog&) = delete;
    Catalog& operator=(const Catalog&) = delete;
    void enqueue(const Report& report) { intake_.enqueue(report); }
    std::vector<std::string> processQueue(std::vector<std::string>& errors);
    const ItemNode* find(const std::string& id) const { return index_.find(id); }
    bool setStatus(const std::string& id, const std::string& status);
    bool erase(const std::string& id);
    std::vector<const ItemNode*> search(const std::string& query) const;
    std::vector<MatchResult> matches(const std::string& id) const;
    void each(const std::function<void(const Report&)>& action) const;
    std::size_t lostCount() const { return lost_.size(); }
    std::size_t foundCount() const { return found_.size(); }
    std::size_t queuedCount() const { return intake_.size(); }
    bool save(const std::string& directory, std::string& error) const;
    bool load(const std::string& directory, std::string& error);
};
