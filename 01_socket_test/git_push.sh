#!/bin/bash
cd "$(dirname "$0")" || exit

if [ $# -eq 0 ]; then
    commit_msg="auto push: $(date "+%Y-%m-%d %H:%M:%S")"
else
    commit_msg="$*"
fi

git add .
git commit -m "$commit_msg"
git push origin main
echo "✅ 推送完成"