class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string cur;
        cur.reserve(s.size());

        for (const string& w : words) {
            if (cur.size() + w.size() > s.size()) {
                return false;
            }
            cur += w;
            if (cur == s) {
                return true;
            }
        }

        return false;
    }
};