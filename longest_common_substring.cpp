#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    string firstStr, secondStr;
    cout << "Enter the first string: ";
    cin >> firstStr;
    cout << "Enter the second string: ";
    cin >> secondStr;

    int lenFirst = firstStr.size();
    int lenSecond = secondStr.size();

    // Create DP table (rows = firstStr, columns = secondStr)
    vector<vector<int>> table(lenFirst + 1, vector<int>(lenSecond + 1, 0));

    int maxLength = 0;       // length of LCS
    int endPosFirst = 0;     // end position in first string

    // Fill the DP table
    for (int i = 0; i < lenFirst; ++i) {
        for (int j = 0; j < lenSecond; ++j) {
            if (firstStr[i] == secondStr[j]) {
                table[i+1][j+1] = table[i][j] + 1;
                if (table[i+1][j+1] > maxLength) {
                    maxLength = table[i+1][j+1];
                    endPosFirst = i;
                }
            } else {
                table[i+1][j+1] = 0;
            }
        }
    }

    // Print DP table with headers
    cout << "\nDP Table:\n   ";
    for (char c : secondStr) cout << c << " ";
    cout << endl;

    for (int i = 1; i <= lenFirst; ++i) {
        cout << firstStr[i-1] << " | ";
        for (int j = 1; j <= lenSecond; ++j) {
            cout << table[i][j] << " ";
        }
        cout << endl;
    }

    // Extract one of the longest common substrings
    string lcsResult = firstStr.substr(endPosFirst - maxLength + 1, maxLength);
    cout << "\nOne Longest Common Substring: " << lcsResult << endl;
    cout << "Length: " << maxLength << endl;

    return 0;
}
