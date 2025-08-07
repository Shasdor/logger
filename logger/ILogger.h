#pragma once

#include "LogLevel.h"
#include <string>

namespace logger {

class ILogger {
public:
  virtual bool log(const std::string &message, LogLevel level) = 0;
  virtual ~ILogger() = default;

  virtual void setLogLevel(LogLevel level) = 0;
  virtual LogLevel getLogLevel() const = 0;
};
} // namespace logger
