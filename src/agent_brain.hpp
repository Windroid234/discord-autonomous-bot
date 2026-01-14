#pragma once

#include <nlohmann/json.hpp>
#include <string>

struct Decision {
  std::string action; // "post" or "ignore"
  std::string content;
};

class GroqClient {
public:
  GroqClient(const std::string &api_key);

  // Send observation to Groq and get a decision
  // Includes bot_username for self-identification in system prompt
  Decision decide_action(const std::string &observation,
                         const std::string &bot_username);

private:
  std::string api_key;
  const std::string api_url = "https://api.groq.com/openai/v1/chat/completions";
  const std::string model = "llama-3.1-8b-instant";
};
