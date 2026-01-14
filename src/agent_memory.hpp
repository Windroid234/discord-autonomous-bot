#pragma once

#include "agent_body.hpp"
#include <nlohmann/json.hpp>
#include <string>
#include <vector>


class AgentMemory {
public:
  AgentMemory(const std::string &channel_id);

  // Add new messages to history (deduplicating if needed)
  void add_messages(const std::vector<Message> &messages);

  // Get the last N messages as a formatted JSON string for the Brain
  std::string get_context_json(int limit = 50);

private:
  std::string file_path;
  std::string channel_id;

  // Load existing history from file
  std::vector<Message> load_history();

  // Save full history to file
  void save_history(const std::vector<Message> &history);
};
