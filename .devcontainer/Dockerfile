FROM mcr.microsoft.com/devcontainers/base:ubuntu-24.04

# Systempakete für PlatformIO & OpenCode
RUN apt-get update && export DEBIAN_FRONTEND=noninteractive \
    && apt-get install -y --no-install-recommends \
       python3 python3-pip python3-venv \
       curl git ca-certificates unzip \
    && apt-get clean && rm -rf /var/lib/apt/lists/*

# PlatformIO CLI systemweit installieren
RUN pip3 install --no-cache-dir --break-system-packages platformio

# OpenCode installieren (offizielles Install-Skript nach /usr/local/bin)
RUN curl -fsSL https://opencode.ai/install | bash \
    && mv /root/.opencode/bin/opencode /usr/local/bin/opencode

# OpenCode Konfiguration für KIT KI-Toolbox (OpenAI-kompatibler Provider) vorbelegen
USER vscode
RUN mkdir -p /home/vscode/.config/opencode \
    && cat << 'EOF' > /home/vscode/.config/opencode/opencode.json
{
  "$schema": "https://opencode.ai/config.json",
  "provider": {
    "kit": {
      "npm": "@ai-sdk/openai-compatible",
      "name": "KIT KI-Toolbox",
      "options": {
        "baseURL": "https://ki-toolbox.scc.kit.edu/api/v1",
        "apiKey": "{env:OPENAI_API_KEY}"
      },
      "models": {
        "gpt-4o": { "name": "GPT-4o" },
        "claude-3-7-sonnet": { "name": "Claude 3.7 Sonnet" }
      }
    }
  }
}
EOF