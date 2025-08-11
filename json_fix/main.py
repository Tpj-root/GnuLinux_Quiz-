#!/usr/bin/env python3
import sys
import json
import demjson3

if len(sys.argv) != 2:
    print(f"Usage: {sys.argv[0]} file.json")
    sys.exit(1)

fname = sys.argv[1]

# Read file
try:
    data = open(fname, encoding="utf-8").read()
except FileNotFoundError:
    print(f"❌ File not found: {fname}")
    sys.exit(1)

# First, try normal JSON parsing
try:
    json.loads(data)
    print(f"✅ JSON is valid: {fname}")
    sys.exit(0)
except json.JSONDecodeError as e:
    print(f"❌ JSON is invalid: {fname}")
    print(f"   Error: {e.msg} (line {e.lineno}, column {e.colno})")

# Try to fix JSON using demjson3
try:
    print("🔧 Attempting auto-fix...")
    fixed_obj = demjson3.decode(data)
    with open(fname, "w", encoding="utf-8") as f:
        json.dump(fixed_obj, f, indent=4, ensure_ascii=False)
    print(f"✅ Fixed and saved: {fname}")
except Exception as e:
    print(f"❌ Auto-fix failed: {e}")
