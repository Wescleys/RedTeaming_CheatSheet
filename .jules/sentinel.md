## 2024-10-14 - Insecure Password Input in Windows Console Apps
**Vulnerability:** Passwords were echoed to the console during input and remained in memory after use in `runas.cpp`, exposing credentials to shoulder surfing and memory dumps.
**Learning:** Windows C++ console applications (`wmain`) default to echoing standard input. Standard string handling does not automatically clear sensitive data from memory.
**Prevention:** Explicitly disable `ENABLE_ECHO_INPUT` using `SetConsoleMode` before reading sensitive input, and use `SecureZeroMemory` to wipe buffers immediately after use.
