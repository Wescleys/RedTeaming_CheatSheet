## 2026-02-01 - Secure Console Input in Windows Tools
**Vulnerability:** Custom administrative tools often read passwords using standard input functions that echo characters to the console, exposing credentials. Sensitive buffers are also frequently left in memory.
**Learning:** Security tools are high-value targets and must adhere to strict OPSEC principles, including self-security.
**Prevention:** Disable `ENABLE_ECHO_INPUT` via `SetConsoleMode` before reading sensitive input. Clear memory buffers with `SecureZeroMemory` immediately after use.
