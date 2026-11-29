#!/usr/bin/env bash
set -euo pipefail

# ==============================================================================
# Build & Deploy Full iOS — Galsen-Life V2 (Unreal Engine 5.5 sur MacBook Pro M4)
# ==============================================================================

UE_ROOT="${UE_ROOT:-/Users/Shared/Epic Games/UE_5.5}"
PROJ_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
UPROJECT="$PROJ_DIR/GalsenLifeV2.uproject"
export DOTNET_ROOT="/opt/homebrew/opt/dotnet@8/libexec"
export PATH="/opt/homebrew/opt/dotnet@8/bin:$PATH"

if [ ! -d "$UE_ROOT" ]; then
    echo "❌ Unreal Engine 5.5 introuvable dans : $UE_ROOT"
    echo "👉 Installe UE 5.5 (iOS uniquement) dans Epic Games Launcher puis relance ce script."
    exit 1
fi

echo "🔧 1/3 Génération du projet Xcode UE 5.5..."
"$UE_ROOT/Engine/Build/BatchFiles/Mac/GenerateProjectFiles.sh" -project="$UPROJECT" -game

echo "🏗️ 2/3 Compilation C++ Editor (Apple Silicon M4 arm64)..."
"$UE_ROOT/Engine/Build/BatchFiles/Mac/Build.sh" GalsenLifeV2Editor Mac Development -Project="$UPROJECT" -WaitMutex

echo "📱 3/3 Compilation & Packaging iOS (Metal Mobile)..."
"$UE_ROOT/Engine/Build/BatchFiles/RunUAT.sh" BuildCookRun \
    -project="$UPROJECT" \
    -noP4 -platform=IOS -clientconfig=Development -cook -allmaps -build -stage -pak -archive \
    -archivedirectory="$PROJ_DIR/Build/IOS"

echo "✅ Build Full iOS UE 5.5 terminé dans $PROJ_DIR/Build/IOS"
