# discord-autonomous-bot

Lightweight C++20 autonomous Discord chat agent that polls a target channel via Discord's REST API, persists local channel history, and uses Groq (`llama-3.1-8b-instant`) to decide whether and how to reply.

## Architecture

Built with CMake and vcpkg (`cpr` for HTTP, `nlohmann/json` for JSON):

- **Entry & Config (`src/main.cpp`)**: Loads `DISCORD_TOKEN`, `GROQ_API_KEY`, and `TARGET_CHANNEL_ID` from `.env` or environment variables and starts `AgentLoop`.
- **Discord REST Client (`src/agent_body.hpp`, `src/agent_body.cpp`)**: `DiscordClient` wraps Discord API v9 endpoints to fetch recent channel messages (`GET /channels/{id}/messages`), identify the active account (`GET /users/@me`), trigger typing status (`POST /channels/{id}/typing`), and post replies (`POST /channels/{id}/messages`).
- **LLM Decision Engine (`src/agent_brain.hpp`, `src/agent_brain.cpp`)**: `GroqClient` sends recent conversation context to Groq's OpenAI-compatible Chat Completions endpoint (`llama-3.1-8b-instant`) with JSON-object output mode, returning `{"action": "post" | "ignore", "content": "..."}`.
- **Local Memory (`src/agent_memory.hpp`, `src/agent_memory.cpp`)**: `AgentMemory` stores deduplicated, snowflake-ID-sorted messages per channel in `chathist/<channel_id>.json` and serializes the latest 50 messages as JSON context for the LLM.
- **Main Loop (`src/agent_loop.hpp`, `src/agent_loop.cpp`)**: `AgentLoop` runs a 10-second observe-decide-act cycle, suppresses self-replies when the latest message is from the bot's own username, and simulates a typing delay (`~6 chars/sec + 1s`) before posting.
- **Scripts (`build.ps1`, `run.ps1`)**: Windows PowerShell helpers for Ninja/MinGW+vcpkg builds and launching with `.env` loaded.

## Current Status

### What Works

- Loading credentials and target channel configuration from `.env` or environment variables (see `.env.example`).
- Polling a Discord channel over REST, identifying the current username via `/users/@me`, and posting generated replies.
- Persistent per-channel chat history in `chathist/<channel_id>.json` with deduplication and chronological snowflake-ID sorting.
- Groq structured-JSON decisions (`post` vs. `ignore`) with self-reply suppression and length-scaled typing delays.

### What Is Broken / Limitations

- **Broken typing indicator (`src/agent_body.cpp`)**: `DiscordClient::send_typing` sends the header `"AuSthorization"` (typo) instead of `"Authorization"`, so typing indicators silently fail.
- **`run.ps1` executable path mismatch**: `run.ps1` invokes `.\build\Debug\AutonomousDiscord.exe` (MSVC multi-config layout), while `build.ps1` builds with single-config Ninja (`.\build\AutonomousDiscord.exe`).
- **REST polling & raw token header**: Polls every 10 seconds instead of using the Discord Gateway WebSocket, has no HTTP `429` rate-limit / `Retry-After` handling, and passes `DISCORD_TOKEN` raw in `Authorization` (no `Bot ` prefix—note that automating user accounts violates Discord's Terms of Service).
- **Hardcoded prompt, model, and debug logging**: `llama-3.1-8b-instant` and a placeholder system prompt are hardcoded in C++, and raw Groq JSON responses are printed to stdout.
- **No graceful shutdown or history cap**: Runs in an infinite `while (true)` loop and reloads/rewrites the entire `chathist/<channel_id>.json` file on every poll without pruning.

## Setup & Build

1. Copy `.env.example` to `.env` and fill in your credentials and channel ID.
2. Configure `VCPKG_ROOT` and build with CMake + vcpkg (or on Windows with MinGW/Ninja):

```powershell
.\build.ps1
```
