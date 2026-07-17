#pragma once
#include "User.h"
#include <vector>
#include <string>

class UserManager {
private:
    std::string filename;
    std::vector<User> users;
    int nextId;

public:
    explicit UserManager(const std::string& filename);
    void load();
    void save();

    void createDefaultAdminIfEmpty();
    User addUser(const std::string& username, const std::string& plainPassword, UserRole role);
    User* login(const std::string& username, const std::string& plainPassword);
    bool usernameExists(const std::string& username) const;
    const std::vector<User>& getAll() const;
};
