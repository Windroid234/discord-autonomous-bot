#pragma once

#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Message {
  std::string id;
  std::string author_username;
  std::string content;
  std::string channel_id;
};

class DiscordClient {
public:
  DiscordClient(const std::string &token);

  // Fetch the last N messages from a channel
  std::vector<Message> get_messages(const std::string &channel_id,
                                    int limit = 10);

  // Fetch the current user's username (for self-identification)
  std::string get_current_username();

  // Trigger "Typing..." status
  bool send_typing(const std::string &channel_id);

  // Post a message to a channel
  bool post_message(const std::string &channel_id, const std::string &content);

private:
  std::string token;
  const std::string api_base = "https://discord.com/api/v9";
};
