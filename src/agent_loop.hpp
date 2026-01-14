#pragma once

#include "agent_body.hpp"
#include "agent_brain.hpp"
#include <atomic>

class AgentLoop {
public:
  AgentLoop(const std::string &discord_token, const std::string &groq_key);
  void run(const std::string &target_channel_id);

private:
  DiscordClient body;
  GroqClient brain;
  std::string last_latest_message_id;
};
