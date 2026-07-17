#include "UserManager.h"
#include "FileManager.h"

UserManager::UserManager(const std::string& filename) : filename(filename), nextId(1) {
    FileManager::ensureFileExists(filename);
    load();
    createDefaultAdminIfEmpty();
}

void UserManager::load() {
    users.clear();
    auto lines = FileManager::readLines(filename);
    for (const auto& line : lines) {
        User u = User::fromCSV(line);
        users.push_back(u);
        if (u.id >= nextId) nextId = u.id + 1;
    }
}

void UserManager::save() {
    std::vector<std::string> lines;
    for (const auto& u : users) lines.push_back(u.toCSV());
    FileManager::writeLines(filename, lines);
}

void UserManager::createDefaultAdminIfEmpty() {
    if (users.empty()) {
        addUser("admin", "admin123", UserRole::Admin);
    }
}

User UserManager::addUser(const std::string& username, const std::string& plainPassword, UserRole role) {
    User u(nextId++, username, User::hashPassword(plainPassword), role);
    users.push_back(u);
    save();
    return u;
}

User* UserManager::login(const std::string& username, const std::string& plainPassword) {
    std::string hashed = User::hashPassword(plainPassword);
    for (auto& u : users) {
        if (u.username == username && u.passwordHash == hashed) {
            return &u;
        }
    }
    return nullptr;
}

bool UserManager::usernameExists(const std::string& username) const {
    for (const auto& u : users) {
        if (u.username == username) return true;
    }
    return false;
}

const std::vector<User>& UserManager::getAll() const {
    return users;
}
