## 2025-02-18 - Secure Console Input
**Vulnerability:** Passwords entered in CLI tools were echoed to the console, exposing them to shoulder surfing or screen recording.
**Learning:** Windows `_getws_s` or standard input functions echo characters by default. `SetConsoleMode` with `ENABLE_ECHO_INPUT` disabled is required for secure input.
**Prevention:** Always disable console echo before reading sensitive data and clear the buffer immediately after use using `SecureZeroMemory`.
