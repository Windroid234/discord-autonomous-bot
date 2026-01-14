#include "agent_memory.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

AgentMemory::AgentMemory(const std::string &channel_id)
    : channel_id(channel_id) {
  // Create chathist directory if not exists
  if (!fs::exists("chathist")) {
    fs::create_directory("chathist");
  }
  file_path = "chathist/" + channel_id + ".json";
}

std::vector<Message> AgentMemory::load_history() {
  std::vector<Message> history;
  if (!fs::exists(file_path))
    return history;

  try {
    std::ifstream f(file_path);
    nlohmann::json j;
    f >> j;

    for (const auto &item : j) {
      Message msg;
      msg.id = item.value("id", "");
      msg.author_username = item.value("user", "Unknown");
      msg.content = item.value("content", "");
      msg.channel_id = this->channel_id; // Implicit
      history.push_back(msg);
    }
  } catch (...) {
    std::cerr << "[Memory] Failed to load history file." << std::endl;
  }
  return history;
}

void AgentMemory::save_history(const std::vector<Message> &history) {
  nlohmann::json j = nlohmann::json::array();
  for (const auto &msg : history) {
    j.push_back({{"id", msg.id},
                 {"user", msg.author_username},
                 {"content", msg.content}});
  }

  std::ofstream f(file_path);
  f << j.dump(4);
}

void AgentMemory::add_messages(const std::vector<Message> &new_messages) {
  // 1. Load existing
  auto history = load_history();

  // 2. Add new ones if they don't exist
  for (const auto &msg : new_messages) {
    bool exists = false;
    for (const auto &existing : history) {
      if (existing.id == msg.id) {
        exists = true;
        break;
      }
    }
    if (!exists) {
      history.push_back(msg);
    }
  }

  // 3. STRICT CHRONOLOGY: Sort by ID (Snowflake)
  // Store as string, but compare as numbers (length first, then string)
  std::sort(history.begin(), history.end(),
            [](const Message &a, const Message &b) {
              if (a.id.length() != b.id.length()) {
                return a.id.length() < b.id.length();
              }
              return a.id < b.id;
            });

  // 4. Save
  save_history(history);
}

std::string AgentMemory::get_context_json(int limit) {
  auto history = load_history();

  // Take last 'limit' messages
  if (history.size() > limit) {
    history.erase(history.begin(), history.end() - limit);
  }

  nlohmann::json j = nlohmann::json::array();
  for (const auto &msg : history) {
    j.push_back({{"user", msg.author_username}, {"content", msg.content}});
  }
  return j.dump();
}
