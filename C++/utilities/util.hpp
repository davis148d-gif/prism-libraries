#pragma once

#include <exception>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <typeinfo>

namespace rgb_prime {

inline std::string rgb_text(std::string_view text, int r, int g, int b) {
    std::ostringstream output;

    output << "\033[38;2;"
           << r << ';'
           << g << ';'
           << b << 'm'
           << text
           << "\033[0m";

    return output.str();
}

inline bool checkPrime(unsigned long long n) {
    if (n <= 1)
        return false;

    if (n <= 3)
        return true;

    if (n % 2 == 0 || n % 3 == 0)
        return false;

    for (unsigned long long i = 5; i <= n / i; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    }

    return true;
}

inline bool checkPrime(long long n) {
    return n >= 0 && checkPrime(static_cast<unsigned long long>(n));
}

inline std::string invalid(const std::exception& error) {
    std::string detail;

    if (error.what() && error.what()[0] != '\0')
        detail = " (" + std::string(error.what()) + ")";

    std::string message;

    if (dynamic_cast<const std::invalid_argument*>(&error))
        message = "Invalid argument";
    else if (dynamic_cast<const std::domain_error*>(&error))
        message = "Invalid domain";
    else if (dynamic_cast<const std::length_error*>(&error))
        message = "Invalid length";
    else if (dynamic_cast<const std::out_of_range*>(&error))
        message = "Invalid index";
    else if (dynamic_cast<const std::overflow_error*>(&error))
        message = "Numeric overflow";
    else if (dynamic_cast<const std::underflow_error*>(&error))
        message = "Numeric underflow";
    else if (dynamic_cast<const std::range_error*>(&error))
        message = "Numeric range error";
    else if (dynamic_cast<const std::system_error*>(&error))
        message = "Operating system error";
    else if (dynamic_cast<const std::runtime_error*>(&error))
        message = "Runtime error";
    else if (dynamic_cast<const std::logic_error*>(&error))
        message = "Logic error";
    else if (dynamic_cast<const std::bad_alloc*>(&error))
        message = "Memory allocation failed";
    else if (dynamic_cast<const std::bad_cast*>(&error))
        message = "Invalid type conversion";
    else if (dynamic_cast<const std::bad_typeid*>(&error))
        message = "Invalid type information";
    else if (dynamic_cast<const std::bad_exception*>(&error))
        message = "Unexpected exception";
    else
        message = "Caught " + std::string(typeid(error).name());

    return message + ". Please try again." + detail;
}

inline std::string invalid(std::string_view exception_name) {
    if (exception_name.empty())
        return "Caught an unknown C++ error. Please try again.";

    std::string name(exception_name);
    std::string message;

    if (name == "std::invalid_argument")
        message = "Invalid argument";
    else if (name == "std::domain_error")
        message = "Invalid domain";
    else if (name == "std::length_error")
        message = "Invalid length";
    else if (name == "std::out_of_range")
        message = "Invalid index";
    else if (name == "std::overflow_error")
        message = "Numeric overflow";
    else if (name == "std::underflow_error")
        message = "Numeric underflow";
    else if (name == "std::range_error")
        message = "Numeric range error";
    else if (name == "std::system_error")
        message = "Operating system error";
    else if (name == "std::runtime_error")
        message = "Runtime error";
    else if (name == "std::logic_error")
        message = "Logic error";
    else if (name == "std::bad_alloc")
        message = "Memory allocation failed";
    else if (name == "std::bad_cast")
        message = "Invalid type conversion";
    else if (name == "std::bad_typeid")
        message = "Invalid type information";
    else if (name == "std::bad_exception")
        message = "Unexpected exception";
    else
        message = "Caught " + name;

    return message + ". Please try again.";
}

}
