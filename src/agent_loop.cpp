#include "agent_loop.hpp"
#include "agent_memory.hpp"
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

AgentLoop::AgentLoop(const std::string &discord_token,
                     const std::string &groq_key)
    : body(discord_token), brain(groq_key) {}

void AgentLoop::run(const std::string &target_channel_id) {
  std::cout << "[Agent] Loop started. Monitoring channel: " << target_channel_id
            << std::endl;

  // Initialize Memory
  AgentMemory memory(target_channel_id);

  std::string bot_username = body.get_current_username();
  std::cout << "[Agent] Identified as: " << bot_username << std::endl;

  while (true) {
    // 1. Observe (Last 10 from Discord)
    auto messages = body.get_messages(target_channel_id);
    if (!messages.empty()) {
      std::string newest_id = messages[0].id;

      // Update Memory with whatever we see
      memory.add_messages(messages);

      if (newest_id != last_latest_message_id) {

        // Logic to print ONLY new messages
        std::vector<Message> new_messages;
        if (last_latest_message_id.empty()) {
          std::cout << "[Agent] Connected. Watching..." << std::endl;
        } else {
          for (const auto &msg : messages) {
            if (msg.id == last_latest_message_id)
              break;
            new_messages.push_back(msg);
          }

          if (!new_messages.empty()) {
            std::cout << "\n[New Activity]" << std::endl;
            for (auto it = new_messages.rbegin(); it != new_messages.rend();
                 ++it) {
              std::cout << " > [" << it->author_username << "]: " << it->content
                        << std::endl;
            }
          }
        }

        // Update state
        last_latest_message_id = newest_id;

        // 2. Decide
        if (messages[0].author_username == bot_username) {
          // We just spoke. Pass.
        } else {
          // Construct observation for Brain using MEMORY (Context)
          // We fetch last 50 messages to give the Brain "Continuous
          // Conversation"
          std::string context = memory.get_context_json(50);

          std::cout << "[Brain] Thinking (Context: 50 msgs)..." << std::endl;
          Decision d = brain.decide_action(context, bot_username);

          if (d.action == "post" && !d.content.empty()) {
            std::cout << "[Brain] ACTION: " << d.content << std::endl;

            // MATH: Calculate typing delay
            const double CPS = 6.0;
            double required_seconds = d.content.length() / CPS;
            int delay_ms = static_cast<int>(required_seconds * 1000);
            delay_ms += 1000;

            std::cout << "[Agent] Simulated typing for " << delay_ms << "ms..."
                      << std::endl;
            body.send_typing(target_channel_id);

            std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));

            if (body.post_message(target_channel_id, d.content)) {
              // Posted
            }
          } else {
            std::cout << "[Brain] Ignored." << std::endl;
          }
        }
      }
    } else {
      std::cout << "[Agent] Failed to fetch messages." << std::endl;
    }

    // Sleep 10 seconds
    std::this_thread::sleep_for(std::chrono::seconds(10));
  }
}
