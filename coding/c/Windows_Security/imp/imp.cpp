#include <Windows.h>
#include <stdio.h>
#include <wchar.h>

// Helper to read password securely
bool GetPasswordSecure(wchar_t* buffer, DWORD bufferSize) {
    HANDLE hStdin = ::GetStdHandle(STD_INPUT_HANDLE);
    if (hStdin == INVALID_HANDLE_VALUE) return false;

    DWORD mode;
    if (!::GetConsoleMode(hStdin, &mode)) return false;

    // Disable echo
    if (!::SetConsoleMode(hStdin, mode & ~ENABLE_ECHO_INPUT)) return false;

    // Read input
    bool success = (fgetws(buffer, bufferSize, stdin) != NULL);

    // Restore mode
    ::SetConsoleMode(hStdin, mode);

    // Handle newline removal if present
    if (success) {
        size_t len = wcsnlen(buffer, bufferSize);
        if (len > 0 && buffer[len - 1] == L'\n') {
            buffer[len - 1] = L'\0';
        }
    }

    wprintf(L"\n"); // Print newline after input
    return success;
}

int wmain()
{
    wprintf(L"Thread ID: %u\n", ::GetCurrentThreadId());

    wchar_t username[256];
    wchar_t password[256];
    wchar_t domain[256];

    wprintf(L"Username: ");
    if (!fgetws(username, 256, stdin)) return 1;
    // Remove newline
    size_t len = wcsnlen(username, 256);
    if (len > 0 && username[len - 1] == L'\n') username[len - 1] = L'\0';

    wprintf(L"Domain ('.' for local): ");
    if (!fgetws(domain, 256, stdin)) return 1;
    // Remove newline
    len = wcsnlen(domain, 256);
    if (len > 0 && domain[len - 1] == L'\n') domain[len - 1] = L'\0';

    wprintf(L"Password: ");
    if (!GetPasswordSecure(password, 256)) {
        wprintf(L"Error reading password\n");
        return 1;
    }

    HANDLE hToken;
    if (!::LogonUserW(username, domain, password, LOGON32_LOGON_BATCH, LOGON32_PROVIDER_DEFAULT, &hToken)) {
        wprintf(L"Error (%u)\n", ::GetLastError());
        ::SecureZeroMemory(password, sizeof(password));
        return 1;
    }

    // Clear password immediately after use
    ::SecureZeroMemory(password, sizeof(password));

    if (::ImpersonateLoggedOnUser(hToken)) {
        wprintf(L"Impersonation successful\n");
        // do work as test

        ::RevertToSelf();
    } else {
         wprintf(L"Impersonation failed (%u)\n", ::GetLastError());
    }
    ::CloseHandle(hToken);
    return 0;
}
