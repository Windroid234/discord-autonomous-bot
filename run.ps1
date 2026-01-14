$env:DISCORD_TOKEN = "YOUR_TOKEN_HERE"
$env:GROQ_API_KEY = "YOUR_KEY_HERE"
$env:TARGET_CHANNEL_ID = "YOUR_CHANNEL_ID_HERE"

# Load from .env if it exists
if (Test-Path ".env") {
    Get-Content ".env" | ForEach-Object {
        if ($_ -match "^\s*([^#=]+)\s*=\s*(.*)$") {
            [Environment]::SetEnvironmentVariable($matches[1], $matches[2])
        }
    }
}

& ".\build\Debug\AutonomousDiscord.exe"
