#include "agent_body.hpp"
#include <cpr/cpr.h>
#include <iostream>

DiscordClient::DiscordClient(const std::string &token) : token(token) {}

std::vector<Message> DiscordClient::get_messages(const std::string &channel_id,
                                                 int limit) {
  std::string url = api_base + "/channels/" + channel_id + "/messages";

  cpr::Response r = cpr::Get(cpr::Url{url},
                             cpr::Header{{"Authorization", token},
                                         {"Content-Type", "application/json"}},
                             cpr::Parameters{{"limit", std::to_string(limit)}});

  std::vector<Message> messages;

  if (r.status_code != 200) {
    std::cerr << "[DiscordClient] Error fetching messages: " << r.status_code
              << " " << r.text << std::endl;
    return messages;
  }

  try {
    nlohmann::json j = nlohmann::json::parse(r.text);
    if (j.is_array()) {
      for (const auto &item : j) {
        Message msg;
        msg.id = item.value("id", "");
        msg.content = item.value("content", "");
        msg.channel_id = item.value("channel_id", "");
        if (item.contains("author")) {
          msg.author_username = item["author"].value("username", "Unknown");
        }
        messages.push_back(msg);
      }
    }
  } catch (const std::exception &e) {
    std::cerr << "[DiscordClient] JSON Parse Error: " << e.what() << std::endl;
  }

  return messages;
}

std::string DiscordClient::get_current_username() {
  cpr::Response r = cpr::Get(cpr::Url{api_base + "/users/@me"},
                             cpr::Header{{"Authorization", token}});

  if (r.status_code != 200) {
    std::cerr << "[DiscordClient] Error fetching self: " << r.status_code << " "
              << r.text << std::endl;
    return "Unknown";
  }

  try {
    nlohmann::json j = nlohmann::json::parse(r.text);
    return j.value("username", "Unknown");
  } catch (...) {
    return "Unknown";
  }
}

bool DiscordClient::send_typing(const std::string &channel_id) {
  std::string url = api_base + "/channels/" + channel_id + "/typing";
  cpr::Response r = cpr::Post(
      cpr::Url{url}, cpr::Header{{"Authorization", token},
                                 {"Content-Length", "0"}}); // Empty body

  // 204 No Content is success usually
  if (r.status_code != 204 && r.status_code != 200) {
    // std::cerr << "[DiscordClient] Error sending typing: " << r.status_code <<
    // std::endl;
    return false;
  }
  return true;
}

bool DiscordClient::post_message(const std::string &channel_id,
                                 const std::string &content) {
  std::string url = api_base + "/channels/" + channel_id + "/messages";

  nlohmann::json payload = {{"content", content}};

  cpr::Response r = cpr::Post(cpr::Url{url},
                              cpr::Header{{"Authorization", token},
                                          {"Content-Type", "application/json"}},
                              cpr::Body{payload.dump()});

  if (r.status_code != 200 && r.status_code != 201) {
    std::cerr << "[DiscordClient] Error sending message: " << r.status_code
              << " " << r.text << std::endl;
    return false;
  }

  return true;
}
