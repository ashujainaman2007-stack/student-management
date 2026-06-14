#pragma once
#include "Student.h"
#include <vector>
#include <string>
#include <optional>
#include <cstdint>

namespace SMS {

class FileManager {
public:
    explicit FileManager(std::string filePath);
    Result load();
    Result save() const;
    Result backup() const;
    Result addStudent(const Student& s);
    Result updateStudent(const Student& s);
    Result deleteStudent(int rollNumber);
    [[nodiscard]] std::optional<Student>  findByRoll(int roll)            const noexcept;
    [[nodiscard]] std::vector<Student>    findByName(const std::string& n) const;
    [[nodiscard]] std::vector<Student>    searchByCourse(const std::string& c) const;
    [[nodiscard]] const std::vector<Student>& all()   const noexcept { return m_records; }
    [[nodiscard]] std::size_t             count()     const noexcept { return m_records.size(); }
private:
    std::string          m_filePath;
    std::vector<Student> m_records;
};

} // namespace SMS
