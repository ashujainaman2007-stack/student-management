#include "Student.h"
#include <cstring>
#include <sstream>
#include <regex>

namespace SMS {

bool Student::isValid() const noexcept { return validate().empty(); }

std::string Student::validate() const {
    std::ostringstream err;
    if (rollNumber < MIN_ROLL || rollNumber > MAX_ROLL)
        err << "Roll number must be between " << MIN_ROLL << " and " << MAX_ROLL << ".\n";
    if (std::strlen(name) == 0)
        err << "Name cannot be empty.\n";
    if (age < 5 || age > 120)
        err << "Age must be between 5 and 120.\n";
    if (gpa < MIN_GPA || gpa > MAX_GPA)
        err << "GPA must be between " << MIN_GPA << " and " << MAX_GPA << ".\n";
    if (std::strlen(course) == 0)
        err << "Course cannot be empty.\n";
    if (std::strlen(email) > 0) {
        const std::string em(email);
        const std::regex  pat(R"(^[A-Za-z0-9._%+\-]+@[A-Za-z0-9.\-]+\.[A-Za-z]{2,}$)");
        if (!std::regex_match(em, pat))
            err << "Email address format is invalid.\n";
    }
    return err.str();
}

} // namespace SMS
