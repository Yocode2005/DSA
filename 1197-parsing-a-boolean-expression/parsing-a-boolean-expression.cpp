class Solution {
public:
    bool solve(string &s, int &i) {

        char ch = s[i++];

        // Base cases
        if(ch == 't') return true;
        if(ch == 'f') return false;

        // NOT operator
        if(ch == '!') {
            i++; // Skip '('
            bool val = solve(s, i);
            i++; // Skip ')'

            return !val;
        }

        // AND / OR operators
        i++; // Skip '('

        bool result = (ch == '&');

        while(s[i] != ')') {

            if(s[i] == ',') {
                i++;
                continue;
            }

            bool val = solve(s, i);

            if(ch == '&') {
                result = result & val;
            }
            else {
                result = result | val;
            }
        }

        i++; // Skip ')'

        return result;
    }

    bool parseBoolExpr(string expression) {

        int i = 0;

        return solve(expression, i);
    }
};