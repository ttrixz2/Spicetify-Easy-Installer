#include <windows.h>
#include <stdio.h>
#define RESET   "\x1b[0m"
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define MAGENTA "\x1b[35m"
#define CYAN    "\x1b[36m"
#define BOLD    "\x1b[1m"
int cinit() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;

    if (!GetConsoleMode(hOut, &dwMode))
        return 1;

    if (!SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING))
        return 1;

    return 0;
}
int h() {
    printf(BOLD MAGENTA "================================\n" RESET);
    printf(BOLD CYAN "       SPICETIFY EASY INSTALLER\n" RESET);
    printf(BOLD YELLOW "                v1.0\n" RESET);
    printf(MAGENTA "================================\n\n" RESET);

    printf(BLUE "[INFO] " RESET "Made by ttrixz2 on Discord\n\n");

    return 0;
}
int e(const char* message) {
    printf(RED "[ERROR] " RESET "%s\n", message);
    return 1;
}
int s() {
    printf("\n" GREEN "[SUCCESS] " RESET
           "Spicetify installed successfully!\n");

    return 0;
}
int install() {

    printf(GREEN "[+] " RESET "Installing Spicetify...\n\n");

    wchar_t cmd[] =
        L"\"C:\\Windows\\System32\\WindowsPowerShell\\v1.0\\powershell.exe\" "
        L"-NoProfile -ExecutionPolicy Bypass -Command "
        L"\"iwr -useb https://raw.githubusercontent.com/spicetify/cli/main/install.ps1 | iex\"";

    STARTUPINFOW si = { 0 };
    PROCESS_INFORMATION pi = { 0 };

    si.cb = sizeof(si);

    if (!CreateProcessW(
        NULL, cmd, NULL, NULL, FALSE,
        0, NULL, NULL, &si, &pi
    )) {
        printf(YELLOW "[DEBUG] " RESET
               "Windows error: %lu\n", GetLastError());

        return e("Failed to launch PowerShell.");
    }

    WaitForSingleObject(pi.hProcess, INFINITE);

    DWORD exitCode = 1;
    GetExitCodeProcess(pi.hProcess, &exitCode);

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    if (exitCode != 0)
        return e("Spicetify installation failed.");

    return 0;
}
int main() {

    cinit();

    h();

    if (install() != 0)
        return 1;

    s();

    printf("\nPress Enter to exit...");
    getchar();

    return 0;
}
