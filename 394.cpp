#include <algorithm>
#include <stack>
#include <string>
#include <utility>

using namespace std;

class Solution {
public:
    string decodeString(string s) {
        stack<pair<int, string>> st;

        string curr = "";
        int num = 0;

        for (char c : s) {
            if (isalpha(c)) {
                // is letter
                curr += c;
            } else if (isdigit(c)) {
                num = (num * 10) + (c - '0');
            } else if (c == '[') {
                st.push({num, curr});
                num = 0;
                curr = "";
            } else { // c == ']'
                pair<int, string> p = st.top(); st.pop();
                string o = curr;
                
                for (int i = 1; i < p.first; i++) curr += o;

                curr = p.second + curr;
            }
        }
        return curr;
    }
};