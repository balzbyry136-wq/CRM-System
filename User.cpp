#include "User.h"
#include "FileManager.h"
#include <sstream>
#include <functional>

User::User() : id(0), role(UserRole::Employee) {}

User::User(int id, const std::string& username, const std::string& passwordHash, UserRole role)
    : id(id), username(username), passwordHash(passwordHash), role(role) {}

std::string User::toCSV() const {
    std::ostringstream oss;
    oss << id << ";" << username << ";" << passwordHash << ";" << roleToString(role);
    return oss.str();
}

User User::fromCSV(const std::string& line) {
    std::vector<std::string> f = FileManager::split(line);
    User u;
    if (f.size() < 4) return u;
    u.id = std::stoi(f[0]);
    u.username = f[1];
    u.passwordHash = f[2];
    u.role = stringToRole(f[3]);
    return u;
}

// تشفير بسيط لكلمة المرور لأغراض تعليمية (ليس آمن لبيئة إنتاج حقيقية)
std::string User::hashPassword(const std::string& plainPassword) {
    std::hash<std::string> hasher;
    size_t h = hasher(plainPassword);
    return std::to_string(h);
}

std::string User::roleToString(UserRole role) {
    return role == UserRole::Admin ? "Admin" : "Employee";
}

UserRole User::stringToRole(const std::string& str) {
    return str == "Admin" ? UserRole::Admin : UserRole::Employee;
}
