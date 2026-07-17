#pragma once
#include <string>

enum class UserRole { Admin, Employee };

class User {
public:
    int id;
    std::string username;
    std::string passwordHash;
    UserRole role;

    User();
    User(int id, const std::string& username, const std::string& passwordHash, UserRole role);

    std::string toCSV() const;
    static User fromCSV(const std::string& line);

    static std::string hashPassword(const std::string& plainPassword);
    static std::string roleToString(UserRole role);
    static UserRole stringToRole(const std::string& str);
};
