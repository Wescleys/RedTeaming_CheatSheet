## 2024-10-26 - Insecure Credential Handling in Windows Samples
**Vulnerability:** Identified hardcoded credentials in `imp.cpp` and a failure to explicitly clear sensitive memory (password buffers) in `runas.cpp` after use.
**Learning:** Security samples meant to demonstrate API usage often neglect memory hygiene (like `SecureZeroMemory`) and proper secret management, potentially teaching developers insecure patterns.
**Prevention:** All C/C++ samples handling sensitive data must demonstrate the use of `SecureZeroMemory` (or `RtlSecureZeroMemory`) to wipe buffers immediately after use. Hardcoded credentials should be replaced with input prompting or environment variables.
