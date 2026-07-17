#pragma once
#include <string>
#include <vector>

// كلاس مسؤول عن القراءة والكتابة من/إلى ملفات CSV
// نستخدم الفاصلة المنقوطة ; كفاصل بين الحقول لتجنب مشاكل الفواصل العادية داخل النصوص
class FileManager {
public:
    static std::vector<std::string> readLines(const std::string& filename);
    static void writeLines(const std::string& filename, const std::vector<std::string>& lines);
    static void appendLine(const std::string& filename, const std::string& line);
    static std::vector<std::string> split(const std::string& line, char delimiter = ';');
    static void ensureFileExists(const std::string& filename);
};
