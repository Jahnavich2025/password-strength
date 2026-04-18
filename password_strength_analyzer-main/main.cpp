#include <iostream>
#include <fstream>
#include <string>
#include <cctype>

#define FILENAME "saved_password.txt"
#define KEY 0x5A // XOR encryption key

using namespace std;

void encrypt_decrypt(string& data);
void save_password(const string& password);

int main() {
    string password;
    cout << "Enter your password: ";
    getline(cin, password);

    // Karakter analizi
    bool has_lower = false, has_upper = false, has_digit = false, has_symbol = false;

    for (char ch : password) {
        if (islower(ch)) has_lower = true;
        else if (isupper(ch)) has_upper = true;
        else if (isdigit(ch)) has_digit = true;
        else has_symbol = true;
    }

    // Şifre detaylı analiz çıktısı
    cout << "\nPassword: " << password << endl;
    cout << "Contains → "
         << "Lowercase " << (has_lower ? "✅  " : "❌  ")
         << "Uppercase " << (has_upper ? "✅  " : "❌  ")
         << "Digit "     << (has_digit  ? "✅  " : "❌  ")
         << "Symbol "    << (has_symbol ? "✅"   : "❌") << endl;

    // Puanlama
    int score = has_lower + has_upper + has_digit + has_symbol;
    if (score < 3) {
        cout << "Strength: Weak\n";
    } else if (score == 3) {
        cout << "Strength: Medium\n";
    } else if (score == 4) {
        cout << "Strength: Strong\n";
    } else {
        cout << "Strength: Very Strong\n";
    }

    // Şifreyi şifreli olarak dosyaya kaydet
    save_password(password);

    cout << "\nPassword saved securely. Program exiting...\n";
    return 0;
}

// XOR ile Şifreleme / Çözme
void encrypt_decrypt(string& data) {
    for (char& ch : data) {
        ch ^= KEY;
    }
}

// Dosyaya Kaydetme
void save_password(const string& password) {
    ofstream outfile(FILENAME, ios::app);
    if (!outfile) {
        cerr << "File open error.\n";
        return;
    }

    string encrypted = password;
    encrypt_decrypt(encrypted);
    outfile << encrypted << '\n';
    outfile.close();
}
