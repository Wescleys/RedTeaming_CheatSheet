## 2026-02-04 - Secure Password Handling in Windows Console Apps
**Vulnerability:** `runas.cpp` read a password from standard input with console echo enabled, exposing it to shoulder surfing. It also failed to clear the password from memory after use, leaving it vulnerable to memory scraping.
**Learning:** Standard input functions do not disable echo by default. Credentials must be treated differently from standard text.
**Prevention:** Always disable console echo using `SetConsoleMode` (~ENABLE_ECHO_INPUT) before reading sensitive input. Always use `SecureZeroMemory` to clear buffers containing secrets immediately after use.
