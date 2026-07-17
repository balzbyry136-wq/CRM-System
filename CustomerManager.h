#pragma once
#include "Customer.h"
#include <vector>
#include <string>

class CustomerManager {
private:
    std::string filename;
    std::vector<Customer> customers;
    int nextId;

public:
    explicit CustomerManager(const std::string& filename);
    void load();
    void save();

    Customer addCustomer(const std::string& name, const std::string& phone,
                          const std::string& email, const std::string& address,
                          const std::string& notes);
    bool editCustomer(int id, const std::string& name, const std::string& phone,
                       const std::string& email, const std::string& address,
                       const std::string& notes);
    bool deleteCustomer(int id);
    Customer* findById(int id);
    std::vector<Customer> searchByName(const std::string& keyword) const;
    const std::vector<Customer>& getAll() const;
    int count() const;
};
