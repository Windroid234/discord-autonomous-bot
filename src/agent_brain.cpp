#include "agent_brain.hpp"
#include <cpr/cpr.h>
#include <iostream>

GroqClient::GroqClient(const std::string &api_key) : api_key(api_key) {}

Decision GroqClient::decide_action(const std::string &observation,
                                   const std::string &bot_username) {

  // STRICT SYSTEM PROMPT
  std::string system_prompt =
      "You are user '" + bot_username +
      "'. You are a friendly, chill person hanging out in a chat room. "
      "You speak naturally, informally, and authentically. "
      "Use lower-case often. "
      ""
      "CONTEXT RULES:"
      "You see a chat log below. The messages are in chronological order."
      "Your JOB is to reply to the VERY LAST message in the list."
      "Do NOT reply to old messages. Focus ONLY on the most recent activity."
      ""
      "DECISION RULES:"
      "1. If the last message is from YOU ('" +
      bot_username +
      "'), IGNORE it (do not double-post)."
      "2. If the last message is from someone else, you should usually reply."
      "3. If the conversation is clearly dead, you can ignore."
      ""
      "Output specific JSON format: {\"action\": \"post\", \"content\": "
      "\"...\"}. "
      "Use \"action\": \"ignore\" if you decide not to post.";

  nlohmann::json payload = {{"model", model},
                            {"messages",
                             {{{"role", "system"}, {"content", system_prompt}},
                              {{"role", "user"}, {"content", observation}}}},
                            {"response_format", {{"type", "json_object"}}}};

  cpr::Response r =
      cpr::Post(cpr::Url{api_url},
                cpr::Header{{"Authorization", "Bearer " + api_key},
                            {"Content-Type", "application/json"}},
                cpr::Body{payload.dump()});

  if (r.status_code != 200) {
    std::cerr << "[GroqClient] Error: " << r.status_code << " " << r.text
              << std::endl;
    return {"ignore", ""};
  }

  // DEBUG: Print raw response
  std::cout << "[GroqClient] DEBUG Raw Response: " << r.text << std::endl;

  try {
    nlohmann::json response = nlohmann::json::parse(r.text);
    std::string content = response["choices"][0]["message"]["content"];
    nlohmann::json decision_json = nlohmann::json::parse(content);

    return {decision_json.value("action", "ignore"),
            decision_json.value("content", "")};
  } catch (const std::exception &e) {
    std::cerr << "[GroqClient] JSON Parse Error: " << e.what() << std::endl;
    return {"ignore", ""};
  }
}
