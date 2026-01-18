#include <Windows.h>
#include <stdio.h>
#include <wchar.h>

int wmain(int argc, wchar_t* argv[])
{
    if (argc < 2) {
        printf("Usage: imp <[domain\\]username>\n");
        return 0;
    }

    printf("Thread ID: %u\n", ::GetCurrentThreadId());

    PCWSTR domain = L".";
    PCWSTR username = argv[1];
    wchar_t* backslash = wcschr(argv[1], L'\\');
    if (backslash) {
        domain = argv[1];
        *backslash = L'\0';
        username = backslash + 1;
    }

    printf("Password: ");
    WCHAR password[64];
    // Note: _getws_s echoes the password to the console.
    // In a production tool, use SetConsoleMode to disable echo.
    if (_getws_s(password) == NULL) {
        printf("Error reading password\n");
        return 1;
    }

    HANDLE hToken;
    if (!::LogonUser(username, domain, password, LOGON32_LOGON_BATCH, LOGON32_PROVIDER_DEFAULT, &hToken)) {
        printf("Error (%u)\n", ::GetLastError());
        SecureZeroMemory(password, sizeof(password));
        return 1;
    }

    SecureZeroMemory(password, sizeof(password));

    if (::ImpersonateLoggedOnUser(hToken)) {
        printf("Impersonation successful as %ls\\%ls\n", domain, username);
        // do work as test

        ::RevertToSelf();
    }
    ::CloseHandle(hToken);
    return 0;
}
