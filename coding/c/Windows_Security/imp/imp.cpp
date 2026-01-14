#include <Windows.h>
#include <stdio.h>

int wmain(int argc, wchar_t* argv[])
{
    printf("Thread ID: %u\n", ::GetCurrentThreadId());

    if (argc < 3) {
        wprintf(L"Usage: imp <username> <domain>\n");
        return 0;
    }

    PCWSTR username = argv[1];
    PCWSTR domain = argv[2];
    WCHAR password[64];

    wprintf(L"Password: ");
    if (!_getws_s(password)) {
        wprintf(L"\nError reading password.\n");
        return 1;
    }
    wprintf(L"\n");

    HANDLE hToken;
    // Note: LOGON32_LOGON_BATCH requires the user to have "Log on as a batch job" privilege.
    if (!::LogonUser(username, domain, password, LOGON32_LOGON_BATCH, LOGON32_PROVIDER_DEFAULT, &hToken)) {
        printf("Error logging on (%u)\n", ::GetLastError());
        RtlSecureZeroMemory(password, sizeof(password));
        return 1;
    }

    // Clear password from memory immediately after use
    RtlSecureZeroMemory(password, sizeof(password));

    if (::ImpersonateLoggedOnUser(hToken)) {
        printf("Impersonation successful.\n");
        // do work as user

        ::RevertToSelf();
    }
    else {
        printf("Impersonation failed (%u)\n", ::GetLastError());
    }
    ::CloseHandle(hToken);
    return 0;
}
