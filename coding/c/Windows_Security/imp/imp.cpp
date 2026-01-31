#include <Windows.h>
#include <stdio.h>
#include <wchar.h>

void GetPassword(wchar_t* buffer, DWORD size) {
    HANDLE hStdin = ::GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;
    ::GetConsoleMode(hStdin, &mode);
    ::SetConsoleMode(hStdin, mode & (~ENABLE_ECHO_INPUT));

    fgetws(buffer, size, stdin);

    ::SetConsoleMode(hStdin, mode);

    // Remove newline
    size_t len = wcslen(buffer);
    while (len > 0 && (buffer[len - 1] == L'\n' || buffer[len - 1] == L'\r')) {
        buffer[len - 1] = L'\0';
        len--;
    }
}

int wmain(int argc, wchar_t* argv[])
{
    wprintf(L"Thread ID: %u\n", ::GetCurrentThreadId());

    wchar_t username[256];
    wchar_t domain[256];
    wchar_t password[256];

    wprintf(L"Username: ");
    if (fgetws(username, 256, stdin)) {
        size_t len = wcslen(username);
        while (len > 0 && (username[len - 1] == L'\n' || username[len - 1] == L'\r')) {
            username[len - 1] = L'\0';
            len--;
        }
    } else {
        return 1;
    }

    wprintf(L"Domain (or .): ");
    if (fgetws(domain, 256, stdin)) {
        size_t len = wcslen(domain);
        while (len > 0 && (domain[len - 1] == L'\n' || domain[len - 1] == L'\r')) {
            domain[len - 1] = L'\0';
            len--;
        }
    } else {
        return 1;
    }

    wprintf(L"Password: ");
    GetPassword(password, 256);
    wprintf(L"\n");

    HANDLE hToken;
    if (!::LogonUser(username, domain, password, LOGON32_LOGON_BATCH, LOGON32_PROVIDER_DEFAULT, &hToken)) {
        wprintf(L"Error (%u)\n", ::GetLastError());
        SecureZeroMemory(password, sizeof(password));
        return 1;
    }

    // Clear password immediately after use
    SecureZeroMemory(password, sizeof(password));

    if (::ImpersonateLoggedOnUser(hToken)) {
        // do work as test
        wprintf(L"Impersonation successful.\n");

        ::RevertToSelf();
    }
    ::CloseHandle(hToken);
    return 0;
}
