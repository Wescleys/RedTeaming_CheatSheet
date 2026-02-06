#include <Windows.h>
#include <stdio.h>

int wmain(int argc, wchar_t* argv[])
{
    if (argc < 3) {
        printf("Usage: runas <[domain\\]username <\"commandline\">\n");
            return 0;
    }

    printf("Password: ");

    // Disable console echo
    HANDLE hStdInput = ::GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;
    ::GetConsoleMode(hStdInput, &mode);
    ::SetConsoleMode(hStdInput, mode & (~ENABLE_ECHO_INPUT));

    WCHAR password[64];
    _getws_s(password);

    // Restore console mode and print newline
    ::SetConsoleMode(hStdInput, mode);
    printf("\n");

    PCWSTR domain = L".";
    PCWSTR username = argv[1];
    auto backslash = wcschr(argv[1], L'\\');
    if (backslash) {
        domain = argv[1];
        *backslash = L'\0';
        username = backslash + 1;
    }

    STARTUPINFO si = { sizeof(si) };
    PROCESS_INFORMATION pi;

    BOOL bResult = ::CreateProcessWithLogonW(username, domain, password,
        LOGON_WITH_PROFILE, nullptr, argv[2], 0, nullptr, nullptr,
        &si, &pi);

    // Securely clear the password from memory
    SecureZeroMemory(password, sizeof(password));

    if (!bResult) {
            printf("Error launching process (%u)\n", ::GetLastError());
            return 1;
    }

    printf("Launched process %u\n", pi.dwProcessId);

    ::CloseHandle(pi.hProcess);
    ::CloseHandle(pi.hThread);
    return 0;
}
