#include <cmath>
#include <complex>
#include <iostream>
#include <vector>

using namespace std;

void fft(vector<complex<double>>& values, bool inverse) {
    const int size = static_cast<int>(values.size());
    const double pi = acos(-1.0);

    for (int i = 1, j = 0; i < size; ++i) {
        int bit = size >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j) {
            swap(values[i], values[j]);
        }
    }

    for (int length = 2; length <= size; length *= 2) {
        const int half = length / 2;
        const double angle = (inverse ? 2.0 : -2.0) * pi / length;
        const complex<double> step(cos(angle), sin(angle));

        for (int start = 0; start < size; start += length) {
            complex<double> root(1.0, 0.0);
            for (int offset = 0; offset < half; ++offset) {
                const int left = start + offset;
                const int right = left + half;
                const auto even = values[left];
                const auto odd = values[right] * root;
                values[left] = even + odd;
                values[right] = even - odd;
                root *= step;
            }
        }
    }

    if (inverse) {
        for (auto& value : values) {
            value /= size;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int testCases;
    if (!(cin >> testCases)) {
        return 0;
    }

    while (testCases--) {
        int degree;
        cin >> degree;
        const int resultSize = 2 * degree + 1;

        int size = 1;
        while (size < resultSize) {
            size *= 2;
        }

        vector<complex<double>> a(size), b(size);
        for (int i = 0; i <= degree; ++i) {
            int coefficient;
            cin >> coefficient;
            a[i] = coefficient;
        }
        for (int i = 0; i <= degree; ++i) {
            int coefficient;
            cin >> coefficient;
            b[i] = coefficient;
        }

        fft(a, false);
        fft(b, false);
        for (int i = 0; i < size; ++i) {
            a[i] *= b[i];
        }
        fft(a, true);

        for (int i = 0; i < resultSize; ++i) {
            if (i > 0) {
                cout << ' ';
            }
            cout << llround(a[i].real());
        }
        cout << '\n';
    }
}
