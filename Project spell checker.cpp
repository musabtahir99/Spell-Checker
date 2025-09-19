#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cctype>

using namespace std;

// Loadinto hashtable
unordered_set<string> loadDictionary(const string& filePath) {
    unordered_set<string> words;
    ifstream file(filePath);
    string word;
    while (file >> word) {
        words.insert(word);
    }
    return words;
}




//new words in dict
void appendToDictionary(const string& word, const string& filePath, unordered_set<string>& dict) {
    ofstream file(filePath, ios::app);
    if (file.is_open()) {
        file << word << "\n";
        dict.insert(word);
    }
}
//too lower case
string normalizeWord(const string& raw) {
    string result;
    for (char ch : raw) {
        if (isalpha(ch)) {
            result += tolower(ch);
        }
    }

    size_t len = result.length();
    if (len >= 5 && result.substr(len - 3) == "ing") {
        result = result.substr(0, len - 3);
    } else if (len >= 3 && result.substr(len - 2) == "es") {
        result = result.substr(0, len - 2);
    } else if (len >= 2 && result.back() == 's') {
        result.pop_back();
    } else if (len >= 3 && result.substr(len - 2) == "ly") {
        result = result.substr(0, len - 2);
    } else if (len >= 3 && result.substr(len - 2) == "ed") {
        result = result.substr(0, len - 2);
    } else if (len >= 4 && result.substr(len - 3) == "ies") {
        result = result.substr(0, len - 3) + "y";
    }

    return result;
}

// Levenshtein distance
int editDistance(const string& a, const string& b) {
    int m = a.size(), n = b.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1));

    for (int i = 0; i <= m; i++) dp[i][0] = i;
    for (int j = 0; j <= n; j++) dp[0][j] = j;
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (a[i - 1] == b[j - 1])
                dp[i][j] = dp[i - 1][j - 1];
            else
                dp[i][j] = 1 + min({ dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1] });
        }
    }
    return dp[m][n];
}

// Suggest similar words
vector<string> getSuggestions(const string& input, const unordered_set<string>& dict, int distance) {
    vector<string> matches;
    for (const string& word : dict) {
        if (editDistance(input, word) == distance) {
            matches.push_back(word);
        }
    }
    return matches;
}




// main logic
void runSpellCheck(const string& inputPath, const string& dictPath, const string& outputPath) {
    unordered_set<string> dictionary = loadDictionary(dictPath);
    ifstream input(inputPath);
    ofstream output(outputPath);

    string word;
    while (input >> word) {
        string base = normalizeWord(word);
        if (base.empty()) continue;

        if (dictionary.count(base)) {
            cout << word << " ? (correct)\n";
            output << word << "\n";
        } else {
            cout << "\n Unrecognized word: " << word << "\n";

            bool fixed = false;
            for (int dist = 1; dist <= 2; ++dist) {
                vector<string> suggestions = getSuggestions(base, dictionary, dist);
                if (!suggestions.empty()) {
                    cout << "Suggestions (distance " << dist << "):\n";
                    for (size_t i = 0; i < suggestions.size(); ++i) {
                        cout << "  " << i + 1 << ") " << suggestions[i] << "\n";
                    }
                    cout << "  0) Keep as-is\nSelect option: ";
                    int choice;
                    cin >> choice;

                    if (choice >= 1 && choice <= suggestions.size()) {
                        output << suggestions[choice - 1] << "\n";
                        fixed = true;
                        break;
                    }
                }
            }

            if (!fixed) {
                output << word << "\n";
                cout << "Add \"" << base << "\" to dictionary? (y/n): ";
                char confirm;
                cin >> confirm;
                if (confirm == 'y' || confirm == 'Y') {
                    appendToDictionary(base, dictPath, dictionary);
                    cout << "Added to dictionary.\n";
                }
            }
        }
    }

    input.close();
    output.close();
    cout << "\nSpell checking completed. Output saved to " << outputPath << "\n";
}

int main() {
    const string dictionaryFile = "dict.txt";
    const string inputFile = "input.txt";
    const string outputFile = "output.txt";

    cout << " Welcome to Smart Spell Checker\n";
    runSpellCheck(inputFile, dictionaryFile, outputFile);
    return 0;
}
