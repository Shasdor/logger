#pragma once

#include <algorithm>
#include <string>

namespace logger {

enum class LogLevel {
  DEBUG,
  INFO,
  ERROR,
};

inline std::string toUpperCase(const std::string &str) {
  std::string upper = str;
  std::transform(upper.begin(), upper.end(), upper.begin(),
                 [](unsigned char c) { return std::toupper(c); });
  return upper;
}

inline std::string toString(LogLevel level) {
  switch (level) {
  case LogLevel::DEBUG:
    return "DEBUG";
  case LogLevel::INFO:
    return "INFO";
  case LogLevel::ERROR:
    return "ERROR";
  default:
    return "INFO";
  }
}

inline LogLevel fromString(const std::string &str) {
  std::string upper = toUpperCase(str);
  if (upper == "DEBUG") {
    return LogLevel::DEBUG;
  } else if (upper == "INFO") {
    return LogLevel::INFO;
  } else if (upper == "ERROR") {
    return LogLevel::ERROR;
  }
  return LogLevel::INFO;
}

} // namespace logger
