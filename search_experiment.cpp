#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <random>
#include <vector>

using namespace std;

long long uniform_random(vector<int>& arr, mt19937& gen, int min_val = 0, int max_val = 1000000) {
    long long sort_cmp = 0;
    uniform_int_distribution<int> val(min_val, max_val);
    for (auto& x : arr) x = val(gen);
    sort(arr.begin(), arr.end(),
         [&sort_cmp](int x, int y) { ++sort_cmp; return x < y; });
    return sort_cmp;
}

long long exp_random(vector<int>& arr, mt19937& gen, double min_pow = 1, double max_pow = 6, double base = 10) {
    long long sort_cmp = 0;
    uniform_real_distribution<double> pw(min_pow, max_pow);
    for (auto& x : arr) x = static_cast<int>(pow(base, pw(gen)));
    sort(arr.begin(), arr.end(),
         [&sort_cmp](int x, int y) { ++sort_cmp; return x < y; });
    return sort_cmp;
}

pair<int, long long> linear_search(const vector<int>& arr, int key) {
    long long op_counter = 0;
    int n = static_cast<int>(arr.size());
    for (int i = 0; i < n; ++i) {
        ++op_counter;
        if (arr[i] == key) return { i, op_counter };
    }
    return { -1, op_counter };
}

pair<int, long long> interpolation_search(const vector<int>& arr, int key) {
    long long op_counter = 0;
    int left = 0, right = static_cast<int>(arr.size()) - 1;

    while (left <= right) {
        ++op_counter;
        if (key < arr[left]) break;

        ++op_counter;
        if (key > arr[right]) break;

        if (arr[left] == arr[right]) {
            ++op_counter;
            if (arr[left] == key) return { left, op_counter };
            return { -1, op_counter };
        }

        long long range = static_cast<long long>(arr[right]) - arr[left];
        long long key_offset = static_cast<long long>(key) - arr[left];
        int pos = left + static_cast<int>((key_offset * (right - left)) / range);

        if (pos < left) pos = left;
        if (pos > right) pos = right;

        ++op_counter;
        if (arr[pos] == key) return { pos, op_counter };

        ++op_counter;
        if (arr[pos] < key) left = pos + 1;
        else right = pos - 1;
    }
    return { -1, op_counter };
}

int gen_present_key(const vector<int>& arr, mt19937& gen) {
    uniform_int_distribution<int> idx(0, static_cast<int>(arr.size()) - 1);
    return arr[idx(gen)];
}

int gen_absent_key(const vector<int>& arr, mt19937& gen) {
    uniform_int_distribution<int> val(arr.front(), arr.back());
    while (true) {
        int key = val(gen);
        if (!binary_search(arr.begin(), arr.end(), key)) return key;
    }
}

void add_to_file(const vector<double>& res, int n, ofstream& file) {
    file << n << ";";
    for (size_t k = 0; k < res.size(); ++k) {
        file << fixed << setprecision(2) << res[k] << ";";
    }
    file << "\n";
}

int main() {
    const int DATASETS = 100;
    const int KEYS_PER_TYPE = 100;

    const int sizes[] = { 10, 50, 100, 500, 1000, 5000, 10000, 50000, 100000 };

    ofstream file("results.csv");
    file << "size;lin_uni_present;int_uni_present;int_uni_present_sort;"
         << "lin_uni_absent;int_uni_absent;int_uni_absent_sort;"
         << "lin_exp_present;int_exp_present;int_exp_present_sort;"
         << "lin_exp_absent;int_exp_absent;int_exp_absent_sort\n";

    mt19937 gen(20261126);
    vector<int> arr;

    for (int size : sizes) {
        double lin_uni_p = 0, int_uni_p = 0, lin_uni_a = 0, int_uni_a = 0;
        double lin_exp_p = 0, int_exp_p = 0, lin_exp_a = 0, int_exp_a = 0;
        long long sort_uni = 0, sort_exp = 0;

        for (int d = 0; d < DATASETS; ++d) {
            arr.resize(size);

            sort_uni += uniform_random(arr, gen);
            for (int t = 0; t < KEYS_PER_TYPE; ++t) {
                int kp = gen_present_key(arr, gen);
                lin_uni_p += linear_search(arr, kp).second;
                int_uni_p += interpolation_search(arr, kp).second;

                int ka = gen_absent_key(arr, gen);
                lin_uni_a += linear_search(arr, ka).second;
                int_uni_a += interpolation_search(arr, ka).second;
            }

            sort_exp += exp_random(arr, gen);
            for (int t = 0; t < KEYS_PER_TYPE; ++t) {
                int kp = gen_present_key(arr, gen);
                lin_exp_p += linear_search(arr, kp).second;
                int_exp_p += interpolation_search(arr, kp).second;

                int ka = gen_absent_key(arr, gen);
                lin_exp_a += linear_search(arr, ka).second;
                int_exp_a += interpolation_search(arr, ka).second;
            }
        }

        double runs = static_cast<double>(DATASETS) * KEYS_PER_TYPE;
        double datasets = static_cast<double>(DATASETS);

        add_to_file({
            lin_uni_p / runs,
            int_uni_p / runs,
            sort_uni / datasets + int_uni_p / runs,
            lin_uni_a / runs,
            int_uni_a / runs,
            sort_uni / datasets + int_uni_a / runs,
            lin_exp_p / runs,
            int_exp_p / runs,
            sort_exp / datasets + int_exp_p / runs,
            lin_exp_a / runs,
            int_exp_a / runs,
            sort_exp / datasets + int_exp_a / runs
        }, size, file);
    }

    file.close();
    return 0;
}
