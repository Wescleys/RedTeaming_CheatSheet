## 2024-10-12 - Hardcoded Credentials in Impersonation Sample
**Vulnerability:** Found hardcoded password "Welcome123!" in `coding/c/Windows_Security/imp/imp.cpp`.
**Learning:** Sample code often sacrifices security for simplicity, but hardcoded credentials in samples can be copied into production or scanned by automated tools triggering alerts.
**Prevention:** Always use dynamic input (arguments, prompts, or env vars) for credentials, even in sample code. Use `SecureZeroMemory` to clear sensitive data from memory.
