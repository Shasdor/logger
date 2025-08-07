#pragma once

#include "ILogger.h"
#include "LogLevel.h"
#include <fstream>
#include <iostream>
#include <mutex>
#include <string>

namespace logger {

class Logger : public ILogger {
public:
  Logger(std::string log_file, LogLevel level = LogLevel::INFO);
  bool log(const std::string &message, LogLevel level) override;
  ~Logger();

  void setLogLevel(LogLevel level) override;
  LogLevel getLogLevel() const override;

private:
  LogLevel level_;
  std::string log_file_;
  std::ofstream log_file_stream_;
  mutable std::mutex mutex_;

  std::string timestamp() const;
};
} // namespace logger
