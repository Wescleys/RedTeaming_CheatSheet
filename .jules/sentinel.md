# Sentinel Journal

## 2026-01-26 - Hardcoded Credentials in Windows C++ Tools

**Vulnerability:** Found hardcoded credentials (`Welcome123!`) in `coding/c/Windows_Security/imp/imp.cpp`, which allows anyone with access to the source code to compromise the target account.

**Learning:** Hardcoded credentials often appear in "quick and dirty" proof-of-concept tools or internal utilities, but these often leak into production or wider distribution. In Windows console applications, standard `cin` or `scanf` leaves the password visible on screen.

**Prevention:** Always use dynamic input for credentials. For Windows C++ console apps, use `SetConsoleMode` to disable `ENABLE_ECHO_INPUT` before reading passwords. Explicitly clear memory containing sensitive data using `SecureZeroMemory` immediately after use.
