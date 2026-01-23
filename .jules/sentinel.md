## 2024-05-23 - Insecure Password Input in Windows Tools
**Vulnerability:** Found `_getws_s` reading a password with console echo enabled in `runas.cpp`, exposing the password to shoulder surfing.
**Learning:** Console applications do not automatically mask input. Standard input functions like `_getws_s` echo characters by default.
**Prevention:** Always use `SetConsoleMode` to disable `ENABLE_ECHO_INPUT` before reading sensitive data, and use `SecureZeroMemory` to clear buffers immediately after use.
