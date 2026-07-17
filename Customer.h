#pragma once
#include <string>

class Customer {
public:
    int id;
    std::string name;
    std::string phone;
    std::string email;
    std::string address;
    std::string notes;

    Customer();
    Customer(int id, const std::string& name, const std::string& phone,
              const std::string& email, const std::string& address, const std::string& notes);

    std::string toCSV() const;
    static Customer fromCSV(const std::string& line);
};
