#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

// Function to replace all occurrences of a substring
void replaceAll(string& str, const string& from, const string& to) {
    if (from.empty())
        return;
    size_t start_pos = 0;
    while ((start_pos = str.find(from, start_pos)) != string::npos) {
        str.replace(start_pos, from.length(), to);
        start_pos += to.length(); // In case 'to' contains 'from'
    }
}

// Function to convert the directory address
string convertAddress(string path) {
    // Trim leading/trailing whitespace and quotes
    path.erase(0, path.find_first_not_of(" \t\n\r\"'"));
    path.erase(path.find_last_not_of(" \t\n\r\"'") + 1);

    // Case 1: Windows to Linux (e.g., D:\programming -> /mnt/d/programming)
    if (path.length() >= 2 && isalpha(path[0]) && path[1] == ':') {
        string converted_path = "/mnt/";
        converted_path += tolower(path[0]);
        if (path.length() > 2) {
             converted_path += path.substr(2);
        }
        replaceAll(converted_path, "\\", "/");
        return converted_path;
    }

    // Case 2: Linux to Windows (e.g., /mnt/d/programming -> D:\programming)
    if (path.rfind("/mnt/", 0) == 0 && path.length() > 5 && isalpha(path[5]) && (path.length() == 6 || path[6] == '/')) {
        string drive_letter(1, toupper(path[5]));
        string converted_path = drive_letter + ":";
        if (path.length() > 6) {
             converted_path += path.substr(6);
        }
        replaceAll(converted_path, "/", "\\");
        return converted_path;
    }
    
    // Case 3: Simple slash conversion (no drive letter logic)
    bool has_backslash = path.find('\\') != string::npos;
    bool has_slash = path.find('/') != string::npos;

    if (has_backslash && !has_slash) {
        replaceAll(path, "\\", "/");
        return path;
    }
    if (has_slash && !has_backslash) {
        replaceAll(path, "/", "\\");
        return path;
    }

    return ""; // Return empty if no conversion rule applies
}

int main() {
    string path;
    while (true) {
        cout << "Masukkan alamat direktori atau \"E\" untuk keluar: ";
        getline(cin, path);

        if (path == "E" || path == "e") {
            break;
        }

        string converted_path = convertAddress(path);

        if (!converted_path.empty()) {
            cout << "Hasil konversi: " << converted_path << endl;
        } else {
            cout << "Konversi gagal dilakukan. Pastikan alamat direktori yang anda berikan menggunakan format Windows/Linux." << endl;
        }
        cout << endl; // Add a newline for better readability
    }
    return 0;
}
