# Sentinel Journal

This journal documents CRITICAL security learnings, vulnerability patterns, and architectural gaps discovered during security reviews.

## 2024-10-14 - Insecure Password Input in Windows Console Tools
**Vulnerability:** The `runas` utility echoed passwords to the console and left the plaintext password in memory after use.
**Learning:** Standard C/C++ input functions (like `_getws_s`) do not disable echo by default. Credentials remain in stack memory unless explicitly cleared.
**Prevention:**
1. Disable console echo using `SetConsoleMode` with `~ENABLE_ECHO_INPUT` before reading sensitive input.
2. Always use `SecureZeroMemory` to wipe buffers containing sensitive data immediately after use.
