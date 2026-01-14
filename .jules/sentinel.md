## 2024-05-21 - Hardcoded Credentials in Source Code
**Vulnerability:** Hardcoded credentials (username "test" and password "Welcome123!") were found in `coding/c/Windows_Security/imp/imp.cpp`.
**Learning:** Sample code or test files often contain hardcoded secrets for convenience, but these can be accidentally committed or used as templates for production code, leading to credential leaks.
**Prevention:** Always use input arguments, environment variables, or secure prompts for credentials, even in proof-of-concept code. Use placeholders if necessary.
