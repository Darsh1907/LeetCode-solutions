class Solution {
public:
    bool checkString(string s) {
        bool bfound = false;
        for(char ch: s) {
            if(ch == 'b') bfound = true;
            if(bfound && ch=='a') return false;
        }
        return true;
    }
};