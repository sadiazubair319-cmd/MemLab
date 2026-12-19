#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

int main() {
    string algorithm;
    int frames, n;

    if (!(cin >> algorithm >> frames >> n)) {
        cout << "{\"error\":\"Invalid input\"}";
        return 1;
    }

    if (frames <= 0 || n <= 0) {
        cout << "{\"error\":\"Invalid frame count or page count\"}";
        return 1;
    }

    vector<int> pages(n);

    for (int i = 0; i < n; i++) {
        if (!(cin >> pages[i]) || pages[i] < 0) {
            cout << "{\"error\":\"Invalid page reference\"}";
            return 1;
        }
    }

    vector<int> memory;
    vector<bool> useBit(frames, false);

    int faults = 0, hits = 0, pointer = 0;

    for (int i = 0; i < n; i++) {
        int page = pages[i];

        auto it = find(memory.begin(), memory.end(), page);

        if (it != memory.end()) {
            hits++;

            if (algorithm == "CLOCK") {
                int pos = it - memory.begin();
                useBit[pos] = true;
            }
        }
        else {
            faults++;

            if ((int)memory.size() < frames) {
                memory.push_back(page);

                if (algorithm == "CLOCK")
                    useBit[memory.size() - 1] = true;
            }
            else if (algorithm == "FIFO") {
                memory.erase(memory.begin());
                memory.push_back(page);
            }
            else if (algorithm == "LRU") {
                int victim = 0;
                int oldest = INT_MAX;

                for (int j = 0; j < (int)memory.size(); j++) {
                    int lastUsed = -1;

                    for (int k = i - 1; k >= 0; k--) {
                        if (pages[k] == memory[j]) {
                            lastUsed = k;
                            break;
                        }
                    }

                    if (lastUsed < oldest) {
                        oldest = lastUsed;
                        victim = j;
                    }
                }

                memory[victim] = page;
            }
            else if (algorithm == "OPTIMAL") {
                int victim = 0;
                int farthest = -1;

                for (int j = 0; j < (int)memory.size(); j++) {
                    int nextUse = INT_MAX;

                    for (int k = i + 1; k < n; k++) {
                        if (pages[k] == memory[j]) {
                            nextUse = k;
                            break;
                        }
                    }

                    if (nextUse > farthest) {
                        farthest = nextUse;
                        victim = j;
                    }
                }

                memory[victim] = page;
            }
            else if (algorithm == "CLOCK") {
                while (useBit[pointer]) {
                    useBit[pointer] = false;
                    pointer = (pointer + 1) % frames;
                }

                memory[pointer] = page;
                useBit[pointer] = true;
                pointer = (pointer + 1) % frames;
            }
            else {
                cout << "{\"error\":\"Unknown algorithm\"}";
                return 1;
            }
        }
    }

    cout << "{";
    cout << "\"algorithm\":\"" << algorithm << "\",";
    cout << "\"page_faults\":" << faults << ",";
    cout << "\"page_hits\":" << hits << ",";
    cout << "\"frames\":[";

    for (int i = 0; i < (int)memory.size(); i++) {
        cout << memory[i];

        if (i != (int)memory.size() - 1)
            cout << ",";
    }

    cout << "]}";

    return 0;
}
