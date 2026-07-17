#include "CustomerManager.h"
#include "FileManager.h"
#include <algorithm>

CustomerManager::CustomerManager(const std::string& filename) : filename(filename), nextId(1) {
    FileManager::ensureFileExists(filename);
    load();
}

void CustomerManager::load() {
    customers.clear();
    auto lines = FileManager::readLines(filename);
    for (const auto& line : lines) {
        Customer c = Customer::fromCSV(line);
        customers.push_back(c);
        if (c.id >= nextId) nextId = c.id + 1;
    }
}

void CustomerManager::save() {
    std::vector<std::string> lines;
    for (const auto& c : customers) lines.push_back(c.toCSV());
    FileManager::writeLines(filename, lines);
}

Customer CustomerManager::addCustomer(const std::string& name, const std::string& phone,
                                       const std::string& email, const std::string& address,
                                       const std::string& notes) {
    Customer c(nextId++, name, phone, email, address, notes);
    customers.push_back(c);
    save();
    return c;
}

bool CustomerManager::editCustomer(int id, const std::string& name, const std::string& phone,
                                    const std::string& email, const std::string& address,
                                    const std::string& notes) {
    Customer* c = findById(id);
    if (!c) return false;
    c->name = name;
    c->phone = phone;
    c->email = email;
    c->address = address;
    c->notes = notes;
    save();
    return true;
}

bool CustomerManager::deleteCustomer(int id) {
    auto it = std::remove_if(customers.begin(), customers.end(),
                              [id](const Customer& c) { return c.id == id; });
    if (it == customers.end()) return false;
    customers.erase(it, customers.end());
    save();
    return true;
}

Customer* CustomerManager::findById(int id) {
    for (auto& c : customers) {
        if (c.id == id) return &c;
    }
    return nullptr;
}

std::vector<Customer> CustomerManager::searchByName(const std::string& keyword) const {
    std::vector<Customer> result;
    for (const auto& c : customers) {
        if (c.name.find(keyword) != std::string::npos) {
            result.push_back(c);
        }
    }
    return result;
}

const std::vector<Customer>& CustomerManager::getAll() const {
    return customers;
}

int CustomerManager::count() const {
    return static_cast<int>(customers.size());
}
