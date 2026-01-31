## 2024-10-24 - Secure Input in Windows Console Apps

**Vulnerability:** Hardcoded credentials found in `coding/c/Windows_Security/imp/imp.cpp`, posing a risk of credential theft if the source is shared or the binary is analyzed.

**Learning:**
- Windows C++ console applications should use `wmain` and wide-character functions (like `fgetws`) to correctly handle Unicode input.
- Secure password input requires explicitly disabling console echo using `SetConsoleMode` with `~ENABLE_ECHO_INPUT` on `STD_INPUT_HANDLE`.
- `SecureZeroMemory` is a macro and should be called without the global scope operator `::` to avoid syntax errors.

**Prevention:**
- Adopt a standard `GetPassword` helper function for all Windows console tools requiring authentication.
- Enforce `wmain` usage for new C++ console applications in this repository.
