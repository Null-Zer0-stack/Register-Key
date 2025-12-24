#include <windows.h>
#include <winreg.h>
#include <iostream>

void CreateRunKey(HKEY root, const char* subkey)
{
    HKEY hKey;
    LONG result = RegCreateKeyExA(
        root,
        subkey,
        0,
        NULL,
        REG_OPTION_NON_VOLATILE,
        KEY_SET_VALUE,
        NULL,
        &hKey,
        NULL
    );

    if (result == ERROR_SUCCESS)
    {
        const char* valueName = "PadZahrTest";
        const char* valueData = "C:\\Temp\\evil.exe";

        RegSetValueExA(
            hKey,
            valueName,
            0,
            REG_SZ,
            (const BYTE*)valueData,
            strlen(valueData) + 1
        );

        RegCloseKey(hKey);
        std::cout << "[+] Registry key created successfully\n";
    }
    else
    {
        std::cout << "[-] Failed to create registry key\n";
    }
}

int main()
{
    HWND Current_win = GetConsoleWindow();
    SetWindowTextA(Current_win, "Little Registry App");

    int user_input;
    int remove_index_reg_del = 0;

    std::cout << "Welcome to register key program\n";
    std::cout << "Menu\n";
    std::cout << "1.Register in Root\n";
    std::cout << "2.Register in Current Config\n";
    std::cout << "3.Register in Current User (AUTORUN)\n";
    std::cout << "4.Register in Local Machine (AUTORUN)\n";
    std::cout << "5.Register in Users\n";
    std::cout << "6.Remove menu for Registry Keys\n";
    std::cout << "Press your path desired: ";
    std::cin >> user_input;

    switch (user_input)
    {
    case 1:
        CreateRunKey(HKEY_CLASSES_ROOT, "Software\\PadZahrTest");
        break;

    case 2:
        CreateRunKey(HKEY_CURRENT_CONFIG, "Software\\PadZahrTest");
        break;

    case 3:
        CreateRunKey(
            HKEY_CURRENT_USER,
            "Software\\Microsoft\\Windows\\CurrentVersion\\Run"
        );
        break;

    case 4:
        CreateRunKey(
            HKEY_LOCAL_MACHINE,
            "Software\\Microsoft\\Windows\\CurrentVersion\\Run"
        );
        break;

    case 5:
        CreateRunKey(HKEY_USERS, ".DEFAULT\\Software\\PadZahrTest");
        break;

    case 6:
        std::cout << "Remove not implemented yet\n";
        break;
    }

    system("pause");
    return 0;
}
