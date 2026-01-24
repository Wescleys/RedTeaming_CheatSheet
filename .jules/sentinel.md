## 2025-01-24 - Secure Password Handling in Windows Console
**Vulnerability:** Passwords entered in the console were echoed back to the screen (shoulder surfing) and remained in stack memory after use (memory dump risk).
**Learning:** Standard input functions like `_getws_s` do not disable echo. Local variables on the stack persist until the function returns or the stack is overwritten.
**Prevention:** Use `SetConsoleMode` to disable `ENABLE_ECHO_INPUT` before reading secrets. Use `SecureZeroMemory` to wipe buffers immediately after the secret is no longer needed. Avoid `::SecureZeroMemory` in C++ as it might be a macro.
