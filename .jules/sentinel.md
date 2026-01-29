## 2026-01-29 - Secure Password Input in Windows Console Tools
**Vulnerability:** The `runas` tool echoed the password to the console as the user typed it, allowing shoulder surfing.
**Learning:** `_getws_s` and similar standard input functions do not disable echo by default. Windows console apps dealing with credentials must explicitly manage console modes.
**Prevention:** Use `GetConsoleMode` and `SetConsoleMode` to disable `ENABLE_ECHO_INPUT` before reading sensitive input, and restore it afterwards. Also, always clear sensitive buffers with `SecureZeroMemory`.
