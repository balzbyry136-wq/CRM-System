#pragma once
#include <string>

enum class DealStatus { Pending, Won, Lost };

class Deal {
public:
    int id;
    int customerId;
    std::string title;
    double amount;
    DealStatus status;
    std::string date; // YYYY-MM-DD

    Deal();
    Deal(int id, int customerId, const std::string& title, double amount,
         DealStatus status, const std::string& date);

    std::string toCSV() const;
    static Deal fromCSV(const std::string& line);

    static std::string statusToString(DealStatus status);
    static DealStatus stringToStatus(const std::string& str);
};
