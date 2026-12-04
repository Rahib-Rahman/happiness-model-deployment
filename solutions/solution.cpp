#include <bits/stdc++.h>
using namespace std;

struct Update {
    int cls;
    long long size, happiness;
    int release;
};
struct Device {
    int home, limit;
    vector<long long> weight;
};
struct Deployment { int day, device, update; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T, S, U, C, H;
    long long G;
    if (!(cin >> T >> S >> U >> C >> H >> G)) return 0;

    vector<long long> houseLimit(H);
    for (auto &x : houseLimit) cin >> x;

    vector<Device> devices(S);
    for (int i = 0; i < S; ++i) {
        cin >> devices[i].home >> devices[i].limit;
        devices[i].weight.resize(C);
        for (auto &x : devices[i].weight) cin >> x;
    }

    vector<Update> updates(U);
    for (int k = 0; k < U; ++k) {
        cin >> updates[k].cls >> updates[k].size
            >> updates[k].happiness >> updates[k].release;
    }

    // Current happiness on each device for each model class.
    vector<vector<long long>> current(S, vector<long long>(C, 0));
    vector<int> usedCount(S, 0);
    vector<vector<unsigned char>> used(S, vector<unsigned char>(U, 0));
    vector<Deployment> answer;

    for (int day = 0; day < T; ++day) {
        long long serverRemaining = G;
        vector<long long> homeRemaining = houseLimit;
        vector<vector<unsigned char>> classUsedToday(S, vector<unsigned char>(C, 0));

        // Repeatedly take the currently best feasible marginal deployment.
        while (true) {
            int bestDevice = -1, bestUpdate = -1;
            long double bestRatio = 0.0L;
            long long bestGain = 0;

            for (int i = 0; i < S; ++i) {
                if (usedCount[i] >= devices[i].limit) continue;
                int home = devices[i].home;
                if (home < 0 || home >= H) continue;

                for (int k = 0; k < U; ++k) {
                    const Update &up = updates[k];
                    if (used[i][k] || up.release > day) continue;
                    if (classUsedToday[i][up.cls]) continue;
                    if (up.size > serverRemaining || up.size > homeRemaining[home]) continue;

                    long long delta = up.happiness - current[i][up.cls];
                    if (delta <= 0) continue;
                    long long gain = delta * devices[i].weight[up.cls] * (long long)(T - day);
                    if (gain <= 0) continue;
                    long double ratio = (long double)gain / (long double)max(1LL, up.size);

                    if (bestDevice == -1 || ratio > bestRatio ||
                        (ratio == bestRatio && gain > bestGain) ||
                        (ratio == bestRatio && gain == bestGain && up.size < updates[bestUpdate].size)) {
                        bestDevice = i;
                        bestUpdate = k;
                        bestRatio = ratio;
                        bestGain = gain;
                    }
                }
            }

            if (bestDevice == -1) break;

            const Update &up = updates[bestUpdate];
            int home = devices[bestDevice].home;
            answer.push_back({day, bestDevice, bestUpdate});
            used[bestDevice][bestUpdate] = 1;
            ++usedCount[bestDevice];
            classUsedToday[bestDevice][up.cls] = 1;
            current[bestDevice][up.cls] = up.happiness;
            serverRemaining -= up.size;
            homeRemaining[home] -= up.size;
        }
    }

    cout << answer.size() << '\n';
    for (const auto &x : answer)
        cout << x.day << ' ' << x.device << ' ' << x.update << '\n';
    return 0;
}
