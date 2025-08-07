#include "Logger.h"
#include "LogLevel.h"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>

namespace logger {

Logger::Logger(std::string log_file, LogLevel level)
    : level_(level), log_file_(std::move(log_file)) {
  log_file_stream_.open(log_file_, std::ios::out | std::ios::app);
}

Logger::~Logger() {
  if (log_file_stream_.is_open()) {
    log_file_stream_.close();
  }
}

bool Logger::log(const std::string &message, LogLevel level) {
  std::lock_guard<std::mutex> lock(mutex_);
  if (!log_file_stream_.is_open() || level_ > level) {
    return false;
  }

  log_file_stream_ << "[" << timestamp() << "] " << "[" << toString(level)
                   << "] " << message << std::endl;

  return true;
}

void Logger::setLogLevel(LogLevel level) {
  std::lock_guard<std::mutex> lock(mutex_);
  level_ = level;
}

LogLevel Logger::getLogLevel() const {
  std::lock_guard<std::mutex> lock(mutex_);
  return level_;
}

std::string Logger::timestamp() const {
  auto now = std::chrono::system_clock::now();
  auto in_time = std::chrono::system_clock::to_time_t(now);
  std::tm buf{};

#if defined(_WIN32) || defined(_WIN64)
  localtime_s(&buf, &in_time);
#else
  localtime_r(&in_time, &buf);
#endif

  std::ostringstream oss;
  oss << std::put_time(&buf, "%Y-%m-%d %H:%M:%S");
  return oss.str();
}
} // namespace logger
