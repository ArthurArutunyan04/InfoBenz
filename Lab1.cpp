#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

bool is_decodable(int start, int end, const vector<string>& codes, const string& encoded) {
    vector<bool> canSplit(end - start + 1, false);
    canSplit[0] = true;
    for (int i = start; i < end; ++i) {
        if (!canSplit[i - start]) continue;
        for (const string& code : codes) {
            if (i + code.size() <= end && encoded.substr(i, code.size()) == code) {
                canSplit[i - start + code.size()] = true;
            }
        }
    }
    return canSplit[end - start];
}


// 1
void solve_shtirlitz() {
    cout << "Количество символов в алфавите: ";
    int countChars;
    cin >> countChars;
    
    cout << "Сообщение: ";
    string message;
    cin >> message;
    
    vector<string> codes(countChars);
    for (int i = 0; i < countChars; ++i) {
        cout << (char)(i < 26 ? 'A' + i : 'a' + (i - 26)) << ": ";
        cin >> codes[i];
    }
    
    string encoded = "";
    for (char c : message) {
        int idx = (c >= 'A' && c <= 'Z') ? (c - 'A') : (c - 'a' + 26);
        if (idx < countChars) {
            encoded += codes[idx];
        }
    }
    
    int m = encoded.size();
    vector<bool> can_decode(m + 1, false);
    can_decode[0] = true;
    
    for (int i = 0; i < m; ++i) {
        if (!can_decode[i]) continue;
        for (const string& code : codes) {
            if (i + code.size() <= m && encoded.substr(i, code.size()) == code) {
                can_decode[i + code.size()] = true;
            }
        }
    }
    
    if (!can_decode[m]) {
        cout << -1 << endl;
        return;
    }
    
    vector<int> minSplits(m + 1, -1);
    minSplits[0] = 0;
    
    for (int i = 1; i <= m; ++i) {
        for (int j = 0; j < i; ++j) {
            if (minSplits[j] != -1 && !is_decodable(j, i, codes, encoded)) {
                minSplits[i] = max(minSplits[i], minSplits[j] + 1);
            }
        }
    }
    
    bool all_decodable = true;
    for (int i = 1; i <= m; ++i) {
        if (!is_decodable(0, i, codes, encoded)) {
            all_decodable = false;
            break;
        }
    }
    
    cout << "Результат: ";
    if (all_decodable || minSplits[m] == -1) {
        cout << -1 << endl;
    } else {
        cout << minSplits[m] << endl;
    }
}



int char_to_number(char c) {
    if (c == ' ') return 0;
    return c - 'A' + 1;
}

char number_to_char(int n) {
    if (n == 0) return ' ';
    return static_cast<char>('A' + n - 1);
}

string decrypt(const string& encrypted, int k) {
    string decrypted = "";
    for (char c : encrypted) {
        int num = char_to_number(c);
        num = (num - k + 27) % 27;
        decrypted += number_to_char(num);
    }
    return decrypted;
}

int count_words(const string& message, const vector<string>& dictionary) {
    int count = 0;
    string word = "";
    for (char c : message + " ") {
        if (c == ' ') {
            if (!word.empty()) {
                for (const string& dict_word : dictionary) {
                    if (word == dict_word) {
                        count++;
                    }
                }
                word = "";
            }
        } else {
            word += c;
        }
    }
    return count;
}

// 2
void solve_caesar() {
    ifstream fin("input.txt");
    ofstream fout("output.txt");
    
    int n;
    fin >> n;
    fin.ignore();
    
    vector<string> dictionary(n);
    for (int i = 0; i < n; ++i) {
        getline(fin, dictionary[i]);
    }
    
    string encrypted;
    getline(fin, encrypted);
    
    fin.close();
    
    int max_words = -1;
    string best_decrypted;
    
    for (int k = 0; k < 26; ++k) {
        string decrypted = decrypt(encrypted, k);
        int words = count_words(decrypted, dictionary);
        if (words > max_words) {
            max_words = words;
            best_decrypted = decrypted;
        }
    }
    
    fout << best_decrypted << endl;
    fout.close();
}



int main() {
    while (true) {
        cout << "===========================\n";
        cout << "1)Шифровка(Штирлиц)" << endl;
        cout << "2)Шифр(Цезарь)" << endl;
        cout << "===========================\n";

        int choice;
        cin >> choice;
        if (choice == 1) {
            solve_shtirlitz();
        } else if (choice == 2){
            solve_caesar();
        } else {
            break;
        }
    }
    return 0;
}