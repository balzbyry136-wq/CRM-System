#include "Deal.h"
#include "FileManager.h"
#include <sstream>

Deal::Deal() : id(0), customerId(0), amount(0), status(DealStatus::Pending) {}

Deal::Deal(int id, int customerId, const std::string& title, double amount,
           DealStatus status, const std::string& date)
    : id(id), customerId(customerId), title(title), amount(amount), status(status), date(date) {}

std::string Deal::toCSV() const {
    std::ostringstream oss;
    oss << id << ";" << customerId << ";" << title << ";" << amount << ";"
        << statusToString(status) << ";" << date;
    return oss.str();
}

Deal Deal::fromCSV(const std::string& line) {
    std::vector<std::string> f = FileManager::split(line);
    Deal d;
    if (f.size() < 6) return d;
    d.id = std::stoi(f[0]);
    d.customerId = std::stoi(f[1]);
    d.title = f[2];
    d.amount = std::stod(f[3]);
    d.status = stringToStatus(f[4]);
    d.date = f[5];
    return d;
}

std::string Deal::statusToString(DealStatus status) {
    switch (status) {
        case DealStatus::Won: return "Won";
        case DealStatus::Lost: return "Lost";
        default: return "Pending";
    }
}

DealStatus Deal::stringToStatus(const std::string& str) {
    if (str == "Won") return DealStatus::Won;
    if (str == "Lost") return DealStatus::Lost;
    return DealStatus::Pending;
}
