class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = (1LL * a * b) / gcd(a, b);
        long long bc = (1LL * b * c) / gcd(b, c);
        long long ac = (1LL * a * c) / gcd(a, c);

        long long abc = (__int128)ab * c / gcd(ab, c);

        long long low = 1, high = 2000000000LL;

        while (low < high) {
            long long mid = low + (high - low) / 2;

            long long count = mid / a + mid / b + mid / c
                            - mid / ab - mid / bc - mid / ac
                            + mid / abc;

            if (count >= n)
                high = mid;
            else
                low = mid + 1;
        }

        return low;
    }
};