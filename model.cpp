// FlowLab, C++17. Build this file to regenerate the four operating points.
// All curve coefficients are illustrative. Flow is in L/min and head is in m.
struct Duty {
    double flow, requiredHead, pumpHead, speed, valvePower, speedPower;
};

constexpr double square(double x) { return x * x; }

constexpr double positiveRoot(double x) {
    double estimate = 1.0;
    for (int i = 0; i < 12; ++i)
        estimate = (estimate + x / estimate) / 2.0;
    return estimate;
}

constexpr double pumpEfficiency(double relativeFlow) {
    return 0.55 - 0.28 * square(1.0 - relativeFlow);
}

// Hydraulic watts divided by pump and motor efficiencies gives electrical watts.
constexpr double electricalWatts(double flow, double head, double relativeFlow) {
    return 1000.0 * 9.81 * (flow / 60000.0) * head
           / (pumpEfficiency(relativeFlow) * 0.84);
}

// Valid domain: zero to three identical active machines.
constexpr Duty evaluate(int active) {
    if (active == 0) return {};
    const double flow = 10.0 * active;
    const double x = flow / 30.0;
    const double required = 5.0 + 7.0 * square(x);
    const double available = 18.0 - 6.0 * square(x);
    // Solve H_pump(Q,s) = 18 s^2 - 6 x^2 = H_required(Q).
    const double speed = positiveRoot((required + 6.0 * square(x)) / 18.0);
    return {flow, required, available, speed,
            electricalWatts(flow, available, x),
            electricalWatts(flow, required, x / speed) / 0.97};
}

static_assert(evaluate(0).speedPower == 0.0, "Idle pump is off");
static_assert(evaluate(2).flow == 20.0, "Two active machines need 20 L/min");
static_assert(evaluate(1).valvePower > evaluate(1).speedPower, "Part-load saving");
static_assert(evaluate(3).requiredHead == evaluate(3).pumpHead, "Design duty");
static_assert(evaluate(3).speedPower > evaluate(3).valvePower, "Drive loss at full load");

#ifndef FLOWLAB_CORE_ONLY
#include <cstdio>
int main() {
    std::puts("[");
    for (int n = 0; n <= 3; ++n) {
        const Duty d = evaluate(n);
        std::printf("  {\"flow\":%.8f,\"requiredHead\":%.8f,\"pumpHead\":%.8f,"
                    "\"speed\":%.8f,\"valvePower\":%.8f,\"speedPower\":%.8f}%s\n",
                    d.flow, d.requiredHead, d.pumpHead, d.speed, d.valvePower,
                    d.speedPower, n == 3 ? "" : ",");
    }
    std::puts("]");
}
#endif
