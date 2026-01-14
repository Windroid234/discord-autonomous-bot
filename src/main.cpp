#include "agent_loop.hpp"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>


// Simple .env parser
void load_env(const std::string &path) {
  std::ifstream file(path);
  if (!file.is_open())
    return;
  std::string line;
  while (std::getline(file, line)) {
    if (line.empty() || line[0] == '#')
      continue;
    auto delimiterPos = line.find('=');
    if (delimiterPos != std::string::npos) {
      std::string key = line.substr(0, delimiterPos);
      std::string value = line.substr(delimiterPos + 1);
      // Remove carriage return if present
      if (!value.empty() && value.back() == '\r') {
        value.pop_back();
      }
#ifdef _WIN32
      _putenv_s(key.c_str(), value.c_str());
#else
      setenv(key.c_str(), value.c_str(), 1);
#endif
    }
  }
}

int main() {
  load_env(".env");

  std::string discord_token;
  std::string groq_key;
  std::string channel_id;

  // Get env vars (secure way would be GetEnvironmentVariable on Windows but
  // getenv works for portability)
  char *token_ptr = std::getenv("DISCORD_TOKEN");
  if (token_ptr)
    discord_token = token_ptr;

  char *key_ptr = std::getenv("GROQ_API_KEY");
  if (key_ptr)
    groq_key = key_ptr;

  char *chan_ptr = std::getenv("TARGET_CHANNEL_ID");
  if (chan_ptr)
    channel_id = chan_ptr;

  if (discord_token.empty() || groq_key.empty() || channel_id.empty()) {
    std::cerr << "Error: Missing configuration. Set DISCORD_TOKEN, "
                 "GROQ_API_KEY, and TARGET_CHANNEL_ID in .env or environment."
              << std::endl;
    return 1;
  }

  std::cout << "Autonomous Discord Agent (Bare Metal) Starting..." << std::endl;
  std::cout << "Target Channel: " << channel_id << std::endl;

  AgentLoop bot(discord_token, groq_key);
  bot.run(channel_id);

  return 0;
}
