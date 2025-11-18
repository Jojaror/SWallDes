// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "Log.hpp"

Log Log::log_s_;

Log& Log::GetLog() { return log_s_; }

std::string Log::GetMsg() { return msg_; }

Log::Log() {

  file_.open("LOG.txt", std::ios::out | std::ios::trunc);
}

Log::~Log() {

  LogClose();
}

void Log::LogClose() {

  std::lock_guard<std::mutex> lock(mutex_);
  if (file_.is_open()) {
    file_.close();
  }
  msg_.clear();
}

void Log::RegisterLog(const std::string& msg, LogType type) {

  LogMessage log_msg{type, msg, std::chrono::system_clock::now(), std::this_thread::get_id()};
  WriteLog(log_msg);
}

void Log::LogInfo(const std::string& msg)    { RegisterLog(msg, LogType::INFO); }
void Log::LogWarning(const std::string& msg) { RegisterLog(msg, LogType::WARNING); }
void Log::LogError(const std::string& msg)   { RegisterLog(msg, LogType::ERRORF); }
void Log::LogDebug(const std::string& msg)   { RegisterLog(msg, LogType::DEBUG); }
void Log::LogDanger(const std::string& msg)  { RegisterLog(msg, LogType::DANGER); }

void Log::WriteLog(const LogMessage& log_msg) {
  std::lock_guard<std::mutex> lock(mutex_);
  if (file_.is_open()) {
    file_ << FormatLog(log_msg) << std::endl;
    file_.flush();
  }
}

std::string Log::FormatLog(const LogMessage& log_msg) {
  std::ostringstream oss;
  auto t = std::chrono::system_clock::to_time_t(log_msg.timestamp);
  oss << "[" << std::put_time(std::localtime(&t), "%Y-%m-%d %H:%M:%S") << "]";
  switch (log_msg.type) {
    case LogType::INFO:    oss << "[INFO]"; break;
    case LogType::WARNING: oss << "[WARNING]"; break;
    case LogType::ERRORF:   oss << "[ERROR]"; break;
    case LogType::DEBUG:   oss << "[DEBUG]"; break;
    case LogType::DANGER:  oss << "[DANGER]"; break;
  }
  oss << "[TID:" << log_msg.thread_id << "] ";
  oss << log_msg.text;
  return oss.str();
}

void Log::SendMsg(const std::string& msg) {

  if (msg_thread_.joinable()) {
    msg_thread_.join();
  }
  msg_thread_ = std::thread(&Log::SendMsgThread, this, msg);
}

void Log::SendMsgThread(const std::string& msg) {
  
  msg_ = msg;
  std::this_thread::sleep_for(std::chrono::seconds(3));
  msg_.clear();
}
