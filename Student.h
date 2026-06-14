#pragma once
#include <string>
#include <cstdint>

namespace SMS {

constexpr int    MAX_NAME_LEN   = 100;
constexpr int    MAX_COURSE_LEN = 100;
constexpr int    MAX_EMAIL_LEN  = 150;
constexpr double MAX_GPA        = 4.0;
constexpr double MIN_GPA        = 0.0;
constexpr int    MIN_ROLL       = 1;
constexpr int    MAX_ROLL       = 999999;

struct Student {
    int       rollNumber             = 0;
    char      name[MAX_NAME_LEN]    = {};
    char      course[MAX_COURSE_LEN]= {};
    char      email[MAX_EMAIL_LEN]  = {};
    int       age                   = 0;
    double    gpa                   = 0.0;
    long long timestamp             = 0;

    [[nodiscard]] bool        isValid()  const noexcept;
    [[nodiscard]] std::string validate() const;
};

enum class Status { OK=0, NOT_FOUND, DUPLICATE, INVALID_DATA, IO_ERROR };

struct Result {
    Status      status  = Status::OK;
    std::string message;
    [[nodiscard]] bool ok() const noexcept { return status == Status::OK; }
    static Result success(const std::string& m="")     { return {Status::OK,           m}; }
    static Result notFound(const std::string& m="")    { return {Status::NOT_FOUND,    m}; }
    static Result duplicate(const std::string& m="")   { return {Status::DUPLICATE,    m}; }
    static Result invalidData(const std::string& m="") { return {Status::INVALID_DATA, m}; }
    static Result ioError(const std::string& m="")     { return {Status::IO_ERROR,     m}; }
};

} // namespace SMS
