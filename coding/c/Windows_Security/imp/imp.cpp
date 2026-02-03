#include <Windows.h>
#include <stdio.h>

void GetPassword(wchar_t* buffer, DWORD bufferSize) {
    HANDLE hStdin = ::GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;
    ::GetConsoleMode(hStdin, &mode);
    ::SetConsoleMode(hStdin, mode & (~ENABLE_ECHO_INPUT));

    fgetws(buffer, bufferSize, stdin);

    size_t len = wcslen(buffer);
    while (len > 0 && (buffer[len - 1] == L'\n' || buffer[len - 1] == L'\r')) {
        buffer[len - 1] = L'\0';
        len--;
    }

    ::SetConsoleMode(hStdin, mode);
    printf("\n");
}

int wmain(int argc, wchar_t* argv[])
{
    if (argc < 2) {
        printf("Usage: imp.exe <username> [domain]\n");
        return 1;
    }

    wchar_t* username = argv[1];
    wchar_t* domain = (argc > 2) ? argv[2] : L".";
    wchar_t password[256];

    printf("Password: ");
    GetPassword(password, 256);

    printf("Thread ID: %u\n", ::GetCurrentThreadId());

    HANDLE hToken;
    if (!::LogonUser(username, domain, password, LOGON32_LOGON_BATCH, LOGON32_PROVIDER_DEFAULT, &hToken)) {
        printf("Error (%u)\n", ::GetLastError());
        SecureZeroMemory(password, sizeof(password));
        return 1;
    }

    SecureZeroMemory(password, sizeof(password));

    if (::ImpersonateLoggedOnUser(hToken)) {
        // do work as user
        printf("Impersonation successful.\n");

        ::RevertToSelf();
    }
    ::CloseHandle(hToken);
    return 0;
}
