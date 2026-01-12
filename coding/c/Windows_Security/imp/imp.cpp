#include <Windows.h>
#include <stdio.h>

int wmain(int argc, wchar_t* argv[])
{
    if (argc < 2) {
        printf("Usage: imp <username> [domain]\n");
        return 0;
    }

    PCWSTR username = argv[1];
    PCWSTR domain = argc > 2 ? argv[2] : L".";

    printf("Password: ");
    WCHAR password[64];
    if (_getws_s(password) != 0) {
        printf("Error reading password\n");
        return 1;
    }

    printf("Thread ID: %u\n", ::GetCurrentThreadId());

    HANDLE hToken;
    if (!::LogonUser(username, domain, password, LOGON32_LOGON_BATCH, LOGON32_PROVIDER_DEFAULT, &hToken)) {
        printf("Error (%u)\n", ::GetLastError());
        SecureZeroMemory(password, sizeof(password));
        return 1;
    }

    SecureZeroMemory(password, sizeof(password));

    if (::ImpersonateLoggedOnUser(hToken)) {
        printf("Impersonation successful!\n");

        ::RevertToSelf();
    }
    ::CloseHandle(hToken);
    return 0;
}
