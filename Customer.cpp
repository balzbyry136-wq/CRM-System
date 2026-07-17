#include "Customer.h"
#include "FileManager.h"
#include <sstream>

Customer::Customer() : id(0) {}

Customer::Customer(int id, const std::string& name, const std::string& phone,
                     const std::string& email, const std::string& address, const std::string& notes)
    : id(id), name(name), phone(phone), email(email), address(address), notes(notes) {}

std::string Customer::toCSV() const {
    std::ostringstream oss;
    oss << id << ";" << name << ";" << phone << ";" << email << ";" << address << ";" << notes;
    return oss.str();
}

Customer Customer::fromCSV(const std::string& line) {
    std::vector<std::string> f = FileManager::split(line);
    Customer c;
    if (f.size() < 6) return c;
    c.id = std::stoi(f[0]);
    c.name = f[1];
    c.phone = f[2];
    c.email = f[3];
    c.address = f[4];
    c.notes = f[5];
    return c;
}
