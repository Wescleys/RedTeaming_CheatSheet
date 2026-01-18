## Sentinel's Journal

This journal documents critical security learnings, vulnerability patterns, and architectural gaps found in the codebase.

## 2023-10-27 - Hardcoded Credentials in Example Code
**Vulnerability:** Found hardcoded username and password (`test`, `Welcome123!`) in `coding/c/Windows_Security/imp/imp.cpp`.
**Learning:** Even example or utility code can contain dangerous secrets that might be copy-pasted into production environments.
**Prevention:** Always use dynamic input (arguments, environment variables, prompts) for sensitive data, even in demos.
