#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <algorithm>
#include <limits>
using namespace std;

char safeLower(char c) {
    return static_cast<char>(tolower(c));
}

string readWord(const string& s, size_t& idx) {
    string w;
    while (idx < s.size() && isalpha(s[idx])) {
        w += safeLower(s[idx]);
        idx++;
    }
    return w;
}

void insertSorted(vector<int>& v, int value) {
    auto pos = lower_bound(v.begin(), v.end(), value);
    if (pos == v.end() || *pos != value) {
        v.insert(pos, value);
    }
}

void processProblemList(const string& input, 
        const string& assumptionMode) {
    string s;
    for (char c : input) {
        if (!isspace(c)) {
            s += c;
        }
    }

    string setName;
    size_t idx = 0;

    if (idx < s.size() && (s[idx] == '"' || s[idx] == '\'')) {
        char quote = s[idx++];
        while (idx < s.size() && s[idx] != quote) {
            setName += s[idx++];
        }
        idx++;
    } else {
        while (idx < s.size() && !isdigit(s[idx])) {
            setName += s[idx++];
        }
    }

    vector<int> list;

    while (idx < s.size()) {
        int num1 = 0;
        while (idx < s.size() && isdigit(s[idx])) {
            num1 = num1 * 10 + (s[idx] - '0');
            idx++;
        }

        int num2 = num1;
        bool isRange = false;

        if (idx < s.size() && s[idx] == '-') {
            idx++;
            num2 = 0;
            while (idx < s.size() && isdigit(s[idx])) {
                num2 = num2 * 10 + (s[idx] - '0');
                idx++;
            }
            isRange = true;
        }

        string mode = readWord(s, idx);

        if (mode.empty() && isRange) {
            if (assumptionMode == "detect") {
                bool startEven = (num1 % 2 == 0);
                bool endEven = (num2 % 2 == 0);
                if (startEven && endEven) {
                    mode = "evens";
                } else if (!startEven && !endEven) {
                    mode = "odds";
                } else {
                    mode = "all";
                }
            } else {
                mode = assumptionMode;
            }
        }

        if (mode.empty()) {
            mode = "all";
        }


        if (mode == "altodds" || mode == "altevens") {
            int step = 4;
            int start = num1;

            if (mode == "altodds" && start % 2 == 0) {
                start++;
            }
            if (mode == "altevens" && start % 2 == 1) {
                start++;
            }

            for (int i = start; i <= num2; i += step) {
                insertSorted(list, i);
            }
        }
        else {
            if (isRange) {
                for (int i = num1; i <= num2; i++) {
                    if (mode == "all") {
                        insertSorted(list, i);
                    }
                    else if (mode == "odds" && (i % 2 == 1)) {
                        insertSorted(list, i);
                    }
                    else if (mode == "evens" && (i % 2 == 0)) {
                        insertSorted(list, i);
                    }
                }
            }
            else {
                insertSorted(list, num1);
            }
        }

        if (idx < s.size() && s[idx] == ',') {
            idx++;
        }
    }

    string prefix = "Do problems ";
    cout << prefix;

    size_t lineLength = prefix.length();
    for (size_t i = 0; i < list.size(); i++) {
        string chunk;

        if (i == list.size() - 1 && list.size() > 1) {
            chunk = "and " + to_string(list[i]);
        } else {
            chunk = to_string(list[i]);
        }

        if (i < list.size() - 1) {
            chunk += ", ";
        }

        if (lineLength + chunk.length() > 72) {
            cout << "\n";
            lineLength = 0;
        }

        cout << chunk;
        lineLength += chunk.length();
    }

    cout << " of " << setName << "." << endl;
}

int main() {
    string assumption = "all";
    bool stillUsing = true;

    do {
        cout << "\n=== Problem List Menu ===\n";
        cout << "1. Enter problem set\n";
        cout << "2. Set assumption mode (current: " 
            << assumption << ")\n";
        cout << "3. Quit\n";
        cout << "Choose: ";

        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 3) {
            cout << "Goodbye!\n";
            stillUsing = false;
        }
        else if (choice == 2) {
            cout << "\nChoose assumption mode:\n";
            cout << "a. all\n";
            cout << "b. odds\n";
            cout << "c. evens\n";
            cout << "d. detect (parity-based)\n";
            cout << "Select: ";

            char c;
            cin >> c;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (c == 'a') {
                assumption = "all";
            }
            else if (c == 'b') {
                assumption = "odds";
            }
            else if (c == 'c') {
                assumption = "evens";
            }
            else if (c == 'd') {
                assumption = "detect";
            }

            cout << "Assumption mode set to: " << assumption << "\n";
        }
        else if (choice == 1) {
            cout << "Enter problem set: ";
            string line;
            getline(cin, line);
            processProblemList(line, assumption);
        }
    }while(stillUsing);

    return 0;
}
