# Sentinel Journal

## 2026-02-06 - Secure Password Handling in Windows Console
**Vulnerability:** Passwords entered in `runas` were echoed to the console and remained in memory after use, allowing shoulder surfing and memory scraping attacks.
**Learning:** `_getws_s` (and standard input reading) typically echoes characters. Sensitive data stored in stack buffers persists until overwritten.
**Prevention:** Disable console echo using `SetConsoleMode` before reading secrets. Explicitly zero out memory buffers containing secrets using `SecureZeroMemory` immediately after use.
