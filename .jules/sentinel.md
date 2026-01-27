## 2026-01-27 - Secure Password Input

**Vulnerability:** Passwords entered in the `runas` utility were echoed to the console, visible to anyone watching the screen or logs.
**Learning:** Standard C++ input functions (`_getws_s`) do not automatically handle password masking. Windows Console API (`SetConsoleMode`) is needed to disable `ENABLE_ECHO_INPUT`.
**Prevention:** Wrappers around input functions should default to non-echoing for sensitive fields, and memory must be explicitly cleared using `SecureZeroMemory`.
