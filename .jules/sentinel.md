## 2024-10-12 - Hardcoded Credentials in Security Samples
**Vulnerability:** Found hardcoded credentials (username/password) in `imp.cpp`.
**Learning:** Security sample code often prioritizes functionality over security best practices, leading to dangerous copy-paste risks.
**Prevention:** Always scan sample code for secrets before use; prefer prompting or environment variables even in demos.
