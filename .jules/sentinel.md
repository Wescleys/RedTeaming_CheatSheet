## 2026-01-19 - Insecure Input Handling in Windows Tools
**Vulnerability:** The `runas` tool echoed the password to the console and left the plaintext password in memory after use.
**Learning:** Utility tools often prioritize functionality over security, missing basic protections like disabling echo for secrets and clearing memory (SecureZeroMemory).
**Prevention:** Always disable console echo for password input (`SetConsoleMode`) and strictly scrub sensitive buffers immediately after use.
