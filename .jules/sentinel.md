## 2026-01-28 - Secure Console Password Input
**Vulnerability:** Insecure Password Handling (Plaintext Echo & Memory Residence) in `runas` tool.
**Learning:** Standard C input functions (`_getws_s`) echo characters to the console by default, exposing passwords to shoulder surfers or screen recording. Additionally, stack-allocated buffers containing secrets persist in memory until overwritten, posing a risk during memory dumps.
**Prevention:** Always disable `ENABLE_ECHO_INPUT` in console mode before reading secrets and explicitly clear memory using `SecureZeroMemory` (or `RtlSecureZeroMemory`) immediately after use.
