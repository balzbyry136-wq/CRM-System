#pragma once
#include "Deal.h"
#include <vector>
#include <string>

class DealManager {
private:
    std::string filename;
    std::vector<Deal> deals;
    int nextId;

public:
    explicit DealManager(const std::string& filename);
    void load();
    void save();

    Deal addDeal(int customerId, const std::string& title, double amount,
                 DealStatus status, const std::string& date);
    bool editDeal(int id, const std::string& title, double amount,
                  DealStatus status, const std::string& date);
    bool deleteDeal(int id);
    Deal* findById(int id);
    std::vector<Deal> getByCustomer(int customerId) const;
    std::vector<Deal> getByStatus(DealStatus status) const;
    const std::vector<Deal>& getAll() const;
    double totalAmountWon() const;
    int count() const;
};
