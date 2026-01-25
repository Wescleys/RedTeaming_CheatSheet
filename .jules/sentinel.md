## 2026-01-25 - Secure Password Input in Windows Consoles

**Vulnerability:** Standard input functions like `_getws_s` echo characters to the console as they are typed. This exposes passwords and sensitive credentials to anyone viewing the screen or screen recordings (shoulder surfing). Additionally, leaving the password in memory after use allows it to be recovered from a memory dump.

**Learning:**
1. To securely read a password in a Windows Console application, one must explicitly disable `ENABLE_ECHO_INPUT` using `SetConsoleMode` on the `STD_INPUT_HANDLE` before reading, and restore it afterwards.
2. `SecureZeroMemory` is the preferred way to clear sensitive data from memory on Windows.
3. In C++ projects, avoid using the global scope operator `::` with `SecureZeroMemory` (e.g., `::SecureZeroMemory`) because it is often implemented as a macro, and this syntax can cause compilation errors.

**Prevention:**
Always implement a helper function or block that:
1. Gets the current console mode.
2. Disables `ENABLE_ECHO_INPUT`.
3. Reads the input.
4. Restores the console mode.
5. Prints a newline (since the user's Enter key isn't echoed).
6. Calls `SecureZeroMemory` on the buffer immediately after the sensitive data is used.
