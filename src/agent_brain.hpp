#pragma once

#include <nlohmann/json.hpp>
#include <string>

struct Decision {
  std::string action;
  std::string content;
};

class GroqClient {
public:
  GroqClient(const std::string &api_key);

  Decision decide_action(const std::string &observation,
                         const std::string &bot_username);

private:
  std::string api_key;
  const std::string api_url = "https://api.groq.com/openai/v1/chat/completions";
  const std::string model = "llama-3.1-8b-instant";
};
