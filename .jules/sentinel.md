## 2024-10-12 - [Insecure Password Handling in CLI Tools]
**Vulnerability:** Found `runas.cpp` echoing passwords and leaving them in memory.
**Learning:** Custom administrative tools in this repo may lack basic security features present in system tools.
**Prevention:** Always verify `SetConsoleMode` is used to disable echo and `SecureZeroMemory` is used for cleanup in C++ console apps.
