#include "DealManager.h"
#include "FileManager.h"
#include <algorithm>

DealManager::DealManager(const std::string& filename) : filename(filename), nextId(1) {
    FileManager::ensureFileExists(filename);
    load();
}

void DealManager::load() {
    deals.clear();
    auto lines = FileManager::readLines(filename);
    for (const auto& line : lines) {
        Deal d = Deal::fromCSV(line);
        deals.push_back(d);
        if (d.id >= nextId) nextId = d.id + 1;
    }
}

void DealManager::save() {
    std::vector<std::string> lines;
    for (const auto& d : deals) lines.push_back(d.toCSV());
    FileManager::writeLines(filename, lines);
}

Deal DealManager::addDeal(int customerId, const std::string& title, double amount,
                           DealStatus status, const std::string& date) {
    Deal d(nextId++, customerId, title, amount, status, date);
    deals.push_back(d);
    save();
    return d;
}

bool DealManager::editDeal(int id, const std::string& title, double amount,
                            DealStatus status, const std::string& date) {
    Deal* d = findById(id);
    if (!d) return false;
    d->title = title;
    d->amount = amount;
    d->status = status;
    d->date = date;
    save();
    return true;
}

bool DealManager::deleteDeal(int id) {
    auto it = std::remove_if(deals.begin(), deals.end(),
                              [id](const Deal& d) { return d.id == id; });
    if (it == deals.end()) return false;
    deals.erase(it, deals.end());
    save();
    return true;
}

Deal* DealManager::findById(int id) {
    for (auto& d : deals) {
        if (d.id == id) return &d;
    }
    return nullptr;
}

std::vector<Deal> DealManager::getByCustomer(int customerId) const {
    std::vector<Deal> result;
    for (const auto& d : deals) {
        if (d.customerId == customerId) result.push_back(d);
    }
    return result;
}

std::vector<Deal> DealManager::getByStatus(DealStatus status) const {
    std::vector<Deal> result;
    for (const auto& d : deals) {
        if (d.status == status) result.push_back(d);
    }
    return result;
}

const std::vector<Deal>& DealManager::getAll() const {
    return deals;
}

double DealManager::totalAmountWon() const {
    double total = 0;
    for (const auto& d : deals) {
        if (d.status == DealStatus::Won) total += d.amount;
    }
    return total;
}

int DealManager::count() const {
    return static_cast<int>(deals.size());
}
