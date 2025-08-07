#include "logger/LogLevel.h"
#include "logger/Logger.h"

#include <atomic>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <sstream>
#include <string>
#include <thread>

using namespace logger;

struct LogEntry {
  std::string message;
  LogLevel level;
};

std::queue<LogEntry> log_queue;
std::mutex log_queue_mutex;
std::condition_variable log_queue_cv;
std::atomic<bool> running{true};

void loggerThread(ILogger *logger) {
  while (running.load() || !log_queue.empty()) {
    std::unique_lock<std::mutex> lock(log_queue_mutex);
    log_queue_cv.wait(lock,
                      [] { return !log_queue.empty() || !running.load(); });

    while (!log_queue.empty()) {
      auto entry = log_queue.front();
      log_queue.pop();
      lock.unlock();
      logger->log(entry.message, entry.level);
      lock.lock();
    }
  }
}

int main(int argc, char *argv[]) {
  if (argc < 3) {
    std::cerr << "Usage: ./log_app <log_file> <default_log_level>\n";
    return 1;
  }

  std::string log_file = argv[1];
  LogLevel default_level = fromString(argv[2]);
  Logger logger(log_file, default_level);

  std::thread log_thread(loggerThread, &logger);

  while (true) {
    std::cout << "\n=== Logger Menu ===\n";
    std::cout << "1) Log message\n";
    std::cout << "2) Change default log level\n";
    std::cout << "3) Quit\n";
    std::cout << "Select option: ";

    std::string choice;
    std::getline(std::cin, choice);

    if (choice == "1") {
      std::string message;
      std::string level_input;

      std::cout << "Enter message: ";
      std::getline(std::cin, message);
      std::cout << "Enter level (DEBUG, INFO, ERROR) [default = "
                << toString(default_level) << "]: ";
      std::getline(std::cin, level_input);

      LogLevel level = default_level;
      if (!level_input.empty()) {
        level = fromString(level_input);
      }

      {
        std::lock_guard<std::mutex> lock(log_queue_mutex);
        log_queue.push({message, level});
      }
      log_queue_cv.notify_one();

    } else if (choice == "2") {
      std::string new_level;
      std::cout << "Enter new default log level (DEBUG, INFO, ERROR): ";
      std::getline(std::cin, new_level);
      default_level = fromString(new_level);
      logger.setLogLevel(default_level);
      std::cout << "Default log level changed to "
                << toString(logger.getLogLevel()) << ".\n";

    } else if (choice == "3") {
      std::cout << "Exiting...\n";
      break;

    } else {
      std::cout << "Invalid option. Try again.\n";
    }
  }

  running = false;
  log_queue_cv.notify_all();
  log_thread.join();

  std::cout << "Logging finished.\n";
  return 0;
}
