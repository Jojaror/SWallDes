// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
#include <thread>
#include <iomanip>
#include <mutex>


enum class LogType {
  INFO,
  WARNING,
  ERRORF,
  DEBUG,
  DANGER
};

struct LogMessage {
  LogType type;
  std::string text;
  std::chrono::system_clock::time_point timestamp;
  std::thread::id thread_id;
};

class Log {

public:
  void RegisterLog(const std::string& msg, LogType type = LogType::INFO);
  void SendMsg(const std::string& msg);
  std::string GetMsg();
  void LogClose();
  void LogInfo(const std::string& msg);
  void LogWarning(const std::string& msg);
  void LogError(const std::string& msg);
  void LogDebug(const std::string& msg);
  void LogDanger(const std::string& msg);
public:
	static Log& GetLog();
	Log(const Log&) = delete;
	Log(Log&&) = delete;
	Log& operator=(const Log&) = delete;
	Log& operator=(const Log&&) = delete;
protected:
  Log();
  ~Log();
private:
  void SendMsgThread(const std::string& msg_);
  void WriteLog(const LogMessage& log_msg);
  std::string FormatLog(const LogMessage& log_msg);
private:
  std::thread msg_thread_;
  std::ofstream file_;
  std::string msg_;
  std::mutex mutex_;
private:
  static Log log_s_;
};
