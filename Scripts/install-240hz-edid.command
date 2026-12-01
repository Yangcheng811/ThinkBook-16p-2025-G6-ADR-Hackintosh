#!/bin/bash
# One-click installer for ThinkBook 16p 2025 G6 ADR internal eDP 240Hz + ProMotion EDID override
# CSOT MNG007DA6-2 (DisplayVendorID-e77 / DisplayProductID-1659)
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
SRC="$SCRIPT_DIR/DisplayVendorID-e77/DisplayProductID-1659"
DEST_DIR="/Library/Displays/Contents/Resources/Overrides/DisplayVendorID-e77"
DEST="$DEST_DIR/DisplayProductID-1659"

echo "============================================================"
echo " ThinkBook 16p 2025 G6 ADR — 240Hz + ProMotion EDID Override"
echo " 内置屏幕 240Hz + ProMotion EDID Override 一键安装工具"
echo "============================================================"
echo ""

if [ "${1:-}" = "--uninstall" ]; then
    echo "[*] Removing / 正在卸载: $DEST"
    sudo rm -f "$DEST"
    echo "[+] Removed. Please reboot macOS. / 已卸载，请重启 macOS 生效。"
    exit 0
fi

if [ ! -f "$SRC" ]; then
    echo "[!] Error: source file not found / 未找到源文件:"
    echo "    $SRC"
    exit 1
fi

echo "[*] Installing / 正在安装到:"
echo "    $DEST"
echo ""
echo "Please enter your macOS login password if prompted / 如提示请输入 macOS 登录密码："

sudo mkdir -p "$DEST_DIR"
sudo cp -f "$SRC" "$DEST"
sudo chown root:wheel "$DEST"
sudo chmod 644 "$DEST"

echo ""
echo "[+] Installed successfully! / 安装成功！"
echo "    Target / 目标文件: $DEST"
echo ""
echo ">>> Please REBOOT macOS, then open:"
echo "    System Settings -> Displays -> Refresh Rate (60 / 120 / 165 / 240 Hz / ProMotion)"
echo ">>> 请重启 macOS，随后在「系统设置 → 显示器 → 刷新率」中选择 60 / 120 / 165 / 240 Hz 或 ProMotion。"
echo ""
echo "(To uninstall later, run: sh \"$0\" --uninstall)"
echo "（如需卸载，可在终端运行：sh \"$0\" --uninstall）"
