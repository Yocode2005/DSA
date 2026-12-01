class Solution {
public:

    using ll = long long;
    using i128 = __int128_t;

    i128 LCM(i128 a, i128 b) {
        return a / std::gcd((ll)a, (ll)b) * b;
    }

    i128 countUgly(i128 x, i128 a, i128 b, i128 c) {

        i128 ab = LCM(a, b);
        i128 bc = LCM(b, c);
        i128 ac = LCM(a, c);

        i128 abc = LCM(ab, c);

        return x / a
             + x / b
             + x / c
             - x / ab
             - x / bc
             - x / ac
             + x / abc;
    }

    int nthUglyNumber(int n, int a, int b, int c) {

        i128 A = a;
        i128 B = b;
        i128 C = c;

        // The answer cannot be greater than
        // n * min(a,b,c)
        i128 low = 1;
        i128 high = (i128)n * min({a, b, c});

        while (low < high) {

            i128 mid = low + (high - low) / 2;

            if (countUgly(mid, A, B, C) >= n) {
                high = mid;
            }
            else {
                low = mid + 1;
            }
        }

        return (int)low;
    }
};