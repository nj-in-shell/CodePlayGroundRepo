#!/bin/bash
# Quick identity checker for dual-account setup

echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
echo "📋 Current Git Identity & Configuration"
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
echo ""

# Current directory
echo "📁 Repository: $(basename $(pwd))"
echo "   Path: $(pwd)"
echo ""

# Local (this repo) identity
echo "👤 LOCAL Identity (this repo):"
LOCAL_NAME=$(git config --local user.name 2>/dev/null)
LOCAL_EMAIL=$(git config --local user.email 2>/dev/null)

if [ -z "$LOCAL_NAME" ]; then
    echo "   Name:  (not set - using global)"
else
    echo "   Name:  $LOCAL_NAME"
fi

if [ -z "$LOCAL_EMAIL" ]; then
    echo "   Email: (not set - using global)"
else
    echo "   Email: $LOCAL_EMAIL"
    
    # Check if personal or company
    if [[ "$LOCAL_EMAIL" == *"@shell.com"* ]]; then
        echo "   ⚠️  WARNING: Using COMPANY email!"
    else
        echo "   ✅ Using PERSONAL email"
    fi
fi

echo ""

# Global (default) identity
echo "🌐 GLOBAL Identity (company default):"
echo "   Name:  $(git config --global user.name)"
echo "   Email: $(git config --global user.email)"
echo ""

# Remote URL
echo "🔗 Remote Repository:"
REMOTE_URL=$(git remote get-url origin 2>/dev/null)
if [ -z "$REMOTE_URL" ]; then
    echo "   (No remote configured)"
else
    echo "   $REMOTE_URL"
    
    # Check if company or personal
    if [[ "$REMOTE_URL" == *"sede-test"* ]] || [[ "$REMOTE_URL" == *"shell"* ]]; then
        echo "   📌 Company GitHub"
    else
        echo "   📌 Personal GitHub"
    fi
fi

echo ""
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
