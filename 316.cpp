#include <algorithm>
#include <cctype>
#include <stack>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    string removeDuplicateLetters(string s) {
        // monotonic stack: pop IF theres a further index of letter 
        //                  AND current letter is less than
        // track dupes + lexicographical order 

        vector<int> lastIndex(26, -1);
        vector<int> inside(26, -1);
        stack<char> st;
        int n = s.size();

        for (int i = 0; i < n; i++) lastIndex[s[i] - 'a'] = i;

        for (int i = 0; i < n; i++) {
            char c = s[i];

            // if curr letter already in stack, skip
            if (!st.empty() && inside[c - 'a'] == 1) continue;

            // find position of current letter 
            // given other letters can move further down
            // current letter is 'earlier' in alphabet
            while (!st.empty() && c < st.top() && lastIndex[st.top() - 'a'] > i) {
                inside[st.top() - 'a'] = -1;
                st.pop(); 
            }
            
            inside[c - 'a'] = 1;
            st.push(c);
        }

        string res = "";

        while (!st.empty()) {
            res.push_back(st.top());
            st.pop();
        }

        // reverse popped stack contents
        reverse(res.begin(), res.end());
        return res;
    }
};