#include <Windows.h>
#include <stdio.h>

int wmain(int argc, wchar_t* argv[])
{
    if (argc < 2) {
        printf("Usage: imp <username>\n");
        return 0;
    }

    printf("Thread ID: %u\n", ::GetCurrentThreadId());

    WCHAR password[64];
    printf("Password: ");
    _getws_s(password);

    HANDLE hToken;
    // Log on with provided username and password. Default domain is local (".")
    if (!::LogonUser(argv[1], L".", password, LOGON32_LOGON_BATCH, LOGON32_PROVIDER_DEFAULT, &hToken)) {
        printf("Error (%u)\n", ::GetLastError());
        ::SecureZeroMemory(password, sizeof(password));
        return 1;
    }

    // Clear password from memory immediately after use
    ::SecureZeroMemory(password, sizeof(password));

    if (::ImpersonateLoggedOnUser(hToken)) {
        printf("Impersonated %ws\n", argv[1]);
        // do work as user

        ::RevertToSelf();
    }
    ::CloseHandle(hToken);
    return 0;
}
