#include "../common/input.h"

namespace av {
std::string fibonacci(const Fields& in, Recorder& r) {
    const int n = number(in, 0, "n", 1, 40);
    std::vector<long long> f(n + 1, 0);
    auto draw = [&](int cur, int a, int b) {
        Row index{{"i", "head"}}, value{{"F(i)", "head"}};
        for (int i = 0; i <= n; ++i) {
            index.push_back({str(i), "head"});
            value.push_back({i <= cur ? str(f[i]) : "", i == cur ? "cur" : (i == a || i == b) ? "use" : ""});
        }
        return view({{"DP table", {index, value}}});
    };
    f[1] = 1;
    r.frame("step", 0, "Base cases: F(0) = 0 and F(1) = 1", [&] { return draw(1, -1, -1); });
    for (int i = 2; i <= n; ++i) {
        f[i] = f[i - 1] + f[i - 2];
        r.frame("step", 2, "F(" + str(i) + ") = " + str(f[i - 1]) + " + " + str(f[i - 2]) + " = " + str(f[i]),
                [&] { return draw(i, i - 1, i - 2); });
    }
    return "F(" + str(n) + ") = " + str(f[n]);
}
} // namespace av
