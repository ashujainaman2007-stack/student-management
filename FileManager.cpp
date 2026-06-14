#include "FileManager.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <sstream>

namespace SMS {

static constexpr uint32_t FILE_MAGIC   = 0x534D5321u;
static constexpr uint32_t FILE_VERSION = 1u;

FileManager::FileManager(std::string filePath) : m_filePath(std::move(filePath)) {}

Result FileManager::load() {
    std::ifstream ifs(m_filePath, std::ios::binary);
    if (!ifs.is_open()) { m_records.clear(); return Result::success("No existing data file found - starting fresh."); }
    uint32_t magic=0, version=0, count=0;
    ifs.read(reinterpret_cast<char*>(&magic),   sizeof(magic));
    ifs.read(reinterpret_cast<char*>(&version), sizeof(version));
    ifs.read(reinterpret_cast<char*>(&count),   sizeof(count));
    if (ifs.fail())          return Result::ioError("Failed to read file header.");
    if (magic != FILE_MAGIC) return Result::ioError("Data file is corrupt.");
    if (version != FILE_VERSION) return Result::ioError("Unsupported file version.");
    m_records.clear(); m_records.reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        Student s;
        ifs.read(reinterpret_cast<char*>(&s), sizeof(Student));
        if (ifs.fail()) return Result::ioError("Unexpected EOF at record " + std::to_string(i+1));
        m_records.push_back(s);
    }
    return Result::success("Loaded " + std::to_string(m_records.size()) + " record(s).");
}

Result FileManager::save() const {
    const std::string tmp = m_filePath + ".tmp";
    {
        std::ofstream ofs(tmp, std::ios::binary | std::ios::trunc);
        if (!ofs.is_open()) return Result::ioError("Cannot open temp file: " + tmp);
        const uint32_t magic=FILE_MAGIC, version=FILE_VERSION, count=(uint32_t)m_records.size();
        ofs.write(reinterpret_cast<const char*>(&magic),   sizeof(magic));
        ofs.write(reinterpret_cast<const char*>(&version), sizeof(version));
        ofs.write(reinterpret_cast<const char*>(&count),   sizeof(count));
        for (const auto& s : m_records)
            ofs.write(reinterpret_cast<const char*>(&s), sizeof(Student));
        if (ofs.fail()) { std::remove(tmp.c_str()); return Result::ioError("Write error."); }
    }
    if (std::rename(tmp.c_str(), m_filePath.c_str()) != 0) {
        std::remove(tmp.c_str());
        return Result::ioError("Failed to rename temp file.");
    }
    return Result::success("Data saved successfully.");
}

Result FileManager::backup() const {
    const auto now = std::chrono::system_clock::now();
    const std::time_t t = std::chrono::system_clock::to_time_t(now);
    char buf[32]; std::strftime(buf, sizeof(buf), "%Y%m%d_%H%M%S", std::localtime(&t));
    const std::string backupPath = m_filePath + ".bak_" + buf;
    std::ifstream src(m_filePath, std::ios::binary);
    if (!src.is_open()) return Result::ioError("Source file not found.");
    std::ofstream dst(backupPath, std::ios::binary | std::ios::trunc);
    if (!dst.is_open()) return Result::ioError("Cannot create backup: " + backupPath);
    dst << src.rdbuf();
    if (dst.fail()) return Result::ioError("Error writing backup.");
    return Result::success("Backup created: " + backupPath);
}

Result FileManager::addStudent(const Student& s) {
    const std::string err = s.validate();
    if (!err.empty()) return Result::invalidData(err);
    if (findByRoll(s.rollNumber).has_value())
        return Result::duplicate("Roll " + std::to_string(s.rollNumber) + " already exists.");
    Student ns = s;
    ns.timestamp = (long long)std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    m_records.push_back(ns);
    return save();
}

Result FileManager::updateStudent(const Student& s) {
    const std::string err = s.validate();
    if (!err.empty()) return Result::invalidData(err);
    auto it = std::find_if(m_records.begin(), m_records.end(),
        [&](const Student& r){ return r.rollNumber == s.rollNumber; });
    if (it == m_records.end())
        return Result::notFound("Roll " + std::to_string(s.rollNumber) + " not found.");
    *it = s;
    it->timestamp = (long long)std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    return save();
}

Result FileManager::deleteStudent(int roll) {
    const auto before = m_records.size();
    m_records.erase(std::remove_if(m_records.begin(), m_records.end(),
        [roll](const Student& r){ return r.rollNumber == roll; }), m_records.end());
    if (m_records.size() == before)
        return Result::notFound("Roll " + std::to_string(roll) + " not found.");
    return save();
}

std::optional<Student> FileManager::findByRoll(int roll) const noexcept {
    for (const auto& s : m_records) if (s.rollNumber == roll) return s;
    return std::nullopt;
}

std::vector<Student> FileManager::findByName(const std::string& name) const {
    std::vector<Student> result;
    std::string lower = name;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    for (const auto& s : m_records) {
        std::string sn(s.name);
        std::transform(sn.begin(), sn.end(), sn.begin(), ::tolower);
        if (sn.find(lower) != std::string::npos) result.push_back(s);
    }
    return result;
}

std::vector<Student> FileManager::searchByCourse(const std::string& course) const {
    std::vector<Student> result;
    std::string lower = course;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    for (const auto& s : m_records) {
        std::string sc(s.course);
        std::transform(sc.begin(), sc.end(), sc.begin(), ::tolower);
        if (sc.find(lower) != std::string::npos) result.push_back(s);
    }
    return result;
}

} // namespace SMS
