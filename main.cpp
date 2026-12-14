#include <iostream>
#include <string>
#include <cctype>
#include <vector>
using namespace std;

int main() {

    string password;
    int score = 0;

    bool upper = false;
    bool lower = false;
    bool digit = false;
    bool special = false;
    bool repeated = false;

    vector<string> commonPasswords = {
        "password", "12345678", "qwerty123",
        "admin123", "password123"
    };

    cout << "====================================\n";
    cout << "       PASSWORD STRENGTH ANALYZER\n";
    cout << "====================================\n";

    cout << "\nEnter your password: ";
    getline(cin, password);

    // Check password length
    if (password.length() >= 8) {
        score++;
    }

    // Check password characters
    for (int i = 0; i < password.length(); i++) {

        char ch = password[i];

        if (isupper((unsigned char)ch))
            upper = true;

        else if (islower((unsigned char)ch))
            lower = true;

        else if (isdigit((unsigned char)ch))
            digit = true;

        else
            special = true;

        // Check repeated characters
        if (i > 0 && ch == password[i - 1])
            repeated = true;
    }

    if (upper) score++;
    if (lower) score++;
    if (digit) score++;
    if (special) score++;

    // Check common passwords
    bool common = false;

    for (string p : commonPasswords) {
        if (password == p) {
            common = true;
            break;
        }
    }

    cout << "\n========== PASSWORD ANALYSIS ==========\n";

    cout << "Length (8 or more): "
         << (password.length() >= 8 ? "Good" : "Poor") << endl;

    cout << "Uppercase: " << (upper ? "Yes" : "No") << endl;
    cout << "Lowercase: " << (lower ? "Yes" : "No") << endl;
    cout << "Numbers: " << (digit ? "Yes" : "No") << endl;
    cout << "Special Characters: " << (special ? "Yes" : "No") << endl;

    cout << "Repeated Adjacent Characters: "
         << (repeated ? "Yes" : "No") << endl;

    cout << "Common Password: "
         << (common ? "Yes" : "No") << endl;

    // Calculate strength
    cout << "\nPassword Strength: ";

    if (password.length() < 8 || common || score <= 2)
        cout << "WEAK";
    else if (score <= 4)
        cout << "MEDIUM";
    else
        cout << "STRONG";

    cout << "\n\n========== SUGGESTIONS ==========\n";

    if (password.length() < 8)
        cout << "- Use at least 8 characters.\n";

    if (!upper)
        cout << "- Add uppercase letters.\n";

    if (!lower)
        cout << "- Add lowercase letters.\n";

    if (!digit)
        cout << "- Add numbers.\n";

    if (!special)
        cout << "- Add special characters like @, #, $.\n";

    if (repeated)
        cout << "- Avoid excessive repeated characters.\n";

    if (common)
        cout << "- Avoid commonly used passwords.\n";

    if (score == 5 && !common && !repeated)
        cout << "- Your password meets all basic checks!\n";

    cout << "\n====================================\n";
    cout << "       ANALYSIS COMPLETED\n";
    cout << "====================================\n";

    return 0;
}
