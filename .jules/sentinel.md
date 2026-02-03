## 2024-10-25 - Hardcoded Credentials in Windows C++ Samples
**Vulnerability:** A hardcoded password was found in `coding/c/Windows_Security/imp/imp.cpp`, allowing anyone with access to the source code to see valid credentials.
**Learning:** Sample code often prioritizes simplicity over security, leading to copy-paste vulnerabilities. Windows console applications require specific API calls (`SetConsoleMode`) to handle password input securely.
**Prevention:** Always use dynamic input for credentials, even in samples. Use `wmain` for Unicode support and `SecureZeroMemory` to clear sensitive buffers.
